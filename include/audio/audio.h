#ifndef AUDIO_H
#define AUDIO_H

#include "err.h"

/*
 * Backend structure predefinition.
 */

struct audio_backend;

/* Type definitions for backend functions */

int audio_play_fn(const struct audio_backend *backend);

typedef void audio_close_fn(struct audio_backend *backend);

/*
 * Vtable for audio operations itself.
 */

struct audio_ops {
    audio_close_fn *play;
    audio_close_fn *close;
};

/* Audio backend structure. */

struct audio_backend {
    struct audio_ops ops;
    void *audio_ctx;
};

#endif
