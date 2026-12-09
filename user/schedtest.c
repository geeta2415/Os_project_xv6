#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

#define MAXCHILD 16

static struct pinfo buf[64];

// usage: schedtest T workload1 [workload2 ...]
// Forks one child per workload, waits T ticks, prints one CSV line per
// child (pid,name,tickets,rticks,nsched), then kills and reaps them.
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

  int got = getpinfo(buf, 64);
  for(int c = 0; c < n; c++){
    for(int j = 0; j < got; j++){
      if(buf[j].pid == pids[c]){
        printf("%d,%s,%d,%d,%d\n", buf[j].pid, buf[j].name,
               buf[j].tickets, buf[j].rticks, buf[j].nsched);
        break;
      }
    }
  }

  for(int c = 0; c < n; c++)
    kill(pids[c]);
  for(int c = 0; c < n; c++)
    wait(0);
  exit(0);
}
