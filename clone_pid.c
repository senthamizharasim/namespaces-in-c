#define _GNU_SOURCE
#include <sched.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int child(void *arg) {
    printf("Inside: PID=%d\n", getpid());
    execlp("sh", "sh", "-c", "ps -ef", NULL);
    perror("execlp");
    return 1;
}

int main(void) {
    const int size = 1024 * 1024;
    char *stack = malloc(size);
    if (!stack) return 1;
    
    pid_t pid = clone(child, stack + size, CLONE_NEWPID | SIGCHLD, NULL);
    if (pid == -1) { 
        perror("clone"); 
        return 1; 
    }
    
    waitpid(pid, NULL, 0);
    return 0;
}