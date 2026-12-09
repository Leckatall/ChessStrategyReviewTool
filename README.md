# ChessStrategyReviewTool

A Qt Widgets desktop app for studying chess openings with move statistics from the Lichess opening explorer. The current app lets you play and undo moves and see statistics for the current position. Repertoire editing and storage are planned.

## Building

Requires CMake 3.21+, a C++23 compiler (the project builds with GCC 15) and Qt 6 (Core, Gui, Widgets, Network, Svg, Test). [chess-library](https://github.com/Disservin/chess-library) is downloaded at configure time.

Build configurations are [CMake presets](https://cmake.org/cmake/help/latest/manual/cmake-presets.7.html) (`debug` and `release`, using Ninja). Set the `QT_ROOT` environment variable to your Qt kit folder (e.g. `C:/Qt/6.12.0/mingw_64`), make sure your compiler and Ninja are on `PATH` (an IDE's toolchain counts), then:

```shell
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Put presets for your own machine in `CMakeUserPresets.json`, which is not committed.

The Lichess explorer needs an API token: copy `.env.default` to `.env` and fill it in.
