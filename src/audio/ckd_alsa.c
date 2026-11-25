#define _POSIX_C_SOURCE 200809L

#include <alsa/asoundlib.h>

#include "ckd_err.h"

enum ckd_res ckd_alsa_init(struct ckd_alsa_config *ac)
{
    ac->rc = snd_pcm_open(&ac->handle, "default", SND_PCM_STREAM_PLAYBACK, 0);

    if (ac->rc < 0) {
        ckd_err_push(es, struct ckd_err_info info)
    }
}
