// SPDX-License-Identifier: MIT
// Copyright 2012-2025 Arm Limited and/or its affiliates <open-source-office@arm.com>
// Copyright (c) 2010-2024 Nuvoton Technology Corporation
/* All rights reserved                                  */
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


//
// Defines for v8 System Registers
//

#ifndef V8_SYSTEM_H
#define V8_SYSTEM_H

//
// AArch64 SPSR
//
#define AARCH64_SPSR_EL3h 0b1101
#define AARCH64_SPSR_EL3t 0b1100
#define AARCH64_SPSR_EL2h 0b1001
#define AARCH64_SPSR_EL2t 0b1000
#define AARCH64_SPSR_EL1h 0b0101
#define AARCH64_SPSR_EL1t 0b0100
#define AARCH64_SPSR_EL0t 0b0000
#define AARCH64_SPSR_RW (1 << 4)
#define AARCH64_SPSR_F  (1 << 6)
#define AARCH64_SPSR_I  (1 << 7)
#define AARCH64_SPSR_A  (1 << 8)
#define AARCH64_SPSR_D  (1 << 9)
#define AARCH64_SPSR_IL (1 << 20)
#define AARCH64_SPSR_SS (1 << 21)
#define AARCH64_SPSR_V  (1 << 28)
#define AARCH64_SPSR_C  (1 << 29)
#define AARCH64_SPSR_Z  (1 << 30)
#define AARCH64_SPSR_N  (1 << 31)

//
// Multiprocessor Affinity Register
//
#define MPIDR_EL1_AFF3_LSB 32
#define MPIDR_EL1_U  (1 << 30)
#define MPIDR_EL1_MT (1 << 24)
#define MPIDR_EL1_AFF2_LSB 16
#define MPIDR_EL1_AFF1_LSB  8
#define MPIDR_EL1_AFF0_LSB  0
#define MPIDR_EL1_AFF_WIDTH 8

//
// Data Cache Zero ID Register
//
#define DCZID_EL0_BS_LSB   0
#define DCZID_EL0_BS_WIDTH 4
#define DCZID_EL0_DZP_LSB  5
#define DCZID_EL0_DZP (1 << 5)

//
// System Control Register
//
#define SCTLR_EL1_UCI     (1 << 26)
#define SCTLR_ELx_EE      (1 << 25)
#define SCTLR_EL1_E0E     (1 << 24)
#define SCTLR_ELx_WXN     (1 << 19)
#define SCTLR_EL1_nTWE    (1 << 18)
#define SCTLR_EL1_nTWI    (1 << 16)
#define SCTLR_EL1_UCT     (1 << 15)
#define SCTLR_EL1_DZE     (1 << 14)
#define SCTLR_ELx_I       (1 << 12)
#define SCTLR_EL1_UMA     (1 << 9)
#define SCTLR_EL1_SED     (1 << 8)
#define SCTLR_EL1_ITD     (1 << 7)
#define SCTLR_EL1_THEE    (1 << 6)
#define SCTLR_EL1_CP15BEN (1 << 5)
#define SCTLR_EL1_SA0     (1 << 4)
#define SCTLR_ELx_SA      (1 << 3)
#define SCTLR_ELx_C       (1 << 2)
#define SCTLR_ELx_A       (1 << 1)
#define SCTLR_ELx_M       (1 << 0)

//
// Architectural Feature Access Control Register
//
#define CPACR_EL1_TTA     (1 << 28)
#define CPACR_EL1_FPEN    (3 << 20)

//
// Architectural Feature Trap Register
//
#define CPTR_ELx_TCPAC (1 << 31)
#define CPTR_ELx_TTA   (1 << 20)
#define CPTR_ELx_TFP   (1 << 10)

//
// Secure Configuration Register
//
#define SCR_EL3_TWE  (1 << 13)
#define SCR_EL3_TWI  (1 << 12)
#define SCR_EL3_ST   (1 << 11)
#define SCR_EL3_RW   (1 << 10)
#define SCR_EL3_SIF  (1 << 9)
#define SCR_EL3_HCE  (1 << 8)
#define SCR_EL3_SMD  (1 << 7)
#define SCR_EL3_EA   (1 << 3)
#define SCR_EL3_FIQ  (1 << 2)
#define SCR_EL3_IRQ  (1 << 1)
#define SCR_EL3_NS   (1 << 0)

//
// Hypervisor Configuration Register
//
#define HCR_EL2_ID   (1 << 33)
#define HCR_EL2_CD   (1 << 32)
#define HCR_EL2_RW   (1 << 31)
#define HCR_EL2_TRVM (1 << 30)
#define HCR_EL2_HVC  (1 << 29)
#define HCR_EL2_TDZ  (1 << 28)

// ------------------------------------------------------------
// NPCM8xx (Arbel) additions
// ------------------------------------------------------------

//
// Reset Management Register
//
#define RMR_EL3_RR   (1 << 1)
#define RMR_EL3_AA64 (1 << 0)

//
// Cortex-A35 L2 Auxiliary Control Register
//
#define CORTEXA35_L2ACTLR_EL1 S3_1_C15_C0_0
#define L2ACTLR_EL1_L2DEIEN   (1 << 29)

//
// Generic timer frequency programmed into CNTFRQ_EL0
//
#define ARBEL_CNTFRQ_HZ 250000000

//
// Secondary-core mailbox: 64-bit slot for CPU n at
// ARBEL_SCRPAD_MAILBOX + 8 * n (SCRPAD registers in the GCR block)
//
#define ARBEL_SCRPAD_MAILBOX 0xF0800E08

//
// EL2 and EL3 register values that secondary cores set before they wait on
// the mailbox. Built from the register descriptions in the Arm Architecture
// Reference Manual (Armv8.0-A, as on Cortex-A35).
//
// CPTR_EL2: bits [13:12] and [9:0] are RES1. All trap bits are 0.
#define ARBEL_SEC_CPTR_EL2   0x000033FF
// SCTLR_EL2: only the RES1 bits 29, 28, 23, 22, 18, 16, 11, 5 and 4 are set,
// so the MMU, the caches and the alignment checks are off.
#define ARBEL_SEC_SCTLR_EL2  0x30C50830
// SCR_EL3: AArch64 EL2, HVC enabled, SMC disabled, FIQ and IRQ taken to EL3,
// Non-secure lower levels. Bits [5:4] are RES1.
#define ARBEL_SEC_SCR_EL3    (SCR_EL3_RW | SCR_EL3_HCE | SCR_EL3_SMD | (3 << 4) | \
                              SCR_EL3_FIQ | SCR_EL3_IRQ | SCR_EL3_NS)
// SPSR_EL3: debug exceptions and SError masked.
#define ARBEL_SEC_SPSR_EL3   (AARCH64_SPSR_D | AARCH64_SPSR_A)

#endif // V8_SYSTEM_H
