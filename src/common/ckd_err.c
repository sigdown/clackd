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
	case CKD_ERR_DOM_COMMON:
	    
	default:
		return "DKP unknown error";
	}
}

void ckd_backtrace(struct ckd_err_stack *es)
{
    for (size_t i = 0; i < es->len; ++i) {
        struct ckd_err_info cur = es->items[i];
        printf("at %s:%d; func: %s, domain: %d, errnum: %d; msg: %s\n", 
            cur.file, cur.line, cur.func, cur.dom, cur.errnum, ckd_strdom(cur.dom, cur.errnum));
    }
}