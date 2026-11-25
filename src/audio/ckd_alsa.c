#include <alsa/asoundlib.h>

#include "ckd_alsa.h"
#include "ckd_err.h"

enum ckd_res ckd_alsa_init(struct ckd_err_stack *es)
{
    int rc;

    rc = snd_pcm_open(&pcm, "default", SND_PCM_STREAM_PLAYBACK, 0);

    if (rc < 0) {
        return CKD_ERR;
    }

    rc = snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE,
                            SND_PCM_ACCESS_MMAP_INTERLEAVED, 1, SAMPLE_RATE, 1,
                            5000);

    if (rc < 0) {
        snd_pcm_close(pcm);
        return CKD_ERR;
    }

    for (size_t i = 0; i < CLICK_FRAMES; ++i)
        click_buf[i] = i;

    return CKD_OK;
}

void ckd_alsa_click(void)
{
    if (pcm == NULL)
        return;

    snd_pcm_uframes_t offset = 0;

    while (offset < CLICK_FRAMES) {
        snd_pcm_sframes_t written =
            snd_pcm_writei(pcm, click_buf + offset, CLICK_FRAMES - offset);

        if (written < 0) {
            int err = snd_pcm_recover(pcm, written, 1);

            if (err < 0) {
                printf("Playback err!\n");
                return;
            }

            continue;
        }

        offset += written;
    }
}

void ckd_alsa_close(void)
{
    if (pcm != NULL) {
        snd_pcm_drain(pcm);
        snd_pcm_close(pcm);
        pcm = NULL;
    }
}


