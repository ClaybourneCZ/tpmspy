tpmspy_mod_interceptor_srcs = files(
    'lib.cpp',
)

tpmspy_mod_interceptor = shared_module(
    'interceptor',
    tpmspy_mod_interceptor_srcs,
    include_directories: incdir,
    install: true,
)

tpmspy_mods += [meson.current_build_dir()]
