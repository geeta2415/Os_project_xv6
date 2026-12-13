## 1. Design (Misbah)

**Where the state lives.** The counters are fields of `struct proc` (kernel/proc.h).

| Field | Meaning | Written by | Protected by |
|---|---|---|---|
| `tickets` | lottery weight; 10 by default, inherited in `kfork` | `allocproc`, `kfork`, `sys_settickets` | `p->lock` |
| `nsched` | times the scheduler chose this process | `scheduler()` | `p->lock` |
| `rticks` | timer ticks that arrived while it was running | `usertrap` and `kerneltrap` (kernel/trap.c) | `p->lock` |

The random number state is a static variable in kernel/rand.c, protected by its own spinlock `randlock`, because up to 3 CPUs call `krand()` at once. `getpinfo` copies the fields while holding `p->lock`.

**Path from a timer interrupt to the next process (SCHED=LOTTERY).**

    timer interrupt
      -> usertrap (user mode) or kerneltrap (kernel mode)
      -> devintr -> clockintr: global ticks++
      -> which_dev == 2: acquire(&p->lock); p->rticks++; release(&p->lock)
      -> yield():  acquire(&p->lock); p->state = RUNNABLE
      -> sched():  swtch(&p->context, &c->context)        [p->lock held]
      -> scheduler() continues: c->proc = 0; release(&p->lock)
      -> pass 1: for each p: acquire; if RUNNABLE total += tickets; release
           total == 0 -> found = 0 -> wfi
      -> winner = krand() % total
      -> pass 2: for each p: acquire; if RUNNABLE:
           winner < p->tickets -> RUNNING, nsched++, c->proc = p,
                                  swtch(&c->context, &p->context)  [p->lock held]
           else winner -= p->tickets;  release
      -> the chosen process runs and releases p->lock

**Locking argument.** At most one `p->lock` is held at a time, so CPUs cannot deadlock on proc locks and `sched()` sees exactly one lock at `swtch`. The lock stays held across `swtch` so no other CPU can see the process as RUNNABLE and load its context while it is still being saved. Pass 1 releases each lock, so `total` is only a snapshot; pass 2 re-checks `state == RUNNABLE` under the lock before switching.

**Limitation.** If the table changes between the passes, `winner` may not land in any RUNNABLE process. Pass 2 then leaves `found = 0`, the CPU executes `wfi` until the next interrupt, and it redraws on the next loop. This is safe but wastes up to one tick on that CPU.
