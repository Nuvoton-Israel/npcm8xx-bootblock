// SPDX-License-Identifier: MIT
// Copyright 2025 The arm-gic Authors.
// Copyright (c) 2020 The cloudbbq authors.
// Copyright (c) 2026 Nuvoton Technology Corporation
/* All rights reserved                                  */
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
#include "arbel_gic.h"
#include "PPM_AEM.h"

/*
 * Declared as uint32_t so GCC knows the bases are word aligned; with a char
 * type and -mstrict-align it splits 32-bit GIC register accesses into byte
 * accesses, which the GIC does not support.
 */
extern uint32_t __gicd[];
extern uint32_t __gicc[];

/* CTLR bits of the distributor and of the CPU interface: enable groups 0 and 1 */
#define GIC_CTLR_ENABLE_BOTH_GROUPS 3u

static volatile uint32_t *gicd(unsigned int offset)
{
    return (volatile uint32_t *)((uintptr_t)__gicd + offset);
}

static volatile uint32_t *gicc(unsigned int offset)
{
    return (volatile uint32_t *)((uintptr_t)__gicc + offset);
}

void arbel_gic_set_group(uint32_t intid, uint32_t group)
{
    volatile uint32_t *reg = gicd(GICD_IGROUP + (intid / 32u) * 4u);
    uint32_t shift = intid % 32u;

    *reg = (*reg & ~(UINT32_C(1) << shift)) | (group << shift);
}

void arbel_gic_set_priority(uint32_t intid, uint32_t level)
{
    volatile uint32_t *reg = gicd(GICD_IPRIORITY + ((intid / 4u) & 127u) * 4u);
    uint32_t shift = (intid % 4u) * 8u;

    *reg = (*reg & ~(UINT32_C(0xFF) << shift)) | (((level & 31u) << 3) << shift);
}

void arbel_gic_enable_interrupt(uint32_t intid)
{
    *gicd(GICD_ISENABLE + ((intid / 32u) & 15u) * 4u) = UINT32_C(1) << (intid % 32u);

    /* Read back the first two enable registers after the write. */
    (void)*gicd(GICD_ISENABLE);
    (void)*gicd(GICD_ISENABLE + 4u);
}

void arbel_gic_set_priority_mask(uint32_t level)
{
    *gicc(GICC_PMR) = (level & 31u) << 3;
}

void arbel_gic_enable_distributor(void)
{
    *gicd(GICD_CTLR) |= GIC_CTLR_ENABLE_BOTH_GROUPS;
}

void arbel_gic_enable_cpu_interface(void)
{
    *gicc(GICC_CTLR) |= GIC_CTLR_ENABLE_BOTH_GROUPS;
}
