/* SPDX-License-Identifier: GPL-3.0-only
 * The firmware's one interrupt (irq.c): fn called 4000 times a second (3.3) (from RAM: it runs during a save too). */
#pragma once
#include <stdint.h>
void irq_start(void (*fn)(void));
uint32_t irq_ticks(void);
void irq_off(void), irq_on(void);
/* (3.4.5) a processor fault (an illegal instruction, a wild jump, a stack past its limit...), kept over the restart it
 * causes (.noinit): on the second core it is written down and that core stops there, the first goes on without it */
#define FAULT_MAGIC 0x464C5431u          /* "FLT1" */
typedef struct { volatile uint32_t magic, core, pc, dbg; } fault_rec;
extern fault_rec fault_last;
void fault_init(void);                   /* before the second core starts: the exceptions' vector ours */
