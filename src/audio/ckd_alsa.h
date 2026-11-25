#ifndef CKD_ALSA_H
#define CKD_ALSA_H

#include <alsa/asoundlib.h>
#include <stdint.h>

#include "ckd_err.h"

#define SAMPLE_RATE 44100
#define CLICK_DURATION_MS 30
#define CLICK_FRAMES (SAMPLE_RATE * CLICK_DURATION_MS / 1000)
#define PI 3.14159

snd_pcm_t *pcm = NULL;
int16_t click_buf[CLICK_FRAMES];

struct ckd_alsa_config {
    int rc;
    int dir;
    unsigned int bitrate;
    enum _snd_pcm_access access;
    enum _snd_pcm_format format;
    snd_pcm_t *handle;
    snd_pcm_hw_params_t *params;
    snd_pcm_uframes_t frames;
};

enum ckd_res ckd_alsa_init(struct ckd_err_stack *es);

void ckd_alsa_click(void);

void ckd_alsa_close(void);

#endif
