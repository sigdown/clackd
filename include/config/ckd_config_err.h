#ifndef CKD_CONFIG_ERR
#define CKD_CONFIG_ERR

enum ckd_config_err {
    CKD_CONFIG_ENONE = 0,
    CKD_CONFIG_EPARSE,
    CKD_CONFIG_EJUNKLINE,
    CKD_CONFIG_EINVKEY,
    CKD_CONFIG_EINVAL
};

const char *ckd_config_strerror(int errnum);

#endif