## 2. Results (Misbah)

**Baseline: round-robin, T = 500 ticks (data/baseline.csv).**

| CPUs | Workload | rticks per process | Share |
|---|---|---|---|
| 1 | 3 spin | 167, 167, 167 | one third each |
| 1 | 2 spin + iobound | 250, 250, 0 | 50%, 50%, 0% |
| 3 | 3 spin | 503, 513, 503 | about one CPU each |
| 3 | 2 spin + iobound | 491, 487, 0 | about one CPU each; iobound 0 |

`tickets` is 0 in baseline.csv because it was measured in M2, before tickets existed.

**Lottery: tickets 10/40/20 (K = 35, from Misbah's ERP 31535), CPUS=1.** Expected shares are 14.3%, 57.1% and 28.6%. Error is the mean absolute difference between observed and expected share over the three processes, in percentage points.

| T (ticks) | Trials | Mean error (pp) | Min | Max |
|---|---|---|---|---|
| 50 | 5 | 3.20 | 1.90 | 4.95 |
| 200 | 4 | 2.45 | 1.76 | 2.95 |
| 1000 | 3 | 0.55 | 0.38 | 0.66 |

![Lottery, CPUS=1, tickets 10/40/20: observed vs expected share, and error vs run length](data/plot.png)

**What the data shows.** With one CPU, round-robin gives three spin processes one third each and two spin processes half each. The iobound process gets 0 rticks although it was scheduled about 250 times (CPUS=1): it sleeps before a timer tick arrives, so it is never the running process when a tick is counted. With three CPUs each spin process gets about one CPU's worth of ticks, probably because each CPU takes its own timer interrupts. For the lottery, the mean share error falls from 3.2 pp at T=50 to 0.55 pp at T=1000. The step from T=50 to T=200 is small and the ranges overlap, so the clear result is at T=1000, not an exact 1/sqrt(T) curve.

**Method and limitations.** Each trial uses its own seed, 31535 + T*10 + trial. The first run used the same seed at every boot (data/lottery_fixedseed.csv); its trials at one T were nearly identical (T=200 gave 35/116/53 four times), so they were not independent samples, which is why it was rerun. T=200 has 4 trials because trial 4 failed twice and was dropped (cause not found). With only 3 to 5 trials per length, the min and max are rough.
