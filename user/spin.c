#include "kernel/types.h"
#include "user/user.h"

// Pure CPU loop: never sleeps and makes no system calls in the loop.
int
main(void)
{
  volatile unsigned long x = 0;
  for(;;)
    x++;
}
