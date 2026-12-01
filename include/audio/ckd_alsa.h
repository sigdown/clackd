#ifndef CKD_ALSA_H
#define CKD_ALSA_H

#include <stdint.h>
#include <alsa/asoundlib.h>

#include "ckd_err.h"
#include "ckd_ctx.h"
#include "ckd_audio.h"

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

enum ckd_res ckd_alsa_init(struct ckd_audio_backend *backend,
                           const struct ckd_alsa_cfg *alsa_cfg,
                           const struct ckd_audio_ops *ops,
                           struct ckd_err_stack *stack);

enum ckd_res ckd_alsa_play(const struct ckd_audio_backend *backend, struct ckd_err_stack *stack);

void ckd_alsa_close(struct ckd_audio_backend *backend);

#endif
