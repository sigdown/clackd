#ifndef CKD_AUDIO_H
#define CKD_AUDIO_H

#include "ckd_err.h"

/*
 * Backend structure predefinition.
 */

struct ckd_audio_backend;

/* Type definitions for backend functions */

typedef enum ckd_res ckd_audio_play_fn(const struct ckd_audio_backend *backend,
                                       struct ckd_err_stack *stack);

typedef void ckd_audio_close_fn(struct ckd_audio_backend *backend);

/*
 * Vtable for audio operations itself.
 */

struct ckd_audio_ops {
    ckd_audio_play_fn *play;
    ckd_audio_close_fn *close;
};

/* Audio backend structure. */

struct ckd_audio_backend {
    struct ckd_audio_ops ops;
    void *audio_ctx;
};

#endif
