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

    struct input_id id;

    ioctl(fd, EVIOCGID, &id);
    printf("%d, %d, %d, %d\n", id.bustype, id.vendor, id.product, id.version);

    return EXIT_SUCCESS;
}
