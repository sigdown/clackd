#ifndef CKD_AUDIO_H
#define CKD_AUDIO_H

#include "ckd_err.h"

struct ckd_audio_config;

struct ckd_audio_backend {
    enum ckd_res (*init)(struct ckd_audio_config ac);
};

enum ckd_res ckd_alsa_init(void);

#endif