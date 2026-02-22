#include <internal/syscall.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

unsigned int sleep(unsigned int seconds){
    timespec req = {seconds, 0};
    timespec rem = {0, 0};
    if (nanosleep(&req, &rem) < 0){
        return rem.seconds;
    }
    return 0;
}
