// SPDX-License-Identifier: MIT
// Copyright 2014-2026 Arm Limited and/or its affiliates <open-source-office@arm.com>
// Copyright (c) 2026 Nuvoton Technology Corporation
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of this software
// and associated documentation files (the "Software"), to deal in the Software without
// restriction, including without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or
// substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING
// BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
// NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.


// ------------------------------------------------------------
// Armv8-A MPCore EL3 AArch64 Startup Code
//
// Based on the Arm bare-metal-examples fireworks_Armv8-A_GCC startup.
//
// NPCM8xx (Arbel) BootBlock variant:
//  - GICv2 (GIC-400) instead of GICv3
//  - stays in EL3 with the MMU off; CPU0 branches to bootblock_main
//  - CPUs 1..3 wait on a per-CPU SCRPAD mailbox and jump to the
//    address written there
// ------------------------------------------------------------

#include "v8_mmu.h"
#include "v8_system.h"

    .section .StartUp, "ax"
    .balign 4

// ------------------------------------------------------------

    .global start64
    .type start64, "function"
start64:

    //
    // program the VBARs
    //
    ldr x1, =el1_vectors
    msr VBAR_EL1, x1

    ldr x1, =el2_vectors
    msr VBAR_EL2, x1

    ldr x1, =el3_vectors
    msr VBAR_EL3, x1

    //
    // NPCM8xx: start from a known register state, so that nothing
    // left over from ROM code or a warm reset leaks into the BootBlock
    //
    .irp n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30
    mov x\n, xzr
    .endr

    // any stray exception return lands back at the reset entry
    ldr x0, =start64
    msr ELR_EL3, x0
    msr ELR_EL2, x0
    msr ELR_EL1, x0

    // FP/SIMD must be untrapped before the FP registers are cleared
    msr CPTR_EL3, xzr
    msr CPTR_EL2, xzr
    .irp n, 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20
    fmov d\n, xzr
    .endr

    //
    // the BootBlock stays in EL3: take external aborts, FIQ and IRQ
    // in EL3, lower exception levels are AArch64
    //
    mov x3, #(SCR_EL3_EA  | \
              SCR_EL3_FIQ | \
              SCR_EL3_IRQ | \
              SCR_EL3_RW)
    msr SCR_EL3, x3

    // extract the core number from MPIDR_EL1 and store it in
    // x19 (defined by the AAPCS as callee-saved), so we can re-use
    // the number later
    //
    bl GetCPUID
    mov x19, x0

    //
    // EL3 does not trap floating point or accesses to CPACR
    //
    msr CPTR_EL3, xzr

    //
    // SCTLR_ELx may come out of reset with UNKNOWN values so we will
    // set the fields to 0 except, possibly, the endianess field(s).
    // Only SCTLR_EL3 is used by the BootBlock.
    //
#ifdef __ARM_BIG_ENDIAN
    mov x0, #(SCTLR_ELx_EE | SCTLR_EL1_E0E)
#else
    mov x0, #0
#endif
    msr SCTLR_EL3, x0

    //
    // NPCM8xx: lower exception levels get no access to the
    // IMPLEMENTATION DEFINED auxiliary control registers
    //
    msr ACTLR_EL3, xzr

    //
    // configure CPUECTLR_EL1
    //
    // These bits are IMP DEF, so may be different for different
    // processors
    //
    // SMPEN - bit 6 - Enables the processor to receive cache
    //                 and TLB maintenance operations
    //
    // For Cortex-A34/A35/A53/A57/A72/A73, SMPEN must be set before enabling
    //       the caches and MMU, or performing any cache and TLB
    //       maintenance operations.
    //
    //       This register has a defined reset value, so we use a
    //       read-modify-write sequence to set SMPEN
    //
    mrs x0, S3_1_c15_c2_1  // Read EL1 CPU Extended Control Register
    orr x0, x0, #(1 << 6)  // Set the SMPEN bit
    msr S3_1_c15_c2_1, x0  // Write EL1 CPU Extended Control Register

    isb

    //
    // Setup some EL3 stack space, ready for calling some subroutines, below.
    //
    // Stack space allocation is CPU-specific, so use CPU
    // number already held in x19
    //
    // NPCM8xx: 2^13 bytes per CPU; every stack pointer starts at the
    // same address so that a later level switch has a valid stack
    //
    ldr x0, =__el3_stack
    sub x0, x0, x19, lsl #13
    mov sp, x0
    msr SP_EL2, x0
    msr SP_EL1, x0
    msr SP_EL0, x0

    //
    // NPCM8xx: fill the stack region [_stack_end, _stack_start), with a
    // recognisable pattern when the stack profiler is enabled
    //
    ldr x1, =_stack_end
    ldr x2, =_stack_start
#ifdef BOOTBLOCK_STACK_PROFILER
    mov w0, #0xAAAAAAAA
#else
    mov w0, wzr
#endif
stack_fill:
    cmp x1, x2
    b.ge stack_fill_done
    str w0, [x1], #4
    b stack_fill
