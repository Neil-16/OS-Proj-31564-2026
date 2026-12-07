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

I reset nsyscall counter in freeproc function because that is where the rest of the variables were freed. I suppose allocating it in allocproc would also work.