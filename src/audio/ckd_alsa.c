#include <alsa/asoundlib.h>
#include <stdlib.h>

#include "ckd_alsa.h"
#include "ckd_audio.h"
#include "ckd_ctx.h"
#include "ckd_err.h"

enum ckd_res ckd_alsa_init(struct ckd_ctx *ctx)
{
    struct ckd_alsa_cfg alsa_cfg = {.rate = 44100,
                                    .channels = 1,
                                    .latency = 30000,
                                    .name = "default",
                                    .access = SND_PCM_ACCESS_RW_INTERLEAVED,
                                    .stream = SND_PCM_STREAM_PLAYBACK,
                                    .format = SND_PCM_FORMAT_S16_LE};

    struct ckd_alsa_ctx *alsa_ctx =
        (struct ckd_alsa_ctx *)calloc(1, sizeof(struct ckd_alsa_ctx));

    if (!alsa_ctx) {
        ckd_err_stack_push(&ctx->stack,
                           CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    alsa_ctx->buf = (int16_t *)calloc(CLICK_FRAMES, sizeof(int16_t)); // head buffer of

    if (!alsa_ctx->buf) {
        ckd_err_stack_push(&ctx->stack,
                           CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    alsa_ctx->frames = CLICK_FRAMES;

    int rc;

    rc = snd_pcm_open(&alsa_ctx->pcm, alsa_cfg.name, alsa_cfg.stream, 0);

    if (rc < 0) {
        ckd_err_stack_push(&ctx->stack, CKD_ERR_SET(rc, snd_strerror));
        return CKD_ERR;
    }

    rc = snd_pcm_set_params(alsa_ctx->pcm, alsa_cfg.format, alsa_cfg.access, 1,
                            alsa_cfg.rate, 1, alsa_cfg.latency);

    if (rc < 0) {
        ckd_err_stack_push(&ctx->stack, CKD_ERR_SET(rc, snd_strerror));
        snd_pcm_close(alsa_ctx->pcm);
        return CKD_ERR;
    }

    struct ckd_audio_ops alsa_ops = {.play = ckd_alsa_play,
                                     .close = ckd_alsa_close};

    struct ckd_audio_backend backend = {.ops = alsa_ops, .audio_ctx = alsa_ctx};

    ctx->backend = backend;

    for (size_t i = 0; i < CLICK_FRAMES; ++i)
        alsa_ctx->buf[i] = i;

    return CKD_OK;
}

enum ckd_res ckd_alsa_play(const struct ckd_audio_backend *backend,
                           struct ckd_err_stack *stack)
{
    struct ckd_alsa_ctx *alsa_ctx = (struct ckd_alsa_ctx *)backend->audio_ctx;

    snd_pcm_sframes_t written;
    snd_pcm_uframes_t offset = 0;

    while (offset < alsa_ctx->frames) {
        written =
            snd_pcm_writei(alsa_ctx->pcm, alsa_ctx->buf + offset,
                           (snd_pcm_uframes_t)(alsa_ctx->frames - offset));

        if (written < 0) {
            int err = snd_pcm_recover(alsa_ctx->pcm, written, 1);

            if (err < 0) {
                ckd_err_stack_push(stack, CKD_ERR_SET(err, snd_strerror));
                return CKD_ERR;
            }
            continue;
        }
        offset += written;
    }

    return CKD_OK;
}

void ckd_alsa_close(struct ckd_audio_backend *backend)
{
    struct ckd_alsa_ctx *alsa_ctx = (struct ckd_alsa_ctx *)backend->audio_ctx;

    if (alsa_ctx->pcm != NULL) {
        snd_pcm_drain(alsa_ctx->pcm);
        snd_pcm_close(alsa_ctx->pcm);
        alsa_ctx->pcm = NULL;
    }

    free(alsa_ctx->buf);
    free(alsa_ctx);
    
    alsa_ctx->buf = NULL;
    alsa_ctx->frames = 0;
    alsa_ctx = NULL;
}
