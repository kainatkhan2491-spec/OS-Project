#ifndef DEVMON_H
#define DEVMON_H

#define DEV_UART  0
#define DEV_DISK  1
#define DEV_COUNT 2

struct devmon_info {
  int id;
  char name[16];
  char type[16];
  int status;
  uint read_ops;
  uint write_ops;
  uint interrupts;
  uint errors;
  uint total_ops;
  uint64 total_response_time;
  uint64 avg_response_time;
};

void devmon_init(void);
void devmon_record_read(int id);
void devmon_record_write(int id);
void devmon_record_interrupt(int id);
void devmon_record_error(int id);
void devmon_record_response_time(int id, uint64 elapsed);
int devmon_getinfo(int id, struct devmon_info *info);


#endif
