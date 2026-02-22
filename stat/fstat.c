// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <errno.h>

int fstat(int fd, struct stat *st)
{
	/* TODO: Implement fstat(). */
	if(syscall(5, fd, st) < 0)
	{
		errno = -syscall(5, fd, st);
		return -1;
	}
	return syscall(5, fd, st);
}
