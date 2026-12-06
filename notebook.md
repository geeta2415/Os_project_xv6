# Lab notebook

Team: Misbah Kalwar and Geeta

## Entry 1: Misbah Kalwar (task 1.1)

### gdb trace A: first system call that reaches syscall()
~~~
Trace A: first call that reaches syscall()

(gdb) b syscall
Breakpoint 1 at 0x800027a6: file kernel/syscall.c, line 138.
(gdb) c
Continuing.
[Switching to Thread 1.2]

Thread 2 hit Breakpoint 1, syscall () at kernel/syscall.c:138
138	{
(gdb) n
140	  struct proc *p = myproc();
(gdb) bt
#0  syscall () at kernel/syscall.c:140
#1  0x0000000080002560 in usertrap () at kernel/trap.c:68
#2  0x0000003ffffff09c in ?? ()
(gdb) n
142	  num = p->trapframe->a7;
(gdb) p p->name
$1 = "init", '\000' <repeats 11 times>
(gdb) p/x p->trapframe->a7
$2 = 0xf
(gdb) n
143	  if (num > 0 && num < NELEM(syscalls) && syscalls[num]) {
(gdb) n
146	    p->trapframe->a0 = syscalls[num]();
(gdb) n
usertrap () at kernel/trap.c:81
81	  if (killed(p))
(gdb) p/x p->trapframe->a0
$3 = 0x0
~~~

### gdb trace B: second system call (write)
~~~
(gdb) b sys_write
Breakpoint 1 at 0x80004c1c: file kernel/sysfile.c, line 84.
(gdb) c
Continuing.

Thread 1 hit Breakpoint 1, sys_write () at kernel/sysfile.c:84
84	{
(gdb) c
Continuing.

Thread 1 hit Breakpoint 1, sys_write () at kernel/sysfile.c:84
84	{
(gdb) bt
#0  sys_write () at kernel/sysfile.c:84
#1  0x00000000800027e0 in syscall () at kernel/syscall.c:146
#2  0x0000000080002560 in usertrap () at kernel/trap.c:68
#3  0x0000003ffffff09c in ?? ()
(gdb) p cpus[$tp].proc->name
$1 = "init", '\000' <repeats 11 times>
(gdb) p/x cpus[$tp].proc->trapframe->a7
$2 = 0x10
(gdb) finish
Run till exit from #0  sys_write () at kernel/sysfile.c:84
0x00000000800027e0 in syscall () at kernel/syscall.c:146
146	    p->trapframe->a0 = syscalls[num]();
Value returned is $3 = 1
(gdb) n
usertrap () at kernel/trap.c:81
81	  if (killed(p))
(gdb) p/x cpus[$tp].proc->trapframe->a0
$4 = 0x1

Notes: I continued once past the first write stop and traced the second one. I used cpus[$tp].proc instead of p because inside sys_write a local variable named p hides the process pointer.
~~~

### What I recorded
- Backtrace: sys_write() was called by syscall() (kernel/syscall.c:146), which was called by usertrap() (kernel/trap.c:68), which was entered from the trampoline code (gdb shows it as ??).
- Trace A (first call): process init, a7 = 0xf (15, SYS_open), return value 0.
- Trace B (write): process init, a7 = 0x10 (16, SYS_write), sys_write returned 1, and a0 = 0x1 afterwards.
- The return value is written into the saved register p->trapframe->a0 at kernel/syscall.c line 146.
- write returned 1 because the user printf prints one character at a time (putc in user/printf.c).

### Steps from ecall to the first line of sys_getpinfo
1. My program calls getpinfo(). This is not the real kernel code. It is a tiny stub that usys.pl generates into user/usys.S.
2. The stub puts the system call number (SYS_getpinfo, defined in kernel/syscall.h) into register a7. The two arguments, buf and max, are already sitting in a0 and a1. Then the stub runs the ecall instruction.
3. ecall is the actual jump into the kernel. The hardware switches to supervisor mode, saves the current pc in sepc, sets scause to 8 (a system call from user mode), turns interrupts off, and jumps to the address in stvec, which is uservec in the trampoline page. It does not save any registers or change the page table, so the software after it has to do that.
4. uservec (kernel/trampoline.S) saves all the user registers into the process's trapframe. Then it loads the kernel stack pointer and the kernel page table (satp), and jumps to usertrap().
5. usertrap() (kernel/trap.c) saves sepc into p->trapframe->epc and sees that scause is 8, so it is a system call. It adds 4 to epc so that we come back to the instruction after ecall, turns interrupts back on, and calls syscall(). In my gdb backtrace this call was at trap.c:68.
6. syscall() (kernel/syscall.c) reads the number from p->trapframe->a7 (line 142) and checks that it is valid.
7. It uses that number to look up the handler in the syscalls[] table, which gives it sys_getpinfo, and calls it (line 146).
8. Now the first line of sys_getpinfo runs. It reads its arguments from the trapframe with argaddr(0, ...) and argint(1, ...).

On the way back (not part of the question, but I noticed it in the trace): the return value is stored in p->trapframe->a0. usertrap() goes to usertrapret(), then userret restores the registers and sret returns to user mode, where my program sees a0 as the return value of getpinfo().
