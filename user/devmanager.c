#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
show_device(int id)
{
  struct devmon_info info;

  if (devmon(id, &info) < 0) {
    printf("Error: Unable to get device information.\n");
    return;
  }

  printf("\n----------------------------------------\n");
  printf("Device Name       : %s\n", info.name);
  printf("Device Type       : %s\n", info.type);
  printf("Device Status     : %s\n",
         info.status ? "Initialized" : "Not Initialized");
  printf("Read Operations   : %d\n", info.read_ops);
  printf("Write Operations  : %d\n", info.write_ops);
  printf("Interrupts        : %d\n", info.interrupts);
  printf("Device Errors     : %d\n", info.errors);
  printf("Total Operations  : %d\n", info.total_ops);
  printf("Total Response Time: %ld\n", info.total_response_time);
  printf("Average Response Time: %ld\n", info.avg_response_time);
  printf("----------------------------------------\n");
}

int
main(void)
{
  char buf[10];
  int choice;

  while (1) {
    printf("\n========================================\n");
    printf("       OPERATING SYSTEM PROJECT\n");
    printf("              MODULE 2\n");
    printf("       DEVICE DRIVER MANAGEMENT\n");
    printf("========================================\n");
    printf("1. View UART Console Information\n");
    printf("2. View VirtIO Disk Information\n");
    printf("3. Monitor All Devices\n");
    printf("4. Exit\n");
    printf("========================================\n");
    printf("Enter choice: ");

    gets(buf, sizeof(buf));
    choice = atoi(buf);

    if (choice == 1) {
      show_device(0);
    } else if (choice == 2) {
      show_device(1);
    } else if (choice == 3) {
      show_device(0);
      show_device(1);
    } else if (choice == 4) {
      printf("Exiting Device Manager...\n");
      break;
    } else {
      printf("Invalid choice! Try again.\n");
    }
  }

  exit(0);
}