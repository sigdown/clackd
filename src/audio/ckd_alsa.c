#define _POSIX_C_SOURCE 200809L

#include <alsa/asoundlib.h>

#include "ckd_err.h"

enum ckd_res ckd_alsa_init(void)
{
    printf("ALSA lib version %d\n", SND_LIB_VERSION);

    printf("\nPCM stream types types:\n");

    for (size_t i = 0; i < SND_PCM_STREAM_LAST; ++i) {
        printf("%s\n", snd_pcm_stream_name((snd_pcm_stream_t)i));
    }

    printf("\nPCM access types:\n");

    for (size_t i = 0; i < SND_PCM_ACCESS_LAST; ++i) {
        printf("%s\n", snd_pcm_access_name((snd_pcm_access_t)i));
    }
    
    return CKD_OK;
}
