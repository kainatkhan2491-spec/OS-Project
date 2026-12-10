#include "types.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "devmon.h"

static struct {
  struct spinlock lock;
  struct devmon_info devices[DEV_COUNT];
} devmon;

void
devmon_init(void)
{
  initlock(&devmon.lock, "devmon");

  acquire(&devmon.lock);

  devmon.devices[DEV_UART].id = DEV_UART;
  safestrcpy(devmon.devices[DEV_UART].name, "UART Console", 16);
  safestrcpy(devmon.devices[DEV_UART].type, "Character", 16);
  devmon.devices[DEV_UART].status = 1;

  devmon.devices[DEV_DISK].id = DEV_DISK;
  safestrcpy(devmon.devices[DEV_DISK].name, "VirtIO Disk", 16);
  safestrcpy(devmon.devices[DEV_DISK].type, "Block", 16);
  devmon.devices[DEV_DISK].status = 1;

  release(&devmon.lock);
}

void
devmon_record_read(int id)
{
  if (id < 0 || id >= DEV_COUNT)
    return;

  acquire(&devmon.lock);
  devmon.devices[id].read_ops++;
  release(&devmon.lock);
}

void
devmon_record_write(int id)
{
  if (id < 0 || id >= DEV_COUNT)
    return;

  acquire(&devmon.lock);
  devmon.devices[id].write_ops++;
  release(&devmon.lock);
}

void
devmon_record_interrupt(int id)
{
  if (id < 0 || id >= DEV_COUNT)
    return;

  acquire(&devmon.lock);
  devmon.devices[id].interrupts++;
  release(&devmon.lock);
}

void
devmon_record_error(int id)
{
  if (id < 0 || id >= DEV_COUNT)
    return;

  acquire(&devmon.lock);
  devmon.devices[id].errors++;
  release(&devmon.lock);
}
void
devmon_record_response_time(int id, uint64 elapsed)
{
  if (id < 0 || id >= DEV_COUNT)
    return;

  acquire(&devmon.lock);

  devmon.devices[id].total_ops++;
  devmon.devices[id].total_response_time += elapsed;

  devmon.devices[id].avg_response_time =
    devmon.devices[id].total_response_time /
    devmon.devices[id].total_ops;

  release(&devmon.lock);
}
int
devmon_getinfo(int id, struct devmon_info *info)
{
  if (id < 0 || id >= DEV_COUNT || info == 0)
    return -1;

  acquire(&devmon.lock);
  *info = devmon.devices[id];
  release(&devmon.lock);

  return 0;
}
