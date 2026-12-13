
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
showmenu(void)
{
  printf("\n");
  printf("========================================\n");
  printf("       XV6 SYSTEM CALL MANAGER\n");
  printf("========================================\n");
  printf("         OPERATING SYSTEM PROJECT\n");
  printf("                MODULE 3\n");
  printf("        SYSTEM CALL MANAGEMENT\n");
  printf("----------------------------------------\n");
  printf("  Welcome to System Call Manager!\n");
  printf("----------------------------------------\n");
  printf("  1. Test System Call Tracing\n");
  printf("  2. View System Call Usage\n");
  printf("  3. Test System Call Usage Limit\n");
  printf("  4. View Last System Call Status\n");
  printf("  5. Exit\n");
  printf("========================================\n");
}

int
main(void)
{
  int choice;
  char buf[10];

  while (1) {
    showmenu();

    printf("SYS> ");
    gets(buf, sizeof(buf));
    choice = atoi(buf);

    switch (choice) {
    case 1:
      printf("\nTesting System Call Tracing...\n");
      getpid();
      write(1, "System Call Test\n", 17);
      printf("Check kernel output for tracing details.\n");
      break;

    case 2:
      printf("\nSystem Call Usage Monitoring\n");
      printf("Total System Calls: %d\n", getsyscallcount());
      break;

    case 3:
      printf("\nSystem Call Usage Limit Test\n");

      printf("Setting system call limit to 20...\n");

      if (setsyscalllimit(20) < 0) {
        printf("Failed to set system call limit.\n");
        break;
      }

      printf("Generating system calls...\n");

      for (int i = 1; i <= 30; i++) {
        int result = getpid();

        printf("Call %d: Return = %d\n", i, result);

        if (result == -1) {
          printf("System call limit reached!\n");
          break;
        }
      }

      break;

    case 4: {
      printf("\nSystem Call Return Status Monitoring\n");

      int syscall_number = getlastsyscallnumber();
      int status = getlastsyscall();

      printf("Last System Call Number: %d\n", syscall_number);
      printf("Last System Call Return Value: %d\n", status);

      if (status < 0) {
        printf("Status: Failed\n");
      } else {
        printf("Status: Successful\n");
      }

      break;
    }

    break;

    case 5:
      printf("Exiting System Call Manager...\n");
      exit(0);

    default:
      printf("Invalid choice! Please select 1-5.\n");
    }
  }
}
