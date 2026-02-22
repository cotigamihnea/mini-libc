// SPDX-License-Identifier: BSD-3-Clause

#include <sys/mman.h>
#include <errno.h>
#include <internal/syscall.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset)
{
	/* TODO: Implement mmap(). */
	long long int x = syscall(9, addr, length, prot, flags, fd, offset);
	if (x < 0) {
		errno = -x;
		return MAP_FAILED;
	}
	return ((void *) x);
}

void *mremap(void *old_address, size_t old_size, size_t new_size, int flags)
{
	/* TODO: Implement mremap(). */
	long long int x = syscall(25, old_address, old_size, new_size, flags);
	if (x < 0) {
		errno = -x;
		return MAP_FAILED;
	}
	return ((void *) x);
}
int munmap(void *addr, size_t length)
{
	/* TODO: Implement munmap(). */
	long long int x = syscall(11, addr, length);
	if(x < 0)
	{
		errno = -x;
		return -1;
	}
	return 0;
}
