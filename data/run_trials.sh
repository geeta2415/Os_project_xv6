#!/bin/bash
# Runs schedtest under the lottery scheduler (CPUS=1) and appends rows to data/lottery.csv.
# Columns: trial,T,pid,tickets,rticks
# Run from the repo root after: make clean && make SCHED=LOTTERY fs.img
cd "$(dirname "$0")/.." || exit 1
OUT=data/lottery.csv
WORK="spin:10 spin:40 spin:20"
[ -e "$OUT" ] || echo "trial,T,pid,tickets,rticks" > "$OUT"

run_one() {   # $1 = T ; prints the CSV rows schedtest produced
  local T=$1
  pkill -f qemu-system-riscv64 2>/dev/null
  ( sleep 6; printf 'schedtest %s %s\n' "$T" "$WORK"; sleep $((T / 10 + 15)); printf '\001x' ) \
    | timeout $((T / 10 + 90)) make SCHED=LOTTERY qemu CPUS=1 2>&1 | tr -d '\r' > /tmp/trial.out
  pkill -f qemu-system-riscv64 2>/dev/null
  grep -E '^[0-9]+,spin,[0-9]+,[0-9]+,[0-9]+$' /tmp/trial.out
}

for T in 50 200 1000; do
  if [ "$T" = 1000 ]; then N=3; else N=5; fi
  for trial in $(seq 1 $N); do
    ok=0
    for attempt in 1 2; do
      rows=$(run_one "$T")
      if [ "$(echo "$rows" | grep -c .)" = 3 ]; then ok=1; break; fi
      echo "  T=$T trial=$trial attempt $attempt gave the wrong number of rows, retrying" >&2
    done
    if [ $ok = 1 ]; then
      echo "$rows" | awk -F, -v tr="$trial" -v T="$T" '{print tr","T","$1","$3","$4}' >> "$OUT"
      echo "T=$T trial=$trial OK"
    else
      echo "T=$T trial=$trial FAILED (see /tmp/trial.out)" >&2
    fi
  done
done
echo "finished"
