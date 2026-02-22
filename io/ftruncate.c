// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int ftruncate(int fd, off_t length)
{
    if (syscall(77, fd, length) < 0){
        errno = -syscall(77, fd, length);
        return -1;
    }
    return 0;
}
