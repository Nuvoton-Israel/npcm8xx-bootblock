// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Nuvoton Technology Corporation
/* All rights reserved                                  */
//
// GIC-400 setup for the NPCM8xx BootBlock, called from startup.S.
// startup.S calls these functions before .bss is cleared, so they must not
// use static data.

#ifndef ARBEL_GIC_H
#define ARBEL_GIC_H

#include <stdint.h>

// Put one interrupt in group 0 (secure) or group 1 (non-secure).
void arbel_gic_set_group(uint32_t intid, uint32_t group);

// Set the priority of one interrupt. level is 0 (highest) to 31.
// Used only with WAKE_ON_SGI.
void arbel_gic_set_priority(uint32_t intid, uint32_t level);

// Enable one interrupt in the distributor. Used only with WAKE_ON_SGI.
void arbel_gic_enable_interrupt(uint32_t intid);

// Set the priority mask of the calling core. level is 0 (highest) to 31.
void arbel_gic_set_priority_mask(uint32_t level);

// Forward group 0 and group 1 interrupts from the distributor.
void arbel_gic_enable_distributor(void);

// Signal group 0 and group 1 interrupts to the calling core.
void arbel_gic_enable_cpu_interface(void);

#endif // ARBEL_GIC_H
