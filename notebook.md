wajihabbas@Wajih-ka-Laptop:/mnt/e/Projects/OS-Proj$ cd xv6-riscv
wajihabbas@Wajih-ka-Laptop:/mnt/e/Projects/OS-Proj/xv6-riscv$ gdb-multiarch -q -x .gdbinit
warning: File "/mnt/e/Projects/OS-Proj/xv6-riscv/.gdbinit" auto-loading has been declined by your `auto-load safe-path' set to "$debugdir:$datadir/auto-load".
To enable execution of this file add
        add-auto-load-safe-path /mnt/e/Projects/OS-Proj/xv6-riscv/.gdbinit
line to your configuration file "/home/wajihabbas/.config/gdb/gdbinit".
To completely disable this security protection add
        set auto-load safe-path /
line to your configuration file "/home/wajihabbas/.config/gdb/gdbinit".
For more information about this security protection see the
"Auto-loading safe path" section in the GDB manual.  E.g., run from the shell:
        info "(gdb)Auto-loading safe path"
The target architecture is set to "riscv:rv64".
warning: No executable has been specified and target does not support
determining executable automatically.  Try using the "file" command.
0x0000000000001000 in ?? ()
(gdb) b syscall
Breakpoint 1 at 0x80002884: file kernel/syscall.c, line 138.
(gdb) c
Continuing.

Breakpoint 1, syscall () at kernel/syscall.c:138
138     {
(gdb) delete
(gdb) c
Continuing.
^C
Program received signal SIGINT, Interrupt.
scheduler () at kernel/proc.c:441
441         intr_on();
(gdb) b syscall
Breakpoint 2 at 0x80002884: file kernel/syscall.c, line 138.
(gdb) c
Continuing.

Breakpoint 2, syscall () at kernel/syscall.c:138
138     {
(gdb) bt
#0  syscall () at kernel/syscall.c:138
#1  0x000000008000263e in usertrap () at kernel/trap.c:68
#2  0x0000003ffffff09c in ?? ()
(gdb) p/x p->trapframe->a7 
value has been optimized out
(gdb) finish
Run till exit from #0  syscall () at kernel/syscall.c:138
usertrap () at kernel/trap.c:81
81        if (killed(p))
(gdb) p/x p->trapframe->a0
$1 = 0x1
(gdb) c
Continuing.

Breakpoint 2, syscall () at kernel/syscall.c:138
138     {
(gdb) bt
#0  syscall () at kernel/syscall.c:138
#1  0x000000008000263e in usertrap () at kernel/trap.c:68
#2  0x0000003ffffff09c in ?? ()
(gdb) c
Continuing.

Breakpoint 2, syscall () at kernel/syscall.c:138
138     {
(gdb) c
Continuing.

Breakpoint 2, syscall () at kernel/syscall.c:138
138     {
(gdb) c
Continuing.

Breakpoint 2, syscall () at kernel/syscall.c:138
138     {
(gdb) n
140       struct proc *p = myproc();
(gdb) n
142       num = p->trapframe->a7;
(gdb) p/x p->trapframe->a7
$2 = 0x3
(gdb) p/d num
$3 = <optimized out>
(gdb) delete 2
(gdb) c
Continuing.


^C
Program received signal SIGINT, Interrupt.
scheduler () at kernel/proc.c:441
441         intr_on();
(gdb) b kernel/syscall.c:142 if p->trapframe->a7 == 16
Breakpoint 3 at 0x80002896: file kernel/syscall.c, line 142.
(gdb) c
Continuing.

Breakpoint 3, syscall () at kernel/syscall.c:142
142       num = p->trapframe->a7;
(gdb) bt
#0  syscall () at kernel/syscall.c:142
#1  0x000000008000263e in usertrap () at kernel/trap.c:68
#2  0x0000003ffffff09c in ?? ()
(gdb) p/d p->trapframe->a7
$4 = 16
(gdb) finish
Run till exit from #0  syscall () at kernel/syscall.c:142
usertrap () at kernel/trap.c:81
81        if (killed(p))
(gdb) p/d p->trapframe->a0
$5 = 1
(gdb) 


While setting up gdb, I set up a breakpoint before the system completely boot. So as there was no command given to qemu the system just hung. To fix that I deleted the first breakpoint then after the system booted i placed another breakpoint and called ls in the main terminal. after tracing the call using gdb, the system call I was tracing turned out to be wait() as a7 = 3. 
The second time I called echo in the main terminal and then  after tracing the call using gdb, the system call I was tracing turned out to be SYS_write as a7 = 16. 

the numbered steps from the ecall instruction to the first line of sys_getpinfo are:

1. ps calls getpinfo(list, NPROC). That is not the real kernel function, it is the stub in usys.S which does li a7, SYS_getpinfo (23) and then ecall. The two arguments are already in a0 and a1.
2. ecall traps into the kernel. The cpu switches from user mode to supervisor mode and jumps to the address in stvec. The kernel set stvec to uservec in trampoline.S, not to usertrap directly.
3. uservec saves all the user registers into the trapframe, a0 to a7 included. It saves the user a0 in sscratch first so it can use a0 to point at the trapframe, then puts it into trapframe->a0 later.
4. uservec loads the kernel stack pointer from trapframe->kernel_sp, the hartid from kernel_hartid, and the address of usertrap() from kernel_trap.
5. uservec writes trapframe->kernel_satp into satp to switch to the kernel page table, and does sfence.vma so the old user TLB entries are gone.
6. uservec jumps to usertrap() with jalr.
7. usertrap() saves sepc into p->trapframe->epc, sees scause == 8 which means a syscall from user mode, adds 4 to epc so it returns to the instruction after ecall, changes stvec to kernelvec so traps in the kernel go to kerneltrap, turns interrupts on and calls syscall().
8. syscall() gets myproc(), reads the syscall number from p->trapframe->a7, and checks it is in range and that syscalls[num] is not null.
9. syscall() looks up syscalls[23], which is sys_getpinfo from the table in syscall.c, and calls it. Its return value will be written back to p->trapframe->a0 after it returns.
10. sys_getpinfo starts: it takes arg 0 with argaddr as the user address, arg 1 with argint as max, then calls getpinfo(buf, max).

I reset nsyscall counter in freeproc function because that is where the rest of the variables were freed. I suppose allocating it in allocproc would also work.

2.4
Prediction: 
(a) As there are 3 same processes (spin), the scheduler should pick them roughly equal times
(b) The iobound process should be picked slightly less times than spin because it also sleeps for a tick while spin doesn't. So the cpu may not find it in a runnable state when running on the scheduler thread.

Measurement:
I ran schedtest 200 with each set of workloads on CPUS=1 and CPUS=3. rticks is the tick count so it is what shows the cpu share, nsched only tells me how many times the process was picked.

CPUS=1:
(a) 3 spin gave rticks 67, 67, 67. That is 67 out of 201 = 33.3% each, so prediction (a) is basically exact. nsched was 72, 68, 68, which is a little higher than rticks because nsched also counts the picks during fork/exec before the 200 tick window starts and the last pick when I kill them, while rticks only goes up on a timer tick.
(b) 2 spin + 1 iobound gave rticks 100, 100, 0. So the two spins got 50% each and iobound got 0%. My prediction (b) was wrong. I said iobound should be picked slightly less, but it got none of the ticks.
The reason is that iobound was still picked 100 times (nsched 100) but its rticks stayed 0. The burst in iobound is only a loop of 1000000 doing nothing, which finishes in less than one timer tick. rticks only goes up inside yield(), which runs when a timer interrupt arrives while the process is running. iobound always finishes its burst and calls pause(1) before that happens, so it goes to sleep without ever being hit by a tick. pause(1) sleeps until the next tick, then it wakes, does another short burst, sleeps again. So it does run, but it never gets a tick counted while running. This is because scheduler() only switches to a process with state == RUNNABLE. While iobound is sleeping it is not in the runnable pool, so the two spins take all 200 ticks between them. 

CPUS=3:
(a) 3 spin gave rticks 200, 199, 198. The sum is 597, basically 3 * 200, so each spin got a whole cpu for the whole window (200 ticks = 100% of one cpu, which is 33% of the total 3 cpus). nsched was about 200 each. The share is the same as CPUS=1 but now it is in parallel instead of time slicing.
(b) 2 spin + 1 iobound gave rticks 200, 199, 0. iobound still gets 0 because its burst is still shorter than a tick. The two spins each get their own cpu at 100%, so the third cpu is mostly idle. 