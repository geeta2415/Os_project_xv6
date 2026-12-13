import csv
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# (T, trial) -> list of (tickets, rticks) for the three processes
runs = defaultdict(list)
with open("data/lottery.csv") as f:
    for r in csv.DictReader(f):
        runs[(int(r["T"]), int(r["trial"]))].append((int(r["tickets"]), int(r["rticks"])))

points = defaultdict(list)   # T -> [(expected share, observed share)]
errors = defaultdict(list)   # T -> [mean absolute error of one trial, in percentage points]
for (T, trial), procs in sorted(runs.items()):
    total_tickets = sum(t for t, _ in procs)
    total_ticks = sum(r for _, r in procs)
    if total_ticks == 0:
        continue
    errs = []
    for t, r in procs:
        expected = t / total_tickets
        observed = r / total_ticks
        points[T].append((expected, observed))
        errs.append(abs(observed - expected) * 100)
    errors[T].append(sum(errs) / len(errs))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4.5))

ax1.plot([0, 0.7], [0, 0.7], "k--", label="observed = expected")
for T, pts in sorted(points.items()):
    ax1.scatter([p[0] for p in pts], [p[1] for p in pts], label="T = %d ticks" % T, alpha=0.7)
ax1.set_xlabel("Expected share (tickets / total tickets)")
ax1.set_ylabel("Observed share (rticks / total rticks)")
ax1.set_title("Observed vs expected CPU share\nlottery, CPUS=1, tickets 10/40/20")
ax1.legend()
ax1.grid(True, alpha=0.3)

Ts = sorted(errors)
for T in Ts:
    ax2.scatter([T] * len(errors[T]), errors[T], color="gray", alpha=0.6)
ax2.plot(Ts, [sum(errors[T]) / len(errors[T]) for T in Ts], "o-", label="mean over trials")
ax2.set_xscale("log")
ax2.set_xlabel("Run length T (ticks, log scale)")
ax2.set_ylabel("Mean absolute error of share (percentage points)")
ax2.set_title("Error vs run length\nlottery, CPUS=1, tickets 10/40/20")
ax2.legend()
ax2.grid(True, alpha=0.3)

fig.tight_layout()
fig.savefig("data/plot.png", dpi=150)

print("T, trials, mean error (pp), min, max")
for T in Ts:
    e = errors[T]
    print(T, len(e), round(sum(e) / len(e), 2), round(min(e), 2), round(max(e), 2))
