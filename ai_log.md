# AI-LOG

Team member using AI tools so far: Misbah Kalwar [MK]

2026-12-09 [MK] Milestone 2, tasks 2.2-2.3

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: to check my draft answers about why spin uses volatile, why the iobound burst is short, and why spin shows RUNNABLE on one CPU but RUNNING on three Got: corrections - volatile only matters if the loop could be optimized away; the burst must be short compared to a time slice; ps is itself the running process when it takes its snapshot Verified: yes - compared with my own spin.c and iobound.c and with what ps showed in xv6 Used: I rewrote my explanations in my own words in notebook.md 

2026-12-09 [MK] Milestone 2, task 2.3

Tool: Claude Sonnet 5.5 (Anthropic), chat interface Asked: what schedtest.c has to do and which pitfalls to watch for (print before kill, reap every child, only print my children's lines), and how to read my result of 25/26/0 rticks for spin/spin/iobound on CPUS=1 Got: a list of steps and pitfalls, and an explanation that rticks counts timer ticks that arrive while a process runs, so a short-burst process such as iobound is rarely charged even though it was scheduled 29 times Verified: yes - wrote and ran schedtest.c myself and checked the output against ps Used: to understand my results for the notebook. I wrote schedtest.c myself; no AI-written code was used.