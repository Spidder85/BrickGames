# Launcher Bonus Variants

This directory contains two isolated bonus implementations for game selection.

- `process_launcher/`
  Launches a dedicated executable for each game.
- `plugin_launcher/`
  Loads game backends dynamically from shared libraries with the common
  `userInput` / `updateCurrentState` API.

Both variants are intentionally separated from the current working project code
so they do not affect the existing build or runtime behavior.
