common = static_library(
    'clackd_common',
    files(
        'ckd_dev.c',
        'ckd_err.c',
        'ckd_event.c',
        'ckd_log.c',
        'ckd_print.c',
        'ckd_fd_pool.c'
    ),
    include_directories: inc_common
)

common_dep = declare_dependency(
    link_with: common,
    include_directories: inc_common
)