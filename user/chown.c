#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 3) {
    printf("Usage: chown filename uid\n");
    exit(1);
  }

  int uid = atoi(argv[2]);

  if (chown(argv[1], uid) < 0) {
    printf("chown: failed\n");
    exit(1);
  }

  printf("Ownership changed successfully\n");
  exit(0);
}