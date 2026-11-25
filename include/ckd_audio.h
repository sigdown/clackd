#ifndef CKD_AUDIO_H
#define CKD_AUDIO_H

#include "ckd_err.h"

/*
 * potentially very unsafe but i don't give a fuck
 */

struct ckd_audio_backend {
    enum ckd_res (*init)(const void *cfg, struct ckd_err_stack *es);
};

#endif