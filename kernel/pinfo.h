#ifndef PINFO_H
#define PINFO_H

// One record per in-use process, filled by getpinfo().
// Shared by kernel and user code, so it uses only plain types.
struct pinfo {
  int  pid;
  int  state;      // value of enum procstate (see kernel/proc.h)
  char name[16];
  int  nsyscall;   // number of system calls made by the process
  int  rticks;     // timer ticks that arrived while it was running
  int  nsched;     // times the scheduler picked it
  int  tickets;    // 0 until task 3.1
};

#endif
