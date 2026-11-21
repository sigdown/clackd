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

pipewire_dep = dependency('libpipewire-0.3', required: true)

inc = include_directories('include')

common = static_library(
    'clackd_common',
    'src/common/ckd_dev.c',
    'src/common/ckd_err.c',
    'src/common/ckd_event.c',
    'src/common/ckd_log.c',
    include_directories: inc,
    dependencies: pipewire_dep
)

daemon = executable(
    'clackd',
    'src/daemon/clackd.c',
    include_directories: inc,
    link_with: common,
)