stack_fill_done:

    //
    // we need to configure the GIC while still in secure mode
    //
    // NPCM8xx: SGI 15 is a Group 1 (non-secure) interrupt
    //
    mov w0, #15
    mov w1, #1
    bl  arbel_gic_set_group

    //
    // While we're in the Secure World, set the priority mask low enough
    // for it to be writable in the Non-Secure World
    //
    mov w0, #0x1F
    bl  arbel_gic_set_priority_mask

    //
    // Enable floating point
    //
    mov x0, #CPACR_EL1_FPEN
    msr CPACR_EL1, x0

    //
    // Invalidate caches and TLBs for all stage 1
    // translations used at EL1
    //
    // Cortex-A processors automatically invalidate their caches on reset
    // (unless suppressed with the DBGL1RSTDISABLE or L2RSTDISABLE pins).
    // It is therefore not necessary for software to invalidate the caches
    // on startup, however, this is done here in case of a warm reset.
    bl  InvalidateUDCaches
    tlbi VMALLE1

    //
    // Set TTBR0 Base address
    //
    // NPCM8xx: the EL3 translation regime is prepared, but the MMU is
    // left disabled by the BootBlock
    //
    ldr x1, =__ttb0_l1
    msr TTBR0_EL3, x1

    //
    // Set up memory attributes
    //
    // These equate to:
    //
    // 0 -> 0b01000100 = 0x00000044 = Normal, Inner/Outer Non-Cacheable
    // 1 -> 0b11111111 = 0x0000ff00 = Normal, Inner/Outer WriteBack Read/Write Allocate
    // 2 -> 0b00000100 = 0x00040000 = Device-nGnRE
    //
    mov  x1, #0xff44
    movk x1, #4, LSL #16    // equiv to: movk x1, #0x0000000000040000
    msr MAIR_EL3, x1

    //
    // Set up TCR_EL3
    //
    //  - 4K granule (TG0 = 0b00)
    //  - outer-shareable (SH0 = 0b10)
    //  - Inner & Outer WBWA Normal walks ([IO]RGN0 = 0b01)
    //  - 32-bit VA space (T0SZ = 0x20) into a 32-bit PA space (PS = 0b000)
    //
    ldr x1, =0x2520
    msr TCR_EL3, x1
    isb

    //
    // NPCM8xx: generic timer frequency
    //
    ldr x11, =ARBEL_CNTFRQ_HZ
    msr CNTFRQ_EL0, x11

    //
    // x19 already contains the CPU number, so branch to secondary
    // code if we're not on CPU0
    //
    cbnz x19, el3_secondary

    //
    // Fall through to primary code
    //


//
// ------------------------------------------------------------
//
// EL3 - primary CPU init code
//
// This code is run on CPU0, while the other CPUs are in the
// holding pen
//

    .global el3_primary
    .type el3_primary, "function"
el3_primary:

    //
    // Turn on the GIC distributor and the CPU interface
    //
    bl  arbel_gic_enable_distributor
    bl  arbel_gic_enable_cpu_interface

    //
    // Copy initialized .data from its load address to RAM (if separate)
    //
    ldr x0, =__data_start__
    ldr x1, =__data_load_start__
    ldr x2, =__data_end__
    cmp x0, x1
    b.eq data_copy_done
data_copy:
    cmp x0, x2
    b.hs data_copy_done
    ldr x3, [x1], #8
    str x3, [x0], #8
    b data_copy
data_copy_done:

    //
    // Zero the ZI .bss (ZeroBlock works in 16-byte units)
    //
    ldr x0, =__bss_start__
    ldr x2, =__bss_end__
    sub x1, x2, x0
    bl  ZeroBlock

    //
    // NPCM8xx: hand over to the BootBlock C code (does not return)
    //
    b bootblock_main


// ------------------------------------------------------------
// EL3 - secondary CPU init code
//
// This code is run on CPUs 1, 2, 3 etc....
// ------------------------------------------------------------

    .section .StartUp_secondary, "ax"
    .global el3_secondary
    .type el3_secondary, "function"
el3_secondary:

#ifdef WAKE_ON_SGI
    //
    // the primary CPU is going to use SGI 15 as a wakeup event
    // to let us know when it is OK to proceed, so prepare for
    // receiving that interrupt
    //
    // NS interrupt priorities run from 0 to 15, with 15 being
    // too low a priority to ever raise an interrupt, so let's
    // use 14
    //
    mov w0, #15
    mov w1, #(14 << 1) // we're in NS world, so adjustment is needed
    bl  arbel_gic_set_priority

    mov w0, #15
    bl  arbel_gic_enable_interrupt

    mov w0, #(15 << 1)
    bl  arbel_gic_set_priority_mask
#endif

    //
    // Enable GIC CPU interface
    //
    bl  arbel_gic_enable_cpu_interface

    //
    // NPCM8xx: EL2 and EL3 state for the image released on this core.
    // start64 already set SP_EL2 to this core's stack and CPTR_EL3 to 0.
    //
    ldr x9, =el3_vectors
    ldr x10, =ARBEL_SEC_SCTLR_EL2
    ldr x11, =ARBEL_SEC_CPTR_EL2
    msr VBAR_EL2, x9
    msr SCTLR_EL2, x10
    msr CPTR_EL2, x11
    msr CNTVOFF_EL2, xzr

    ldr x9, =ARBEL_SEC_SPSR_EL3
    ldr x10, =ARBEL_SEC_SCR_EL3
    msr SPSR_EL3, x9
    msr SCR_EL3, x10

    //
    // NPCM8xx mailbox: each secondary core owns one 64-bit SCRPAD slot
    // (x7 = ARBEL_SCRPAD_MAILBOX + 8 * cpu). Clear it, then wait until a
    // non-zero entry address is written and branch to it.
    //
    ldr x7, =ARBEL_SCRPAD_MAILBOX
    add x7, x7, x19, lsl #3
    str xzr, [x7]

mailbox_wait:
    dsb sy
    ldr w8, [x7]
    cbz w8, mailbox_wait
    mov x0, xzr                // the released code is entered with x0 = 0
    blr x8

    // the released code should never return here
    b mailbox_wait

    .end
