#include <stdio.h>
#include <string.h>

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

const char *ckd_strerror(int errnum)
{
    switch (errnum) {
    case CKD_EINIT:
        return "Cannot init";
    case CKD_EADD:
        return "Failed to add";
    case CKD_ESCAN:
        return "Failed to scan device directory";
    case CKD_EOPEN:
        return "Failed to open resource";
    case CKD_EPARSE:
        return "Parse error";
    default:
        return "Unknown error";
    }
}

const char *ckd_std_strerror_wrap(int errnum)
{
    return strerror(errnum);
}

void ckd_backtrace(struct ckd_err_stack *stack)
{
    if (!stack)
        return;

    if (stack->truncated)
        printf("Warning! Error stack is truncated.\n");

    for (size_t i = stack->len; i-- > 0; ) {
        struct ckd_err_frame *frame = &stack->frames[i];
        ckd_strerror_fn *fn = frame->strerror;

        fprintf(stderr, "at %s:%d \n    -> in function %s \n    -> with errnum %d: \n    -> %s\n",
                frame->file, frame->line, frame->func, frame->errnum,
                fn(frame->errnum));
    }
}
