#define _GNU_SOURCE
#include <sched.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s PID\n", argv[0]);
        return 1;
    }
    
    char path[128];
    snprintf(path, sizeof(path), "/proc/%s/ns/uts", argv[1]);
    
    int fd = open(path, O_RDONLY);
    if (fd == -1) { 
        perror("open"); 
        return 1; 
    }
    
    if (setns(fd, CLONE_NEWUTS) == -1) {
        perror("setns"); 
        return 1;
    }
    
    return 0;
}