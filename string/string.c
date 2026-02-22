// SPDX-License-Identifier: BSD-3-Clause

#include <string.h>

char *strcpy(char *destination, const char *source)
{
	/* TODO: Implement strcpy(). */
	for(int i = 0; source[i] != '\0'; i++){
		destination[i] = source[i];
	}
	destination[strlen(source)] = '\0';
	return destination;
}

char *strncpy(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncpy(). */
	for(size_t i = 0; i < len; i++){
		destination[i] = source[i];
	}
	return destination;
}

char *strcat(char *destination, const char *source)
{
	/* TODO: Implement strcat(). */
	int len = strlen(destination);
	int i;
	for (i = 0; source[i] != '\0'; i++) {
		destination[len + i] = source[i];
	}
	destination[len + i] = '\0';
	return destination;
}

char *strncat(char *destination, const char *source, size_t len)
{
	/* TODO: Implement strncat(). */
	int len2 = strlen(destination);
	size_t i;
	for (i = 0; i < len && source[i] != '\0'; i++) {
		destination[len2 + i] = source[i];
	}
	destination[len2 + i] = '\0';
	return destination;
}

int strcmp(const char *str1, const char *str2)
{
	/* TODO: Implement strcmp(). */
	for(int i = 0; str1[i] != '\0' || str2[i] != '\0'; i++){
		if(str1[i] != str2[i]){
			if(str1[i] < str2[i]){
				return -1;
			} else if (str1[i] > str2[i]){
				return 1;
			}
		}
	}
	return 0;
}

int strncmp(const char *str1, const char *str2, size_t len)
{
	/* TODO: Implement strncmp(). */
	for(size_t i = 0; i < len; i++){
		if(str1[i] != str2[i]){
			if(str1[i] < str2[i]){
				return -1;
			} else if (str1[i] > str2[i]){
				return 1;
			}
		}
	}
	return 0;
}

size_t strlen(const char *str)
{
	size_t i = 0;

	for (; *str != '\0'; str++, i++)
		;

	return i;
}

char *strchr(const char *str, int c)
{
	/* TODO: Implement strchr(). */
	for(int i = 0; str[i] != '\0'; i++){
		if(str[i] == c){
			return (char *)str + i;
		}
	}
	return NULL;
}

char *strrchr(const char *str, int c)
{
	/* TODO: Implement strrchr(). */
	for(int i = strlen(str) - 1; i >= 0; i--){
		if(str[i] == c){
			return (char *)str + i;
		}
	}
	return NULL;
}

char *strstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strstr(). */
	for(int i = 0; haystack[i] != '\0'; i++){
		if(haystack[i] == needle[0]){
			int j = 0;
			for(j = 0; needle[j] != '\0'; j++){
				if(haystack[i + j] != needle[j]){
					break;
				}
			}
			if(needle[j] == '\0'){
				return (char *)haystack + i;
			}
		}
	}
	return NULL;
}

char *strrstr(const char *haystack, const char *needle)
{
	/* TODO: Implement strrstr(). */
	for(int i = strlen(haystack) - 1; i >= 0; i--){
		if(haystack[i] == needle[0]){
			int j = 0;
			for(j = 0; needle[j] != '\0'; j++){
				if(haystack[i + j] != needle[j]){
					break;
				}
			}
			if(needle[j] == '\0'){
				return (char *)haystack + i;
			}
		}
	}
	return NULL;
}

void *memcpy(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memcpy(). */
	for(size_t i = 0; i < num; i++){
		((char *)destination)[i] = ((char *)source)[i];
	}
	return destination;
}

void *memmove(void *destination, const void *source, size_t num)
{
	/* TODO: Implement memmove(). */
	for(size_t i = 0; i < num; i++){
		((char *)destination)[i] = ((char *)source)[i];
	}
	return destination;
}

int memcmp(const void *ptr1, const void *ptr2, size_t num)
{
	/* TODO: Implement memcmp(). */
	for(size_t i = 0; i < num; i++){
		if(((char *)ptr1)[i] != ((char *)ptr2)[i]){
			if(((char *)ptr1)[i] < ((char *)ptr2)[i]){
				return -1;
			} else if (((char *)ptr1)[i] > ((char *)ptr2)[i]){
				return 1;
			}
		}
	}
	return 0;
}

void *memset(void *source, int value, size_t num)
{
	/* TODO: Implement memset(). */
	for(size_t i = 0; i < num; i++){
		((char *)source)[i] = value;
	}
	return source;
}
