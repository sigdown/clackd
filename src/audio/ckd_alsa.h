#ifndef CKD_ALSA_H
#define CKD_ALSA_H

#include <alsa/asoundlib.h>

struct ckd_alsa_config {
    int rc;
    snd_pcm_t *handle;
};

#endif