// SPDX-License-Identifier: MIT
// Copyright 2025 The arm-gic Authors.
// Copyright (c) 2020 The cloudbbq authors.
// Copyright (c) 2010-2024 Nuvoton Technology Corporation
//
// GICv2 interface for the NPCM8xx BootBlock, implemented in MP_GIC.c.
// Ported from ArmFirmwareCrates/arm-gic, src/gicv2.rs and registers.rs.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
#ifndef _MP_GIC_
#define _MP_GIC_

typedef enum {
    ig0 = 0,
    ig1 = 1
} irq_group;

typedef enum {
    sgi_tlf_mask = 0,
    sgi_tlf_others = 1,
    sgi_tlf_self = 2
} sgi_tlf;

typedef enum {
    trg_none = 0,
    trg_cpu0 = 1,
    trg_cpu1 = 2,
    trg_cpu2 = 4,
    trg_cpu3 = 8
} cpu_trg;

void EnableSecureFIQ(void);
void DisableSecureFIQ(void);
/* Adds target CPUs to the interrupt's existing target mask. */
void SetIRQTarget(unsigned int id, cpu_trg target);
void SetIrqGroup(unsigned int id, irq_group group);
void SetBlockGroup(unsigned int id, irq_group group);
void SetSPIGroup(irq_group group);
/* Priority and priority mask use the existing five-bit interface. */
void SetIRQPriority(unsigned int id, unsigned int priority);
void EnableIRQ(unsigned int id);
void DisableIRQ(unsigned int id);
unsigned int TestIRQ(unsigned int id);
void EnableGICD(void);
void DisableGICD(void);
void EnableGICC(void);
void DisableGICC(void);
void SetPriorityMask(unsigned int priority);
void SetBinaryPoint(unsigned int bp);
unsigned int ReadIAR(void);
void WriteEOI(unsigned int id);
void SendSGI(unsigned int id, sgi_tlf filter, unsigned int target, irq_group group);
void ClearSGI(unsigned int id, unsigned int cpu);

#endif
