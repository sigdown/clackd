#include "ckd_err.h"

void ckd_err_stack_init(struct ckd_err_stack *stack)
{
    stack->len = 0;
    stack->truncated = false;
}

void ckd_err_stack_push(struct ckd_err_stack *stack, struct ckd_err_frame frame)
{
    if (!stack)
        return;

    if (stack->len + 1 > CKD_ERR_STACK_CAP) {
        stack->truncated = true;
        return;
    }

    stack->frames[stack->len] = frame;
    stack->len++;
}
