#ifndef CKD_ALSA_H
#define CKD_ALSA_H

#include <alsa/asoundlib.h>
#include <stdint.h>

#include "ckd_err.h"

#define SAMPLE_RATE 44100
#define CLICK_DURATION_MS 50
#define CLICK_FRAMES (SAMPLE_RATE * CLICK_DURATION_MS / 1000)

struct ckd_alsa_cfg {
    unsigned int rate;
    unsigned int channels;
    unsigned int latency;
    const char *name;

    enum _snd_pcm_access access;
    enum _snd_pcm_stream stream;
    enum _snd_pcm_format format;
};

struct ckd_alsa_ctx {
    snd_pcm_t *pcm;
    int16_t *buf;
    unsigned int frames;
};

enum ckd_res ckd_alsa_init(struct ckd_alsa_cfg *cfg,
                           struct ckd_alsa_ctx *ctx,
                           struct ckd_err_stack *es);

enum ckd_res ckd_alsa_click(void *ctx, struct ckd_err_stack *es);

void ckd_alsa_close(struct ckd_alsa_ctx *ctx);

#endif
