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

    ckd_dev_pool_scan(NULL, &st);

    printf("%zu\n", sizeof(struct timeval));
    
    return EXIT_SUCCESS;
}