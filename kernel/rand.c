#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

// xorshift32 random number generator shared by all CPUs.
// The lock protects the state, because up to 3 CPUs call krand().
static struct spinlock randlock;
static uint rstate = 1;

void
ksrand(uint seed)
{
  initlock(&randlock, "rand");
  acquire(&randlock);
  rstate = seed ? seed : 1;
  release(&randlock);
}

uint
krand(void)
{
  acquire(&randlock);
  uint x = rstate;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  rstate = x;
  release(&randlock);
  return x;
}
