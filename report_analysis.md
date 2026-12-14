## 3. Analysis (including task 4.2b: lottery with CPUS=3)

**4.2(b): same experiment with CPUS=3** (tickets 10/40/20, 3 trials per T, data/lottery_cpu3.csv, plot data/plot_cpu3.png, script data/plot_cpu3.py).

| T (ticks) | Trials | Mean error (pp) | Min | Max |
|---|---|---|---|---|
| 50 | 3 | 15.28 | 14.59 | 16.47 |
| 200 | 3 | 14.82 | 14.49 | 15.06 |
| 1000 | 3 | 14.81 | 14.75 | 14.91 |

![Lottery, CPUS=3, tickets 10/40/20: observed share and error vs run length](data/plot_cpu3.png)

With 3 CPUs the shares are about one third each (for example 32%, 35%, 33% at T=1000), not the expected 14.3%, 57.1%, 28.6%. The error does not fall with run length, unlike CPUS=1 (3.20 pp at T=50 to 0.55 pp at T=1000). The reason is that three spin processes on three CPUs are always all runnable and each has a CPU, so they never compete and the lottery rarely has to choose. Tickets only decide who runs when there are more runnable processes than CPUs.

**Where measurement differs from expectation.**
1. iobound got 0 rticks in the baseline although it was scheduled about 250 times. It sleeps in pause(1) before a timer tick lands, and rticks counts only ticks that arrive while the process is running.
2. On CPUS=3 each spin got slightly less than T ticks (for example 176 to 199 at T=200, with the 10-ticket process lowest). Probably the shell and schedtest use some CPU and the low-ticket process waits more often; we did not verify this. In the baseline some values were a little above 500; we did not find the cause.
3. At T=50 on CPUS=1 the three rticks added up to more than 50 in the first run (about 72). We did not find out why, so we give no reason.
4. On CPUS=1 the error is 3.20 pp at T=50, 2.45 pp at T=200 and 0.55 pp at T=1000. The step from 50 to 200 is small and the ranges overlap, so the clear result is at T=1000.

**Limitations of the method.**
- rticks counts whole timer ticks, so CPU use shorter than a tick is invisible.
- The first CPUS=1 run used the same seed at every boot, so its trials at one T were nearly identical (T=200 gave 35/116/53 four times). It was rerun with a different seed per trial (31535 + T*10 + trial); the first data is kept in data/lottery_fixedseed.csv.
- Only 3 to 5 trials per T, so min and max are rough. In CPUS=1, T=200 has 4 trials because trial 4 failed twice and was dropped (cause not found).
- The baseline (M2) has one run per setup.
- The automatic CPUS=3 runs initially failed because the script's waits were too short for the slow VM (one tick took about 0.34 s); we lengthened them.

## 4. AI check (task 4.3)

We asked ChatGPT to explain how scheduler() and sched() cooperate. Its answer showed only a round-robin loop, which in our tree is true only for SCHED=RR (kernel/proc.c lines 484-505). With SCHED=LOTTERY (#ifdef at line 451) scheduler() makes two passes. It also lacked intr_off() (line 448), the found flag with wfi (line 509), nsched++, and mycpu()->intena = 0 after swtch. It wrote the panic as "sched running", but proc.c:532 has "sched RUNNING". We verified that sched() checks p->lock, noff == 1, state and interrupts (lines 528-534), saves and restores intena (lines 536 and 538), and that the lock is held across swtch.
