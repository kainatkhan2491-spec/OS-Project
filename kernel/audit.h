#ifndef XV6_AUDIT_H
#define XV6_AUDIT_H

#define AUDIT_READ    1
#define AUDIT_WRITE   2
#define AUDIT_DELETE  3
#define AUDIT_EXECUTE 4
#define AUDIT_CREATE  5

#define AUDIT_SUCCESS 1
#define AUDIT_FAILED  0

#define MAX_AUDIT_LOGS 100

struct audit_log {
  int pid;
  int uid;
  int operation;
  int status;
  char filename[32];
  unsigned int time;
};

void audit_log(int operation, char *filename, int status);
int audit_read(int index, struct audit_log *log);
#endif