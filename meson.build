project(
    'clackd',
    'c',
    version: '0.1.0',
    default_options: [
        'c_std=c17',
        'warning_level=3',
        'werror=false',
        'buildtype=debug'
    ]
)

add_project_arguments('-D_POSIX_C_SOURCE=200809L', language: 'c')

inc = include_directories('include')

alsa_dep = dependency('alsa', required: true)

common = static_library(
    'clackd_common',
    'src/common/ckd_dev.c',
    'src/common/ckd_err.c',
    'src/common/ckd_event.c',
    'src/common/ckd_log.c',
    'src/common/ckd_print.c',
    'src/common/ckd_fd_pool.c',
    include_directories: inc,
)

audio = static_library(
    'clackd_audio',
    'src/audio/ckd_alsa.c',
    include_directories: inc,
    dependencies: alsa_dep
)

daemon = executable(
    'clackd',
    'src/daemon/clackd.c',
    include_directories: inc,
    link_with: [common, audio],
    dependencies: alsa_dep
)
