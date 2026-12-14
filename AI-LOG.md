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


# AI-LOG.md (Misbah Kalwar [MK])


## 2026-12-06 [MK] Milestone 1, task 1.1
Tool: Claude Sonnet 5.5 (Anthropic), chat interface
Asked: to revise the trap path (uservec, usertrap, usertrapret, userret), and then to check that my gdb trace results for read, open and write made sense
Got: an explanation of the trap path and feedback on whether my trace results were consistent with it
Verified: yes - used the explanation as a reference while tracing in gdb and checked it against my own repo (kernel/trampoline.S, kernel/trap.c, kernel/syscall.c)
Used: only to check my understanding. I did the gdb tracing and wrote the trace and notebook entry 1 myself
Link: https://claude.ai/share/8b7409d2-befc-48ec-8310-5a068384f04a

## 2026-12-06 [MK] Milestone 1, tasks 1.2-1.4
Tool: Claude Sonnet 5.5 (Anthropic), chat interface
Asked: for the general steps involved in adding a system call, common xv6 pitfalls when writing ps.c, and design questions to think about for the nsyscall counter
Got: an outline of the files a new system call touches, a list of pitfalls, and questions to consider for the counter design
Verified: yes - checked against my own source tree and by building and testing getpinfo and ps in xv6
Used: for understanding only. I implemented and tested getpinfo, ps and the counter myself; no code from the AI was used
Link: https://claude.ai/share/8b7409d2-befc-48ec-8310-5a068384f04a

## 2026-12-06 [MK] Milestone 3 prep (reading scheduler)
Tool: Claude Sonnet 5.5 (Anthropic), chat interface
Asked: how scheduler(), sched(), yield() and swtch work, why p->lock is held across swtch, and why noff must be 1
Got: an explanation of how these functions cooperate and how the locking works
Verified: yes - traced it in gdb myself and used Claude to check my answers
Used: to check my own understanding ahead of Milestone 3. No code was written with AI
Link: https://claude.ai/share/8b7409d2-befc-48ec-8310-5a068384f04a

## 2026-12-08 [GB] Milestone 2, task 2.4 predictions
Tool:     Claude 
Asked:    explain concepts 
Got:      explanations  of how everything works
Verified: will compare with measured data in 2.4 and explain any difference later
Used:     pasted into notebook.md


## 2026-12-09 [GB] Milestone 2, tasks 2.1 and 2.4
Tool:     Claude 
Asked:    concepts and understanding and feedback on findings of 2.4
Got:      feedback and concepts 
Verified: result match , usertests -q passed on CPUS=1
Used:  I can explain the lock use in user trap and kerneltrap

## Misbah Kalwar [MK], Milestone 2


2026-12-09 [MK] Milestone 2, tasks 2.2-2.3

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: to check my draft answers about why spin uses volatile, why the iobound burst is short, and why spin shows RUNNABLE on one CPU but RUNNING on three Got: corrections - volatile only matters if the loop could be optimized away; the burst must be short compared to a time slice; ps is itself the running process when it takes its snapshot Verified: yes - compared with my own spin.c and iobound.c and with what ps showed in xv6 Used: I rewrote my explanations in my own words in notebook.md 

