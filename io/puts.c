#include <stdio.h>
#include <string.h>
#include <internal/syscall.h>

int puts(const char *s)
{
    syscall(1, 1, s, strlen(s));
    syscall(1, 1, "\n", 1);
    return 1;
}
