#pragma once
#include <stdint.h>
typedef struct {
    uint64_t cs;
    uint64_t ss;
    uint64_t rflags;
} ring_t;

typedef enum {
	TASK_RUNNABLE = 0,
	TASK_WAITING = 1,
	TASK_ZOMBIE = 2,
} task_state_t;

struct user_vm_region;

typedef struct task {
	void *stack_ptr;   // Offset 0: Saved RSP
	uint64_t cr3;	   // Offset 8: Page Table base
	struct task *next; // Offset 16: Next in list
	int id;		   // Offset 24: Debug ID
	uint64_t
	    kernel_stack_top; // Offset 32: Landing pad for Ring 3 -> Ring 0
	char *name;
	uint64_t pending_signals;
	uint64_t signal_trampoline;
	uint8_t signal_inflight;
	int parent_pid;
	int exit_status;
	task_state_t state;
	void *kernel_stack_base;
	void *user_stack_base;
	struct user_vm_region *vm_regions;
} task_t __attribute__((packed));
task_t *spawn_task_with_args(uint64_t entry_point, int id, char *name, int debug,
			     ring_t ring, uint64_t argc, uint64_t argv,
			     uint64_t envp);
task_t *spawn_task(uint64_t entry_point, int id, char *name, int debug, ring_t ring);
int fork_task(uint64_t *parent_frame);
int queue_signal(int pid, int sig);
int dequeue_signal_for_current(void);
int current_pid(void);
int set_signal_trampoline_for_current(uint64_t trampoline);
int sigreturn_current(void);
int prepare_signal_delivery(task_t *task);
void exit_current_task(int status);
int waitpid_current(int pid, int *status_out, int options);
int execve_current(const char *path, char *const argv[], char *const envp[],
		   uint64_t *stack_anchor);
int kernel_kill(int pid);
int *get_rpids();
char **get_rnames();
extern char **running_proc_names;
extern int *running_proc_pids;
extern int rpnl;
extern int rppl;
extern task_t *volatile current_task;
