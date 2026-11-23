#include <stdio.h>
#include <string.h>

#include "ckd_err.h"

void ckd_err_stack_init(struct ckd_err_stack *es)
{
    es->len = 0;
    es->truncated = false;
}

void ckd_err_push(struct ckd_err_stack *es, struct ckd_err_info info)
{
    if (!es)
        return;

    if (es->len + 1 > CKD_ERR_STACK_CAP) {
        es->truncated = true;
        return;
    }

    es->items[es->len] = info;
    es->len++;
}

const char *ckd_strdom(enum ckd_err_dom dom, int errnum)
{
    switch (dom) {
    case CKD_ERR_DOM_POSIX:
        return strerror(errnum);
    case CKD_ERR_DOM_FDP:
        return ckd_strerr_fd_pool(errnum);
    default:
        return "clackd unknown error";
    }
}

const char *ckd_strerr_fd_pool(int errnum)
{
    switch (errnum) {
    case CKD_ERR_FDP_INIT:
        return "Failed to init clackd fd pool";
    case CKD_ERR_FDP_ADD:
        return "Failed to add fd to pool";
    default:
        return "Unknown fd pool error";
    }
}

void ckd_backtrace(struct ckd_err_stack *es)
{
    for (size_t i = 0; i < es->len; ++i) {
        struct ckd_err_info cur = es->items[i];
        fprintf(stderr, "at %s:%d; func: %s, domain: %d, errnum: %d; msg: %s\n",
                cur.file, cur.line, cur.func, cur.dom, cur.errnum,
                ckd_strdom(cur.dom, cur.errnum));
    }
}
