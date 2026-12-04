#include <string.h>
#include <sys/poll.h>
#include <linux/input.h>

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>
#include <stdio.h>

#include "ckd_fd_pool.h"
#include "ckd_ctx.h"
#include "ckd_err.h"

enum ckd_res ckd_fd_pool_init(struct ckd_ctx *ctx, const size_t cap)
{
    struct ckd_fd_entry *tmp_entry = malloc(sizeof(struct ckd_fd_entry) * cap);

    if (!tmp_entry) {
        ckd_err_stack_push(&ctx->stack,
                           CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    struct pollfd *tmp_pfd = malloc(sizeof(struct pollfd) * cap);

    if (!tmp_pfd) {
        ckd_err_stack_push(&ctx->stack,
                           CKD_ERR_SET(errno, ckd_std_strerror_wrap));
        return CKD_ERR;
    }

    ctx->pool = (struct ckd_fd_pool){
        .entries = tmp_entry, .fds = tmp_pfd, .cap = cap, .len = 0};

    return CKD_OK;
}

enum ckd_res ckd_fd_pool_add(struct ckd_ctx *ctx,
                             struct ckd_fd_entry entry,
                             struct pollfd pollfd)
{
    struct ckd_fd_pool *pool = &ctx->pool;

    if (pool->len == pool->cap) {
        size_t new_cap = pool->cap * 2;

        struct ckd_fd_entry *tmp_entry =
            realloc(pool->entries, sizeof(struct ckd_fd_entry) * new_cap);

        if (!tmp_entry) {
            ckd_err_stack_push(&ctx->stack,
                               CKD_ERR_SET(errno, ckd_std_strerror_wrap));
            return CKD_ERR;
        }

        pool->entries = tmp_entry;

        struct pollfd *tmp_pfd =
            realloc(pool->fds, sizeof(struct pollfd) * new_cap);

        if (!tmp_pfd) {
            ckd_err_stack_push(&ctx->stack,
                               CKD_ERR_SET(errno, ckd_std_strerror_wrap));
            return CKD_ERR;
        }

        pool->fds = tmp_pfd;
        pool->cap = new_cap;
    }

    pool->entries[pool->len] = entry;
    pool->fds[pool->len] = pollfd;
    pool->len += 1;

    return CKD_OK;
}

enum ckd_res ckd_fd_pool_poll(struct ckd_ctx *ctx)
{
    struct ckd_fd_pool *pool = &ctx->pool;

    int ret;

    ret = poll(pool->fds, pool->len, -1);

    if (ret < 0) {
        if (errno != EINTR) {
            ckd_err_stack_push(&ctx->stack,
                               CKD_ERR_SET(errno, ckd_std_strerror_wrap));
            return CKD_ERR;
        }
    }

    for (size_t i = 0; i < pool->len; ++i) {
        if (pool->fds[i].revents & POLLIN) {
            pool->entries[i].handle(&pool->fds[i], &ctx->backend, &ctx->stack);
        }
    }
    return CKD_OK;
}

void ckd_fd_pool_free(struct ckd_ctx *ctx)
{
    struct ckd_fd_pool *pool = &ctx->pool;

    for (size_t i = 0; i < pool->len; ++i) {
        struct pollfd *cur_pfd = &pool->fds[i];
        close(cur_pfd->fd);
    }

    free(pool->entries);
    free(pool->fds);

    *pool =
        (struct ckd_fd_pool){.entries = NULL, .fds = NULL, .cap = 0, .len = 0};
}
