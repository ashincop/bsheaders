#pragma once

#include <stdint.h>
#include <kernel/sched/libsched_tasks.h>

typedef struct user_vm_region {
	void *base;
	uint64_t length;
	uint64_t page_count;
	int prot;
	int flags;
	struct user_vm_region *next;
} user_vm_region_t;

void *vm_mmap_current(uint64_t length, int prot, int flags);
int vm_munmap_current(void *addr, uint64_t length);
int vm_mprotect_current(void *addr, uint64_t length, int prot);
void vm_destroy_task_regions(task_t *task);
