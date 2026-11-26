#ifndef CKD_AUDIO_H
#define CKD_AUDIO_H

#include "ckd_err.h"

// it's just stub now

struct ckd_audio_config {
    unsigned int bitrate;
    unsigned int channels;
};

struct ckd_audio_interface {
    enum ckd_res (*init)(void *ctx, struct ckd_err_stack *es);
    enum ckd_res (*write)(void *ctx, struct ckd_err_stack *es);
    enum ckd_res (*close)(void *ctx, struct ckd_err_stack *es);
};

struct ckd_audio {
    const struct ckd_audio_interface *ai;
    void *ctx;
};

enum ckd_res ckd_audio_init(struct ckd_audio *a, struct ckd_err_stack *es);

enum ckd_res ckd_audio_write(struct ckd_audio *a,
                             struct ckd_err_stack *es,
                             const void *buf,
                             size_t frames);

enum ckd_res ckd_audio_close(struct ckd_audio *a, struct ckd_err_stack *es);

#endif
