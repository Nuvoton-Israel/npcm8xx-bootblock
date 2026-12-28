// SPDX-License-Identifier: MIT
// Copyright 2014-2026 Arm Limited and/or its affiliates <open-source-office@arm.com>
// Copyright (c) 2026 Nuvoton Technology Corporation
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


// ------------------------------------------------------------
// AArch64 Vector tables
//
// NPCM8xx (Arbel) BootBlock variant:
//  - the BootBlock runs only in EL3, so every EL1/EL2 vector restarts
//    at start64
//  - EL3 exceptions are reported to the C handlers on CPU0 and then
//    restart at start64; other CPUs restart immediately
// ------------------------------------------------------------


    .global el1_vectors
    .global el2_vectors
    .global el3_vectors
    .global c0sync1
    .global irqHandler
    .global fiqHandler
    .global errHandler
    .global irqFirstLevelHandler
    .global fiqFirstLevelHandler
    .global l64serr3Handler
    .global l32serr3Handler
    .global start64

// one 0x80-byte vector slot that restarts the BootBlock
    .macro restart_entry label
    .balign 0x80
\label: B start64
    .endm

// one 0x80-byte vector slot that reports to <handler>, then restarts
    .macro report_entry label, handler
    .balign 0x80
\label: BL \handler
        B start64
    .endm

    .section  EL1VECTORS, "ax"
    .align 11

el1_vectors:
// Current EL with SP0
    restart_entry c0sync1
    restart_entry c0irq1
    restart_entry c0fiq1
    restart_entry c0serr1
// Current EL with SPx
    restart_entry cxsync1
    restart_entry cxirq1
    restart_entry cxfiq1
    restart_entry cxserr1
// Lower EL using AArch64
    restart_entry l64sync1
    restart_entry l64irq1
    restart_entry l64fiq1
    restart_entry l64serr1
// Lower EL using AArch32
    restart_entry l32sync1
    restart_entry l32irq1
    restart_entry l32fiq1
    restart_entry l32serr1

//----------------------------------------------------------------

    .section  EL2VECTORS, "ax"
    .align 11

el2_vectors:
// Current EL with SP0
    restart_entry c0sync2
    restart_entry c0irq2
    restart_entry c0fiq2
    restart_entry c0serr2
// Current EL with SPx
    restart_entry cxsync2
    restart_entry cxirq2
    restart_entry cxfiq2
    restart_entry cxserr2
// Lower EL using AArch64
    restart_entry l64sync2
    restart_entry l64irq2
    restart_entry l64fiq2
    restart_entry l64serr2
// Lower EL using AArch32
    restart_entry l32sync2
    restart_entry l32irq2
    restart_entry l32fiq2
    restart_entry l32serr2

//----------------------------------------------------------------

    .section  EL3VECTORS, "ax"
    .align 11

el3_vectors:
// Current EL with SP0
    report_entry c0sync3,  l64serr3Handler
    report_entry c0irq3,   irqFirstLevelHandler
    report_entry c0fiq3,   fiqFirstLevelHandler
    report_entry c0serr3,  l64serr3Handler
// Current EL with SPx
    report_entry cxsync3,  l64serr3Handler
    report_entry cxirq3,   irqFirstLevelHandler
    report_entry cxfiq3,   fiqFirstLevelHandler
    report_entry cxserr3,  l64serr3Handler
// Lower EL using AArch64
    report_entry l64sync3, l64serr3Handler
    report_entry l64irq3,  irqFirstLevelHandler
    report_entry l64fiq3,  fiqFirstLevelHandler
    report_entry l64serr3, l64serr3Handler
// Lower EL using AArch32
    restart_entry l32sync3
    report_entry l32irq3,  irqFirstLevelHandler
    report_entry l32fiq3,  fiqFirstLevelHandler
    report_entry l32serr3, l32serr3Handler


    .section InterruptHandlers, "ax"
    .balign 4

// NPCM8xx: only CPU0 runs the C handler; other CPUs restart. There is
// no ERET path. Read the core number here and change only x0, so that
// errHandler prints the other registers as they were at the exception
// (GetCPUID also changes x1 and x2). x30 is changed by the vector's BL.
    .macro cpu0_dispatch name, handler
    .type \name, "function"
\name:
    mrs x0, MPIDR_EL1
    and x0, x0, #0xff       // Aff0: core number
    cbz x0, \handler
    b   start64
    .endm

    cpu0_dispatch irqFirstLevelHandler, irqHandler
    cpu0_dispatch fiqFirstLevelHandler, fiqHandler
    cpu0_dispatch l64serr3Handler, errHandler
    cpu0_dispatch l32serr3Handler, errHandler
