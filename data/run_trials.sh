#!/bin/bash
# Lottery experiment, CPUS=1. Each trial boots with its own seed: SEED = 31535 + T*10 + trial.
# Columns: trial,T,pid,tickets,rticks   (run from anywhere; needs a prior make clean)
cd "$(dirname "$0")/.." || exit 1
OUT=data/lottery.csv
WORK="spin:10 spin:40 spin:20"
[ -e "$OUT" ] || echo "trial,T,pid,tickets,rticks" > "$OUT"

run_one() {   # $1 = T, $2 = seed
  local T=$1 S=$2
  pkill -f qemu-system-riscv64 2>/dev/null
  rm -f kernel/main.o kernel/kernel
  make SCHED=LOTTERY SEED=$S kernel/kernel fs.img > /tmp/build.log 2>&1 || { echo "build failed" >&2; return; }
  ( sleep 6; printf 'schedtest %s %s\n' "$T" "$WORK"; sleep $((T / 10 + 15)); printf '\001x' ) \
    | timeout $((T / 10 + 90)) make SCHED=LOTTERY SEED=$S qemu CPUS=1 2>&1 | tr -d '\r' > /tmp/trial.out
  pkill -f qemu-system-riscv64 2>/dev/null
  grep -E '^[0-9]+,spin,[0-9]+,[0-9]+,[0-9]+$' /tmp/trial.out
}

for T in 50 200 1000; do
  if [ "$T" = 1000 ]; then N=3; else N=5; fi
  for trial in $(seq 1 $N); do
    S=$((31535 + T*10 + trial)); ok=0
    for attempt in 1 2; do
      rows=$(run_one "$T" "$S")
      if [ "$(echo "$rows" | grep -c .)" = 3 ]; then ok=1; break; fi
      echo "  T=$T trial=$trial attempt $attempt: wrong number of rows, retrying" >&2
    done
    if [ $ok = 1 ]; then
      echo "$rows" | awk -F, -v tr="$trial" -v T="$T" '{print tr","T","$1","$3","$4}' >> "$OUT"
      echo "T=$T trial=$trial seed=$S OK"
    else
      echo "T=$T trial=$trial FAILED" >&2
    fi
  done
done
echo "finished"
