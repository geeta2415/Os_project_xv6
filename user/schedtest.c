#include "kernel/types.h"
#include "user/user.h"

#define MAXCHILD 16

// usage: schedtest T workload1 [workload2 ...]
// Forks one child per workload, waits T ticks, then kills and reaps them.
int
main(int argc, char *argv[])
{
  int pids[MAXCHILD];
  int n = 0;

  if(argc < 3){
    fprintf(2, "usage: schedtest T workload...\n");
    exit(1);
  }
  int T = atoi(argv[1]);
  if(T <= 0 || argc - 2 > MAXCHILD){
    fprintf(2, "schedtest: bad T or too many workloads\n");
    exit(1);
  }

  for(int i = 2; i < argc; i++){
    int pid = fork();
    if(pid < 0){
      fprintf(2, "schedtest: fork failed\n");
      break;
    }
    if(pid == 0){
      char *args[] = { argv[i], 0 };
      exec(argv[i], args);
      fprintf(2, "schedtest: exec %s failed\n", argv[i]);
      exit(1);
    }
    pids[n++] = pid;
  }

  pause(T);

  for(int c = 0; c < n; c++)
    kill(pids[c]);
  for(int c = 0; c < n; c++)
    wait(0);
  exit(0);
}
