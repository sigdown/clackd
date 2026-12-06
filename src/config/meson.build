config = static_library(
    'clackd_config',
    files(
        'ckd_config.c'
    ),
    include_directories: [inc_common, inc_config]
)

config_dep = declare_dependency(
    include_directories: [inc_common, inc_config]
)