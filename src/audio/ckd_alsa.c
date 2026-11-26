#include <alsa/asoundlib.h>

#include "ckd_alsa.h"
#include "ckd_err.h"

enum ckd_res ckd_alsa_init(struct ckd_alsa_cfg *cfg,
                           struct ckd_alsa_ctx *ctx,
                           struct ckd_err_stack *es)
{
    int rc;

    rc = snd_pcm_open(&ctx->pcm, cfg->name, SND_PCM_STREAM_PLAYBACK, 0);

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

enum ckd_res ckd_alsa_click(struct ckd_alsa_ctx *ctx, struct ckd_err_stack *es)
{
    if (ctx->pcm == NULL)
        return CKD_ERR;

    snd_pcm_uframes_t offset = 0;

    while (offset < CLICK_FRAMES) {
        snd_pcm_sframes_t written =
            snd_pcm_writei(ctx->pcm, ctx->buf + offset, ctx->frames - offset);

        if (written < 0) {
            int err = snd_pcm_recover(ctx->pcm, written, 1);

            if (err < 0) {
                printf("Playback err!\n");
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
}
