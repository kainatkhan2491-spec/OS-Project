#include "types.h"
#include "riscv.h"
#include "param.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"
#include "audit.h"

struct {
  struct spinlock lock;
  struct audit_log logs[MAX_AUDIT_LOGS];
  int count;
} audit_table;

void
auditinit(void)
{
  initlock(&audit_table.lock, "audit");
  audit_table.count = 0;
}

void
audit_log(int operation, char *filename, int status)
{
  struct proc *p = myproc();

  acquire(&audit_table.lock);

  if (audit_table.count < MAX_AUDIT_LOGS) {
    struct audit_log *log = &audit_table.logs[audit_table.count++];

    log->pid = p->pid;
    log->uid = p->uid;
    log->operation = operation;
    log->status = status;
    safestrcpy(log->filename, filename, sizeof(log->filename));
    log->time = ticks;
  }
  

  release(&audit_table.lock);
}
int
audit_read(int index, struct audit_log *log)
{
  acquire(&audit_table.lock);
  if (index < 0 || index >= audit_table.count) {
    release(&audit_table.lock);
    return -1;
  }

  *log = audit_table.logs[index];

  release(&audit_table.lock);
  return 0;
}