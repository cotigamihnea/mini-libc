// SPDX-License-Identifier: BSD-3-Clause

#include <unistd.h>
#include <internal/syscall.h>
#include <errno.h>

int truncate(const char *path, off_t length)
{
	/* TODO: Implement truncate(). */
	if(syscall(76, path, length) < 0){
		errno = -syscall(76, path, length);
		return -1;
	}
	return syscall(76, path, length);
}
