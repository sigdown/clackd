#include <fcntl.h>

int ckd_evdev_open(char *path)
{
    int fd = open(path, O_RDONLY);

    if (fd < 0) 
        return -1;

    return fd;
}