// SPDX-License-Identifier: MIT
// Copyright 2025 The arm-gic Authors.
// Copyright (c) 2020 The cloudbbq authors.
// Copyright (c) 2026 Nuvoton Technology Corporation
//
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

#include <stdint.h>
#include "MP_GIC.h"
#include "PPM_AEM.h"

/*
 * Declared as uint32_t so GCC knows the bases are word aligned; with a char
 * type and -mstrict-align it splits 32-bit GIC register accesses into byte
 * accesses, which the GIC does not support.
 */
extern uint32_t __gicd[];
extern uint32_t __gicc[];

static volatile uint32_t *gicd(unsigned int offset)
{
    return (volatile uint32_t *)((uintptr_t)__gicd + offset);
}

static volatile uint32_t *gicc(unsigned int offset)
{
    return (volatile uint32_t *)((uintptr_t)__gicc + offset);
}

void SetIrqGroup(unsigned int id, irq_group group)
{
    volatile uint32_t *reg = gicd(GICD_IGROUP + (id / 32u) * 4u);
    uint32_t mask = UINT32_C(1) << (id % 32u);
    *reg = (*reg & ~mask) | ((uint32_t)group << (id % 32u));
}

void SetBlockGroup(unsigned int id, irq_group group)
{
    *gicd(GICD_IGROUP + ((id >> 5) & 15u) * 4u) =
        (group & 1u) ? UINT32_MAX : 0u;
}

void SetSPIGroup(irq_group group)
{
    unsigned int count = *gicd(GICD_TYPER) & 31u;
    uint32_t value = (group & 1u) ? UINT32_MAX : 0u;
    while (count != 0u) {
        *gicd(GICD_IGROUP + count * 4u) = value;
        --count;
    }
}

void SetIRQTarget(unsigned int id, cpu_trg target)
{
    volatile uint32_t *reg = gicd(GICD_ITARGETS + ((id >> 2) & 127u) * 4u);
    *reg |= ((uint32_t)target & 15u) << ((id & 3u) * 8u);
}

void SetIRQPriority(unsigned int id, unsigned int priority)
{
    volatile uint32_t *reg = gicd(GICD_IPRIORITY + ((id >> 2) & 127u) * 4u);
    unsigned int shift = (id & 3u) * 8u;
    *reg = (*reg & ~(UINT32_C(0xFF) << shift)) | (((priority & 31u) << 3) << shift);
}

void EnableIRQ(unsigned int id)
{
    *gicd(GICD_ISENABLE + ((id >> 5) & 15u) * 4u) = UINT32_C(1) << (id & 31u);

    /* Read back the first two enable registers after the write. */
    (void)*gicd(GICD_ISENABLE);
    (void)*gicd(GICD_ISENABLE + 4u);
}

void DisableIRQ(unsigned int id)
{
    *gicd(GICD_ICENABLE + ((id >> 5) & 15u) * 4u) = UINT32_C(1) << (id & 31u);
}

unsigned int TestIRQ(unsigned int id)
{
    return (*gicd(GICD_ISPEND + ((id >> 5) & 15u) * 4u) >> (id & 31u)) & 1u;
}

void EnableGICD(void) { *gicd(GICD_CTLR) |= 3u; }
void DisableGICD(void) { *gicd(GICD_CTLR) &= ~UINT32_C(3); }
void EnableGICC(void) { *gicc(GICC_CTLR) |= 3u; }
void DisableGICC(void) { *gicc(GICC_CTLR) &= ~UINT32_C(3); }
void EnableSecureFIQ(void) { *gicc(GICC_CTLR) |= 8u; }
void DisableSecureFIQ(void) { *gicc(GICC_CTLR) &= ~UINT32_C(8); }

void SetPriorityMask(unsigned int priority)
{
    *gicc(GICC_PMR) = (priority & 31u) << 3;
}

void SetBinaryPoint(unsigned int bp) { *gicc(GICC_BPR) = bp; }
unsigned int ReadIAR(void) { return *gicc(GICC_IAR); }
void WriteEOI(unsigned int id) { *gicc(GICC_EOIR) = id; }

void SendSGI(unsigned int id, sgi_tlf filter, unsigned int target, irq_group group)
{
    *gicd(GICD_SGIR) = (id & 15u) | (((unsigned int)filter & 3u) << 24) |
                        ((target & 255u) << 16) | (((unsigned int)group & 1u) << 15);
}

void ClearSGI(unsigned int id, unsigned int cpu)
{
    unsigned int offset = GICD_CPENDSGI + ((id >> 2) & 3u) * 4u;
    unsigned int bit = ((id & 3u) << 3) + (cpu & 7u);
    *gicd(offset) = UINT32_C(1) << bit;
}
