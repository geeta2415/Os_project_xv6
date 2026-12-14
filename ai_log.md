2026-12-14 [MK] Milestone 4, task 4.1 (choosing K)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: which K to use for the three spin ticket counts in task 4.1 Got: the handout lets the team use the last two digits of one member's student ID, as long as the notebook and report state whose, and the formulas 10, 10 x (1 + K mod 4) and 10 x (2 + K mod 7) with a worked example Verified: yes - re-read the 4.1 text of the handout and computed the ticket counts and expected shares myself Used: we chose K together and will state whose ID it is in the notebook and report. No code was written with AI

2026-12-14 [MK] Milestone 4, task 4.1 (identical trials)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: why my three trials at the same T give identical numbers Got: likely causes - a fixed seed with a fresh boot per trial, a generator that reseeds or does not keep its state between calls, or a draw that is not random - and checks to tell them apart, such as running trials back to back in one boot Verified: yes - checked my kernel/rand.c and scheduler() and re-ran the trials in one boot Used: to decide how to run and document the trials. The cause is explained in my own words in notebook.md. No code was written with AI

2026-12-14 [MK] Milestone 4, tasks 4.1 and 4.4 (rticks totals)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: why rticks at T=50 add up to more than 50 Got: with CPUS=3 the total can be up to about 3 x T because each CPU charges its own running process; with CPUS=1 a small excess comes from the children starting before the pause and from partial ticks at both ends, while a large excess would point to double counting Verified: yes - checked where rticks++ runs in my code and compared the totals for CPUS=1 and CPUS=3 Used: to write the Analysis section in my own words. No code or report text was written with AI 

2026-12-14 [MK] Milestone 4, task 4.4 (report structure and locking)

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: who holds p->lock when rticks++ runs, and what goes in Design versus Results in the report and notebook Got: an explanation that p->lock is free while a process runs, so the increment must take it or sit inside yield(), and a summary of what the handout puts in Design, Results and Analysis Verified: yes - read my own trap.c and proc.c, and compared the section split with Section 9 of the handout Used: to organise my report. I wrote the text myself. No report text was written with AI 

2026-12-14 [MK] Milestone 4, task 4.3

Tool: ChatGPT Asked: "Explain how scheduler() and sched() cooperate in xv6-riscv, including the locking." Got: an explanation with round-robin code and a lock table. Verified: yes - checked each claim against my own kernel/proc.c. Used: for the AI check in section 4 of the report, which I wrote in my own words