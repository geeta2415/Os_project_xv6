#include "kernel/types.h"
#include "user/user.h"

// A short burst of computation, then sleep for one tick, repeated forever.
int
main(void)
{
  volatile unsigned long x = 0;
  for(;;){
    for(unsigned long i = 0; i < 200000; i++)
      x += i;
    pause(1);
  }
}
