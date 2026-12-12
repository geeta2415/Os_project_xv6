Milestone 3

No AI tools were used for logged purposes in Milestone 3. The two open-use explanations below are listed for transparency only.

2026-12-12 [MK] Milestone 3, task 3.1 (reading struct proc)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: what struct proc in kernel/proc.h is for Got: a field-by-field explanation (lock, state, chan, killed, pid, trapframe, context, name) and how it connects to getpinfo and to adding tickets Verified: yes - compared the field list with my own kernel/proc.h Used: for understanding only, before adding tickets. No code was written with AI.

2026-12-12 [MK] Milestone 3, prep (reading kernel/sysproc.c)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: to explain sys_pause, sys_kill, sys_uptime and sys_getpinfo Got: an explanation of how sys_pause sleeps on ticks under tickslock, how kill marks a process, and how getpinfo uses argaddr and copyout Verified: yes - read sleep_prepare, sleep and getpinfo in my own kernel/proc.c Used: for understanding only. No code was written with AI 

2026-12-12 [MK] Milestone 3, practice questions

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: for practice questions on my Milestone 3 topics so I could test myself Got: a six-question multiple-choice quiz on why p->lock is held across swtch, handling stale process states between counting and picking, the one-lock-at-a-time rule, expected shares for 10 and 30 tickets, ticket inheritance at fork, and the nothing-runnable case Verified: yes - checked the answers and explanations against the Milestone 3 text of the handout and my own scheduler() code Used: to test my own understanding only. No code or notebook text was written with AI. 