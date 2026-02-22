// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	/* TODO: Implement malloc(). */
	void *p = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (p == NULL)
		return NULL;
	mem_list_add(p, size);
	return p;
}

void *calloc(size_t nmemb, size_t size)
{
	/* TODO: Implement calloc(). */
	void *p = mmap(NULL, nmemb * size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (p == NULL)
		return NULL;
	memset(p, 0, nmemb * size);
	mem_list_add(p, nmemb * size);
	return p;
}

void free(void *ptr)
{
	/* TODO: Implement free(). */
	if(ptr == NULL)
		return;
	struct mem_list *item = mem_list_find(ptr);
	munmap(ptr, item->len);
	mem_list_del(ptr);
	return;
}

void *realloc(void *ptr, size_t size)
{
	/* TODO: Implement realloc(). */
	void *p = NULL;
	if(ptr == NULL){
		p = malloc(size);
	} else if (size == 0){
		free(ptr);
		return ptr;
	} else{
		struct mem_list *item = mem_list_find(ptr);
		p = mremap(ptr, item->len, size, MREMAP_MAYMOVE);
	}
	return p;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	/* TODO: Implement reallocarray(). */
	void *p = NULL;
	if(ptr == NULL){
		struct mem_list *elem = mem_list_find(ptr);
		p = mremap(ptr, elem->len, nmemb * size, MREMAP_MAYMOVE);
	} else {
		p = mmap(NULL, nmemb * size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	}
	if(p == NULL)
		return NULL;
	mem_list_del(ptr);
	mem_list_add(ptr, nmemb * size);
	return p;
}
