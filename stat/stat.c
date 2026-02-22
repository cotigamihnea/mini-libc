// SPDX-License-Identifier: BSD-3-Clause

#include <sys/stat.h>
#include <internal/syscall.h>
#include <fcntl.h>
#include <errno.h>

int stat(const char *restrict path, struct stat *restrict buf)
{
	/* TODO: Implement stat(). */
	if(syscall(4, path, buf) < 0)
	{
		errno = -syscall(4, path, buf);
		return -1;
	}
	return syscall(4, path, buf);
}
