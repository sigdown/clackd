libevdev_dep = dependency('libevdev', required: true)

config = static_library(
    'clackd_config',
    files(
        'ckd_config.c',
        'ckd_config_err.c'
    ),
    include_directories: [inc_common, inc_config],
    dependencies: [common_dep, libevdev_dep]
)

config_dep = declare_dependency(
    link_with: config,
    include_directories: [inc_common, inc_config]
)