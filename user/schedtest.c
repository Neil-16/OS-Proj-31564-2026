#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // e.g. schedtest 500 spin spin iobound
  int ticks = atoi(argv[1]);
  int nchild = argc - 2;
  int pid[16];

  // 1) fork + exec each workload
  for (int i = 0; i < nchild; i++) {
    pid[i] = fork();
    if (pid[i] == 0) {
      char *args[] = { argv[2+i], 0 };
      exec(argv[2+i], args);
      printf("schedtest: exec %s failed\n", argv[2+i]);
      exit(1);
    }
  }

  // 2) let them run
  pause(ticks);

  // 3) snapshot
  struct pinfo buf[NPROC];
  int n = getpinfo(buf, NPROC);

  // 4) print one CSV line per child
  printf("pid,name,tickets,rticks,nsched\n");
  for (int i = 0; i < nchild; i++) {
    for (int j = 0; j < n; j++) {
      if (buf[j].pid == pid[i]) {
        printf("%d,%s,%d,%d,%d\n",
          buf[j].pid, buf[j].name, 0,          
          buf[j].rticks, buf[j].nsched);
        break;
      }
    }
  }

  // 5) kill + reap (avoid zombies)
  for (int i = 0; i < nchild; i++) kill(pid[i]);
  for (int i = 0; i < nchild; i++) wait(0);

  exit(0);
}