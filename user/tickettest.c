#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static struct pinfo buf[64];

static void
show(char *who)
{
  int n = getpinfo(buf, 64);
  int me = getpid();
  for(int i = 0; i < n; i++)
    if(buf[i].pid == me)
      printf("%s tickets = %d\n", who, buf[i].tickets);
}

int
main(void)
{
  printf("settickets(0)    = %d (want -1)\n", settickets(0));
  printf("settickets(1001) = %d (want -1)\n", settickets(1001));
  printf("settickets(30)   = %d (want 0)\n", settickets(30));
  show("parent");
  if(fork() == 0){
    show("child");
    exit(0);
  }
  wait(0);
  exit(0);
}
