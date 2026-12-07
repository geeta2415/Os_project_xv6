# AI-LOG

Team member using AI tools so far: Misbah Kalwar [MK]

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
