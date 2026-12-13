#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "audit.h"
#include "devmon.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
uint64
sys_auditread(void)
{
  int index;
  uint64 addr;
  struct audit_log log;

  argint(0, &index);
  argaddr(1, &addr);

  if (audit_read(index, &log) < 0)
    return -1;
  if (copyout(myproc()->pagetable, myproc()->sz, addr, (char *)&log,
              sizeof(log)) < 0) {
    return -1;
  }
  return 0;
}
uint64
sys_devmon(void)
{
  int id;
  uint64 addr;
  struct devmon_info info;

  argint(0, &id);
  argaddr(1, &addr);

  if (devmon_getinfo(id, &info) < 0)
    return -1;

  if (either_copyout(1, addr, (char *)&info, sizeof(info)) < 0)
    return -1;

  return 0;
}
// System Call Management

uint64
sys_getsyscallcount(void)
{
  return myproc()->syscall_count;
}

uint64
sys_getlastsyscall(void)
{
  return myproc()->last_syscall_status;
}

uint64
sys_setsyscalllimit(void)
{
  int limit;

  argint(0, &limit);

  if (limit <= 0)
    return -1;

  myproc()->syscall_limit = limit;
  myproc()->syscall_count = 0;

  return 0;
}
uint64
sys_getlastsyscallnumber(void)
{
  return myproc()->last_syscall;
}