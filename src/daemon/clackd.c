#include <bits/types/struct_timeval.h>
#include <linux/input.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdint.h>

#include "ckd_dev.h"

int main(void)
{
    struct ckd_err_stack st;
    ckd_err_stack_init(&st);

    int fd = open("/dev/input/event2", O_RDONLY);
    printf("%d\n", EV_KEY);
    uint8_t buf[4];

    ioctl(fd, EVIOCGBIT(0, sizeof(buf)), &buf);
    printf("0x%02x\n", buf[0]);
    
    return EXIT_SUCCESS;
}