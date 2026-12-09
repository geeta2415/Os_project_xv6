#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static char *states[] = {
  "UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"
};

int
main(void)
{
  struct pinfo buf[64];
  int n = getpinfo(buf, 64);
  if(n < 0){
    fprintf(2, "ps: getpinfo failed\n");
    exit(1);
  }
  printf("PID\tSTATE\t\tNSYSCALL\tRTICKS\tNSCHED\tNAME\n");
  for(int i = 0; i < n; i++){
    printf("%d\t%s\t\t%d\t\t%d\t%d\t%s\n", buf[i].pid, states[buf[i].state],
           buf[i].nsyscall, buf[i].rticks, buf[i].nsched, buf[i].name);
  }
  exit(0);
}
