#define _GNU_SOURCE
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mount.h>

static int child(void *arg) {
    sethostname("combo-ns", 8);
    printf("Inside child! PID: %d\n", getpid());
    mount("none", "/tmp", "tmpfs", 0, "");
    execlp("sh", "sh", NULL);
    return 1;
}

int main() {
    char *stack = malloc(1024 * 1024);
    pid_t pid = clone(child, stack + (1024 * 1024), CLONE_NEWPID | CLONE_NEWUTS | CLONE_NEWNS | SIGCHLD, NULL);
    waitpid(pid, NULL, 0);
    return 0;
}