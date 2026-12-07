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

inc_common = include_directories('include/common')
inc_audio = include_directories('include/audio')
inc_config = include_directories('include/config')

subdir('src/common')
subdir('src/audio')
subdir('src/config')
subdir('src/daemon')