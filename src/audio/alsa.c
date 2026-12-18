#include <alsa/asoundlib.h>
#include <stdlib.h>

#include "alsa.h"
#include "audio.h"
#include "ctx.h"
#include "log.h"

int alsa_init(struct ctx *ctx)
{
    struct alsa_cfg alsa_cfg = {.rate = 44100,
                                .channels = 1,
                                .latency = 30000,
                                .name = "default",
                                .access = SND_PCM_ACCESS_RW_INTERLEAVED,
                                .stream = SND_PCM_STREAM_PLAYBACK,
                                .format = SND_PCM_FORMAT_S16_LE};

    struct alsa_ctx *alsa_ctx =
        (struct alsa_ctx *)calloc(1, sizeof(struct alsa_ctx));

    if (!alsa_ctx) {
        log_err(strerror(errno));
        return -1;
    }

    alsa_ctx->buf = (int16_t *)calloc(CLICK_FRAMES, sizeof(int16_t));

    if (!alsa_ctx->buf) {
        log_err(strerror(errno));
        return -1;
    }

    alsa_ctx->frames = CLICK_FRAMES;

    int rc;

    rc = snd_pcm_open(&alsa_ctx->pcm, alsa_cfg.name, alsa_cfg.stream, 0);

    if (rc < 0) {
        log_err(snd_strerror(rc));
        return -1;
    }

    rc = snd_pcm_set_params(alsa_ctx->pcm, alsa_cfg.format, alsa_cfg.access, 1,
                            alsa_cfg.rate, 1, alsa_cfg.latency);

    if (rc < 0) {
        log_err(snd_strerror(rc));
        snd_pcm_close(alsa_ctx->pcm);
        return -1;
    }

    struct audio_ops alsa_ops = {.play = alsa_play, .close = alsa_deinit};

    struct audio_backend backend = {.ops = alsa_ops, .audio_ctx = alsa_ctx};

    ctx->backend = backend;

    for (size_t i = 0; i < CLICK_FRAMES; ++i)
        alsa_ctx->buf[i] = i;

    return 0;
}

int alsa_play(const struct audio_backend *backend)
{
    struct alsa_ctx *alsa_ctx = (struct alsa_ctx *)backend->audio_ctx;

    snd_pcm_sframes_t written;
    snd_pcm_uframes_t offset = 0;

    while (offset < alsa_ctx->frames) {
        written =
            snd_pcm_writei(alsa_ctx->pcm, alsa_ctx->buf + offset,
                           (snd_pcm_uframes_t)(alsa_ctx->frames - offset));

        if (written < 0) {
            int err = snd_pcm_recover(alsa_ctx->pcm, written, 1);

            if (err < 0) {
                log_err(snd_strerror(err));
                return -1;
            }
            continue;
        }
        offset += written;
    }

    return 0;
}

void alsa_deinit(struct audio_backend *backend)
{
    struct alsa_ctx *alsa_ctx = (struct alsa_ctx *)backend->audio_ctx;

    if (alsa_ctx->pcm != NULL) {
        snd_pcm_drain(alsa_ctx->pcm);
        snd_pcm_close(alsa_ctx->pcm);
        alsa_ctx->pcm = NULL;
    }

    free(alsa_ctx->buf);
    free(alsa_ctx);
}
