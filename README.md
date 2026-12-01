# ChessStrategyReviewTool

A Qt Widgets desktop app for building and reviewing chess opening repertoires, with move statistics from the Lichess opening explorer.

## Building

Requires CMake 3.21+, a C++20 compiler and Qt 6 (Core, Gui, Widgets, Network, Svg, Test). [chess-library](https://github.com/Disservin/chess-library) is downloaded at configure time.

The Lichess explorer needs an API token: copy `.env.default` to `.env` and fill it in.
