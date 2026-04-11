# Plugin Launcher

This variant demonstrates one generic client that loads one of several game
backends dynamically. Every backend exports the same API:

- `userInput`
- `updateCurrentState`

This keeps the frontend generic while allowing a runtime game selection menu.

Suggested configure command:

```bat
cmake -S src/launcher/plugin_launcher -B build_plugin_launcher ^
  -DCMAKE_PREFIX_PATH=C:/Qt/6.10.1/msvc2022_64
```
