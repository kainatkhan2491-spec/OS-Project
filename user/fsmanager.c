#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"
void
showmenu(void)
{
  printf("\n");
  printf("========================================\n");
  printf("        XV6 FILE SYSTEM MANAGER\n");
  printf("========================================\n");
  printf("          OPERATING SYSTEM PROJECT\n");
  printf("                MODULE 1\n");
  printf("         FILE SYSTEM MANAGEMENT\n");
  printf("----------------------------------------\n");
  printf("  Welcome to File System Manager!\n");
  printf("----------------------------------------\n");
  printf("  1. Create File\n");
  printf("  2. View Files\n");
  printf("  3. Manage File Permissions\n");
  printf("  4. Manage File Ownership\n");
  printf("  5. View File Information\n");
  printf("  6. View Audit Logs\n");
  printf("  7. Exit\n");
  printf("========================================\n");
}

int
main(void)
{
  int choice;
  char buf[10];
  while (1) {
    showmenu();

    printf("FS> ");
    gets(buf, sizeof(buf));
    choice = atoi(buf);

    switch (choice) {
    case 1: {
      char filename[32];

      printf("Enter file name: ");
      gets(filename, sizeof(filename));

      int fd = open(filename, O_CREATE | O_WRONLY);

      if (fd < 0) {
        printf("Error: File creation failed!\n");
      } else {
        close(fd);
        printf("File created successfully: %s\n", filename);
      }
      break;
    }
    case 2: {
      int pid = fork();

      if (pid == 0) {
        char *args[] = {"ls", 0};
        exec("ls", args);
        exit(0);
      } else if (pid > 0) {
        wait(0);
      }

      break;
    }
    case 3: {
      char filename[32];
      char perm_buf[10];
      int perm;

      printf("Enter file name: ");
      gets(filename, sizeof(filename));

      printf("Enter permission (0-7): ");
      gets(perm_buf, sizeof(perm_buf));
      perm = atoi(perm_buf);

      if (perm < 0 || perm > 7) {
        printf("Invalid permission! Enter 0-7.\n");
      } else if (chmod(filename, perm) < 0) {
        printf("Error: Permission change failed!\n");
      } else {
        printf("File permissions updated successfully!\n");
      }

      break;
    }
    case 4: {
      char filename[32];
      char uid_buf[10];
      int uid;

      printf("Enter file name: ");
      gets(filename, sizeof(filename));

      printf("Enter new Owner UID: ");
      gets(uid_buf, sizeof(uid_buf));
      uid = atoi(uid_buf);

      if (uid < 0) {
        printf("Invalid UID!\n");
      } else if (chown(filename, uid) < 0) {
        printf("Error: Ownership change failed!\n");
      } else {
        printf("File ownership updated successfully!\n");
      }

      break;
    }
    case 5: {
      char filename[32];
      struct stat st;

      printf("Enter file name: ");
      gets(filename, sizeof(filename));

      if (stat(filename, &st) < 0) {
        printf("Error: File not found!\n");
      } else {
        printf("\n---------- FILE INFORMATION ----------\n");
        printf("File Name: %s\n", filename);
        printf("Inode Number: %d\n", st.ino);
        printf("File Size: %ld bytes\n", st.size);
        printf("Owner UID: %d\n", st.uid);
        printf("Permissions: %d\n", st.perm);

        if (st.type == 1)
          printf("File Type: Directory\n");
        else if (st.type == 2)
          printf("File Type: Regular File\n");
        else if (st.type == 3)
          printf("File Type: Device\n");

        printf("--------------------------------------\n");
      }

      break;
    }
    case 6: {
      int pid = fork();

      if (pid == 0) {
        char *args[] = {"audit", 0};
        exec("audit", args);
        printf("Error: Unable to open audit logs!\n");
        exit(0);
      } else if (pid > 0) {
        wait(0);
      }

      break;
    }
    case 7:
      printf("Exiting File System Manager...\n");
      exit(0);
    default:
      printf("Invalid choice! Please select 1-7.\n");
    }
  }
}