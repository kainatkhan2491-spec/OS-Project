#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: chmod filename permission\n");
    exit(1);
  }

  int perm = atoi(argv[2]);

  if (perm < 0 || perm > 7) {
    printf("Permission must be between 0 and 7\n");
    exit(1);
  }

  if (chmod(argv[1], perm) < 0) {
    printf("chmod: failed\n");
    exit(1);
  }

  printf("Permissions changed successfully\n");
  exit(0);
}