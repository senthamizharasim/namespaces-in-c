# Linux Namespace Programming in C

A collection of C programs demonstrating Linux kernel namespaces using system calls. Built for a VIT Chennai lab assignment.

## Files Included
* `uts.c`: Isolates the UTS namespace using unshare()
* `clone_pid.c`: Creates a new PID namespace using clone()
* `join_ns.c`: Joins an existing namespace using setns()

## Compilation Commands
gcc -Wall uts.c -o uts
gcc -Wall clone_pid.c -o clone_pid
gcc -Wall join_ns.c -o join_ns