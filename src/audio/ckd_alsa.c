#include <alsa/asoundlib.h>
#include <stdlib.h>

#include "ckd_alsa.h"
#include "ckd_err.h"

enum ckd_res ckd_alsa_init(struct ckd_alsa_cfg *cfg,
                           struct ckd_alsa_ctx *ctx,
                           struct ckd_err_stack *es)
{
    int16_t *tmp = (int16_t *)malloc(CLICK_FRAMES * sizeof(int16_t));

    // it's stub now but...

    ctx->buf = tmp;
    ctx->frames = CLICK_FRAMES;

    int rc;

    rc = snd_pcm_open(&ctx->pcm, cfg->name, cfg->stream, 0);

    if (rc < 0) {
        return CKD_ERR;
    }

    rc = snd_pcm_set_params(ctx->pcm, cfg->format, cfg->access, 1, cfg->rate, 1,
                            cfg->latency);

    if (rc < 0) {
        snd_pcm_close(ctx->pcm);
        return CKD_ERR;
    }

    for (size_t i = 0; i < CLICK_FRAMES; ++i)
        ctx->buf[i] = i;

    return CKD_OK;
}

enum ckd_res ckd_alsa_click(void *ctx, struct ckd_err_stack *es)
{
    struct ckd_alsa_ctx *alsa_ctx = (struct ckd_alsa_ctx *)ctx;
    if (alsa_ctx->pcm == NULL) {
        ckd_err_push(es, CKD_ERR_INFO(CKD_ERR_DOM_POSIX, errno));
        return CKD_ERR;
    }

    snd_pcm_sframes_t written;
    snd_pcm_uframes_t offset = 0;

    while (offset < alsa_ctx->frames) {
        written =
            snd_pcm_writei(alsa_ctx->pcm, alsa_ctx->buf + offset,
                           (snd_pcm_uframes_t)(alsa_ctx->frames - offset));

        if (written < 0) {
            int err = snd_pcm_recover(alsa_ctx->pcm, written, 1);

            if (err < 0) {
                printf("Playback err! %s\n", snd_strerror(err));
                return CKD_ERR;
            }
            continue;
        }
        offset += written;
    }
}

void ckd_alsa_close(struct ckd_alsa_ctx *ctx)
{
    if (ctx->pcm != NULL) {
        snd_pcm_drain(ctx->pcm);
        snd_pcm_close(ctx->pcm);
        ctx->pcm = NULL;
    }

    free(ctx->buf);
    ctx->buf = NULL;
    ctx->frames = 0;
}
