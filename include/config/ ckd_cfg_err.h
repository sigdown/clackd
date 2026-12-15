#ifndef CKD_CFG_ERR
#define CKD_CFG_ERR

enum CKD_CFG_ERR {
    CKD_CFG_ENONE = 0,
    CKD_CFG_EPARSE,
    CKD_CFG_EJUNKLINE,
    CKD_CFG_EINVKEY,
    CKD_CFG_EINVAL
};

const char *ckd_cfg_strerror(int errnum);

#endif