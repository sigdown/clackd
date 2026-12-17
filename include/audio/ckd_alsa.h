#ifndef CKD_ALSA_H
#define CKD_ALSA_H

#include <stdint.h>
#include <alsa/asoundlib.h>

#include "ckd_err.h"

#define SAMPLE_RATE 44100
#define CLICK_DURATION_MS 100
#define CLICK_FRAMES (SAMPLE_RATE * CLICK_DURATION_MS / 1000)

struct ckd_ctx;

struct ckd_audio_backend;

/*
 * ALSA config structure itself.
 */

struct ckd_alsa_cfg {
    unsigned int rate;
    unsigned int channels;
    unsigned int latency;
    const char *name;

    enum _snd_pcm_access access;
    enum _snd_pcm_stream stream;
    enum _snd_pcm_format format;
};

/*
 * ALSA context structure. Contains runtime data. Should be deallocated with the ckd_alsa_close() function.
 */

struct ckd_alsa_ctx {
    snd_pcm_t *pcm;
    int16_t *buf;
    unsigned int frames;
};

/*
 * ALSA backend initialization function.
 * 
 * Allocates memory with calloc() for ALSA context. Free it with ckd_alsa_close().
 * 
 * Returns CKD_OK on success and CKD_ERR on error. Writes details into the error stack.
 */

enum ckd_res ckd_alsa_init(struct ckd_ctx *ctx);

/*
 * ALSA play function.
 * 
 * Uses PCM buffer from ALSA audio context to play loaded audio sample.
 * 
 * Returns CKD_OK on success and CKD_ERR on error. Writes details into the error stack.
 */

enum ckd_res ckd_alsa_play(const struct ckd_audio_backend *backend,
                           struct ckd_err_stack *stack);

/*
 * ALSA close function.
 * 
 * Deallocates resources and closes ALSA PCM device.
 * 
 * Do not returns anything.
 */

void ckd_alsa_close(struct ckd_audio_backend *backend);

#endif
