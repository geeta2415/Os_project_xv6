# AI-LOG.md (Geeta Bai- GB )

Summary: I used Claude in Milestone 1 mainly to learn xv6 concepts
(the trap path, system call dispatch, copyout, p->lock, git branching) and to
get help with debugging (gdb setup, a failed build, merge problems). I ran every command, built and tested everything on my own machine.

## 2026-12-06 [GB] Milestone 1, task 1.1 (learning concepts)
Tool:     Claude 
Asked:    how a syscall travels from ecall to syscall(): usys.pl stub, uservec, usertrap, syscall(), usertrapret, userret
Got:      step-by-step explanation of each stage and which register holds the syscall number (a7) and the return value (a0)
Verified: yes - read trampoline.S, trap.c and syscall.c in my tree and matched them against my gdb output
Used:     to understand the path 

## 2026-12-06 [GB] Milestone 1, task 1.1 
Tool:     Claude 
Asked:    how to attach gdb to xv6 and set a conditional breakpoint; what the "auto-loading declined" warning meant
Got:      explanation from which I understood 
Verified: yes - ran them myself: a7 = 10 (dup) and a7 = 5 (read), a0 = 1 
Used:     ran the trace myself

## 2026-12-06 [GB] Milestone 1, task 1.2
Tool:     Claude
Asked:    to explain concepts before I wrote any code: how copyout moves data to user space, what p->lock protects, and how to walk the process table
Got:      explanations only; Claude did not write any code for this task
Verified: yes - I wrote the first version of getpinfo myself. When I checked it against my tree, syscall.h showed sync = 22, so I changed my syscall number to 23, and defs.h showed copyout takes 5 arguments, so I fixed my call. Build passes with -Wall -Werror; badptr returns -1 for a bad pointer, null pointer, max 0 and max -1; usertests -q passes
Used:     to understand the concepts; all code was written and typed by me, and I can explain copyout and the p->lock use

