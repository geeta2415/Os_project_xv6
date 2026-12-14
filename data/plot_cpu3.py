import csv, collections
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

exp = {10: 10/70*100, 40: 40/70*100, 20: 20/70*100}
rows = collections.defaultdict(list)
for r in csv.DictReader(open("data/lottery_cpu3.csv")):
    rows[(int(r["T"]), int(r["trial"]))].append((int(r["tickets"]), int(r["rticks"])))

err = collections.defaultdict(list)
share = collections.defaultdict(lambda: collections.defaultdict(list))
for (T, tr), v in sorted(rows.items()):
    tot = sum(x for _, x in v)
    e = 0
    for t, x in v:
        s = 100 * x / tot
        share[T][t].append(s)
        e += abs(s - exp[t])
    err[T].append(e / 3)
    print("T=%d trial=%d mean error = %.2f pp" % (T, tr, e / 3))
for T in sorted(err):
    print("T=%d: mean %.2f  min %.2f  max %.2f (pp)" % (T, sum(err[T])/len(err[T]), min(err[T]), max(err[T])))

fig, ax = plt.subplots(1, 2, figsize=(10, 4))
Ts = sorted(err)
for t in (10, 40, 20):
    ax[0].plot(Ts, [sum(share[T][t])/len(share[T][t]) for T in Ts], "o-", label="observed, %d tickets" % t)
    ax[0].axhline(exp[t], ls="--", lw=0.8)
ax[0].set_xscale("log"); ax[0].set_xlabel("run length T (ticks)")
ax[0].set_ylabel("CPU share (%)"); ax[0].legend(fontsize=7)
ax[0].set_title("CPUS=3: observed share (dashed = expected)")
ax[1].plot(Ts, [sum(err[T])/len(err[T]) for T in Ts], "o-")
ax[1].set_xscale("log"); ax[1].set_xlabel("run length T (ticks)")
ax[1].set_ylabel("mean share error (pp)"); ax[1].set_title("CPUS=3: error vs run length")
plt.tight_layout(); plt.savefig("data/plot_cpu3.png", dpi=120)
