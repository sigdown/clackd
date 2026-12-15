#include " ckd_config_err.h"

const char *ckd_config_strerror(int errnum)
{
    switch(errnum) {
        case CKD_CONFIG_EPARSE:
            return "Failed to parse config";
        case CKD_CONFIG_EJUNKLINE:
            return "Syntax error: junk line";
        case CKD_CONFIG_EINVKEY:
            return "Syntax error: invalid key";
        case CKD_CONFIG_EINVAL:
            return "Syntax error: invalid value";
        default:
            return "Unknown config error";
    }
}