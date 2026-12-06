#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  struct pinfo good[4];

  printf("good buffer, max 4: %d\n", getpinfo(good, 4));              // expect 3 or so (init, sh, badptr)
  printf("bad pointer:        %d\n", getpinfo((struct pinfo*)0xffffffff, 4));  // expect -1
  printf("null pointer:       %d\n", getpinfo((struct pinfo*)0, 4));            // expect -1
  printf("max 0:              %d\n", getpinfo(good, 0));              // expect -1
  printf("max -1:             %d\n", getpinfo(good, -1));             // expect -1
  exit(0);
}
