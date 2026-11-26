alsa_dep = dependency('alsa', required: true)

audio = static_library(
    'clackd_audio',
    files(
        'ckd_alsa.c',
    ),
    include_directories: [inc_common, inc_audio],
    dependencies: [
        common_dep,
        alsa_dep
    ]
)

audio_dep = declare_dependency(
    link_with: audio,
    include_directories: [inc_common, inc_audio]
)