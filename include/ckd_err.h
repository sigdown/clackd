#include <stdbool.h>
#include <stddef.h>

#define CKD_ERR_STACK_CAP 16

#define CKD_ERR_INFO(dom, errnum) \
        ((struct dkp_err_info) { \
            .dom = (dom), \
            .errnum = (errnum), \
            .file = __FILE__, \
            .func = __func__, \
            .line = __LINE__ \
        })

enum ckd_res {
    CKD_OK = 0,
    CKD_ERR = -1,
    CKD_AGAIN = 1,
};

enum ckd_err_dom {
    CKD_ERR_DOM_NONE = 0,
    CKD_ERR_DOM_POSIX = -1,
    CKD_ERR_DOM_EVENT = -2,
};

enum ckd_err_event;

struct ckd_err_info {
    enum ckd_err_dom dom;
    int errnum;
    const char *file;
    const char *func;
    int line;
};

struct ckd_err_stack {
    struct ckd_err_info items[CKD_ERR_STACK_CAP];
    size_t len;
    bool truncated;
};

void ckd_err_stack_init(struct ckd_err_stack *st);

void ckd_err_push(struct ckd_err_stack *st, struct ckd_err_info info);

const char *ckd_strdom(enum ckd_err_dom dom, int errnum);

void ckd_backtrace(struct ckd_err_stack *st);
