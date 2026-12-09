#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  for (;;) {
    for (int i = 0; i < 1000000; i++)   // short burst
      ;
    pause(1);   // sleep 1 tick 
  }
  return 0;
}