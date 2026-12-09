#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pinfo.h"
#include "user/user.h"

struct pinfo list[NPROC];

int main(){
    int n = getpinfo(list, NPROC);

    for(int i = 0; i < n; i++){
        printf("pid: %d, name: %s, state: %d, n: %d, rticks: %d, nsched: %d\n",
            list[i].pid, list[i].name, list[i].state, 
            list[i].nsyscall, list[i].rticks, list[i].nsched);
    }

    return 0;
}