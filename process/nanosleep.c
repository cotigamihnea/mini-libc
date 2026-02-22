#include <internal/syscall.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

int nanosleep(const timespec *req, const timespec *rem){
    int x = syscall(35, req, rem);
    if (x < 0) {
        errno = -x;
        return -1;
    }
    return x;
}
