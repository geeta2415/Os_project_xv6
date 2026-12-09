#include "kernel/types.h"
#include "user/user.h"

#define MAXCHILD 16

// usage: schedtest T workload1 [workload2 ...]
int
main(int argc, char *argv[])
{
  if(argc < 3){
    fprintf(2, "usage: schedtest T workload...\n");
    exit(1);
  }
  int T = atoi(argv[1]);
  if(T <= 0 || argc - 2 > MAXCHILD){
    fprintf(2, "schedtest: bad T or too many workloads\n");
    exit(1);
  }
  printf("schedtest: T=%d, %d workloads\n", T, argc - 2);
  exit(0);
}
