# for i in `ls *.c`; do echo "  '${i}',"; done
xenity_sources = [
  'about.c',
  'calendar.c',
  'color.c',
  'entry.c',
  'fileselection.c',
  'forms.c',
  'main.c',
  'msg.c',
  'notification.c',
  'option.c',
  'password.c',
  'progress.c',
  'scale.c',
  'text.c',
  'tree.c',
  'util.c'
]

xenity_deps = [
  gtk_dep,
  libnotify,
  webkitgtk,
  x11
]

xenity_c_args = [
  '-DG_LOG_DOMAIN="Xenity"'
]

xenity = executable(
  meson.project_name(),
  xenity_sources,
  include_directories: xenity_root_dir,
  dependencies: xenity_deps,
  c_args: xenity_c_args,
  install: true
)

if perl.found()
  configure_file(
    input: 'gdialog.in',
    output: 'gdialog',
    configuration: xenity_conf,
    install_dir: xenity_bindir,
    install: true
  )
endif

install_data('xenity.ui')
