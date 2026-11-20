#include <stdio.h>
#include <string.h>

#include "ckd_err.h"

void ckd_err_stack_init(struct ckd_err_stack *st)
{
    st->len = 0;
    st->truncated = false;
}

void ckd_err_push(struct ckd_err_stack *st, struct ckd_err_info info)
{
    if (!st)
        return;

    if (st->len + 1 > CKD_ERR_STACK_CAP) {
        st->truncated = true;
        return;
    }

    st->items[st->len] = info;
    st->len++;
}

const char *ckd_strdom(enum ckd_err_dom dom, int errnum)
{
	switch (dom) {
	case CKD_ERR_DOM_POSIX:
		return strerror(errnum);
	default:
		return "DKP unknown error";
	}
}

void ckd_backtrace(struct ckd_err_stack *st)
{
    for (size_t i = 0; i < CKD_ERR_STACK_CAP; ++i) {
        struct ckd_err_info cur = st->items[i];
        printf("at %s:%d; func: %s, domain: %d, errnum: %d; msg: %s\n", 
            cur.file, cur.line, cur.func, cur.dom, cur.errnum, ckd_strdom(cur.dom, cur.errnum));
    }
}