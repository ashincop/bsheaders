#pragma once
#include "libsched_tasks.h"
void init_multitasking();
void schedule_preemptive(uint64_t *stack_anchor);