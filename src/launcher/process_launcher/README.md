# Process Launcher

This variant keeps every game in its own executable.

Expected binaries:

- `snake_cli.exe`
- `tetris_cli.exe`
- `snake_desktop.exe`
- `tetris_desktop.exe`

The launcher only selects and starts the requested process. The frontend still
does not know backend internals, because every launched executable uses the
common API inside its own process.

Suggested configure command:

```bat
cmake -S src/launcher/process_launcher -B build_process_launcher ^
  -DCMAKE_PREFIX_PATH=C:/Qt/6.10.1/msvc2022_64
```