2026-12-09 [MK] Milestone 2, task 2.3

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: what schedtest.c has to do and which pitfalls to watch for (print before kill, reap every child, only print my children's lines), and how to read my result of 25/26/0 rticks for spin/spin/iobound on CPUS=1 Got: a list of steps and pitfalls, and an explanation that rticks counts timer ticks that arrive while a process runs, so a short-burst process such as iobound is rarely charged even though it was scheduled 29 times Verified: yes - wrote and ran schedtest.c myself and checked the output against ps Used: to understand my results for the notebook. I wrote schedtest.c myself; no AI-written code was used.
## Misbah Kalwar [MK], Milestone 3


2026-12-12 [MK] Milestone 3, task 3.1 (reading struct proc)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: what struct proc in kernel/proc.h is for Got: a field-by-field explanation (lock, state, chan, killed, pid, trapframe, context, name) and how it connects to getpinfo and to adding tickets Verified: yes - compared the field list with my own kernel/proc.h Used: for understanding only, before adding tickets. No code was written with AI.

2026-12-12 [MK] Milestone 3, prep (reading kernel/sysproc.c)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: to explain sys_pause, sys_kill, sys_uptime and sys_getpinfo Got: an explanation of how sys_pause sleeps on ticks under tickslock, how kill marks a process, and how getpinfo uses argaddr and copyout Verified: yes - read sleep_prepare, sleep and getpinfo in my own kernel/proc.c Used: for understanding only. No code was written with AI 

2026-12-12 [MK] Milestone 3, practice questions

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: for practice questions on my Milestone 3 topics so I could test myself Got: a six-question multiple-choice quiz on why p->lock is held across swtch, handling stale process states between counting and picking, the one-lock-at-a-time rule, expected shares for 10 and 30 tickets, ticket inheritance at fork, and the nothing-runnable case Verified: yes - checked the answers and explanations against the Milestone 3 text of the handout and my own scheduler() code Used: to test my own understanding only. No code or notebook text was written with AI. 
## 2026-12-12 [GB] Milestone 3, tasks 3.3B, 3.4 and notebook entry 3
Tool:     Claude 
Asked:    how to merge Misbah's branch into mine with git, explanation of proportional share and why p->lock is released by the next process
Got:      it commands and conceptual explanations; no scheduler code
Verified:schedtest 500 spin:10 spin:30 gave 130 and 375 rticks (about 25.7% and 74.3%); usertests -q passed for RR and LOTTERY with CPUS=1 and CPUS=3
Used:    ran the merge commands myself; all scheduler code was written by Misbah and me

## 2026-12-14 [GB] Milestone 4, task 4.2(b) and report
Tool:     Claude
Asked:    concepts: why lottery shares on CPUS=3 stay near one third each; tool help: git/shell commands for the CPUS=3 trials and plot; feedback 
Got:      explanations, shell commands, and feedback 
Verified: ran the trials myself and checked the output against data/lottery_cpu3.csv; checked my reflection against my gdb trace, my kerneltrap bug and my lottery pass 2
Used:     reflection and analysis wording is my own

## Misbah Kalwar [MK], Milestone 4


2026-12-14 [MK] Milestone 4, task 4.1 (identical trials)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: why my three trials at the same T give identical numbers Got: likely causes - a fixed seed with a fresh boot per trial, a generator that reseeds or does not keep its state between calls, or a draw that is not random - and checks to tell them apart, such as running trials back to back in one boot Verified: yes - checked my kernel/rand.c and scheduler() and re-ran the trials in one boot Used: to decide how to run and document the trials. The cause is explained in my own words in notebook.md. No code was written with AI

2026-12-14 [MK] Milestone 4, tasks 4.1 and 4.4 (rticks totals)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: why rticks at T=50 add up to more than 50 Got: with CPUS=3 the total can be up to about 3 x T because each CPU charges its own running process; with CPUS=1 a small excess comes from the children starting before the pause and from partial ticks at both ends, while a large excess would point to double counting Verified: yes - checked where rticks++ runs in my code and compared the totals for CPUS=1 and CPUS=3 Used: to write the Analysis section in my own words. No code or report text was written with AI 

2026-12-14 [MK] Milestone 4, task 4.4 (report structure and locking)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: who holds p->lock when rticks++ runs, and what goes in Design versus Results in the report and notebook Got: an explanation that p->lock is free while a process runs, so the increment must take it or sit inside yield(), and a summary of what the handout puts in Design, Results and Analysis Verified: yes - read my own trap.c and proc.c, and compared the section split with Section 9 of the handout Used: to organise my report. I wrote the text myself. No report text was written with AI 

2026-12-14 [MK] Milestone 4, task 4.3

Tool: ChatGPT Asked: "Explain how scheduler() and sched() cooperate in xv6-riscv, including the locking." Got: an explanation with round-robin code and a lock table. Verified: yes - checked each claim against my own kernel/proc.c. Used: for the AI check in section 4 of the report, which I wrote in my own words