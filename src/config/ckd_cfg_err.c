#include " ckd_cfg_err.h"

const char *ckd_cfg_strerror(int errnum)
{
    switch(errnum) {
        case CKD_CFG_EPARSE:
            return "Failed to parse config";
        case CKD_CFG_EJUNKLINE:
            return "Syntax error: junk line";
        case CKD_CFG_EINVKEY:
            return "Syntax error: invalid key";
        case CKD_CFG_EINVAL:
            return "Syntax error: invalid value";
        default:
            return "Unknown config error";
    }
}