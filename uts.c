#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(void) {
    if (unshare(CLONE_NEWUTS) == -1) {
        perror("unshare");
        return 1;
    }
    
    if (sethostname("ns-lab", 6) == -1) {
        perror("sethostname");
        return 1;
    }
    
    char host[128];
    gethostname(host, sizeof(host));
    printf("PID=%d hostname=%s\n", getpid(), host);
    
    return 0;
}