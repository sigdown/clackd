#include <stdlib.h>

#include "ckd_dev.h"

int main(void)
{
    struct ckd_err_stack st;
    ckd_err_stack_init(&st);

    ckd_dev_pool_scan(NULL, &st);

    return EXIT_SUCCESS;
}