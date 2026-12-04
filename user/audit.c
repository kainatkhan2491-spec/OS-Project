#include "kernel/types.h"
#include "kernel/audit.h"
#include "user/user.h"

int
main(void)
{
  struct audit_log log;
  int i;

  printf("PID  UID  OPERATION  FILE  STATUS  TIME\n");

  for (i = 0; i < MAX_AUDIT_LOGS; i++) {
    if (auditread(i, &log) < 0)
      break;

    printf("%d    %d    ", log.pid, log.uid);

    if (log.operation == AUDIT_READ)
      printf("READ");
    else if (log.operation == AUDIT_WRITE)
      printf("WRITE");
    else if (log.operation == AUDIT_DELETE)
      printf("DELETE");
    else if (log.operation == AUDIT_EXECUTE)
      printf("EXECUTE");
    else if (log.operation == AUDIT_CREATE)
  printf("CREATE");

    printf("    %s    ", log.filename);

    if (log.status == AUDIT_SUCCESS)
      printf("SUCCESS");
    else
      printf("FAILED");

    printf("    %d\n", log.time);
  }

  exit(0);
}