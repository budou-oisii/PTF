# Platformer Timer Format

Geometry Dash 2.2091 / Geode 6.0.0 (Windows)

## Display format

The **Decimal Places** setting in the Geode mod settings selects the number of fractional digits:

- `2` (default): `12.34`, `2:30.34`, `1:06:40.34`
- `3`: `12.345`, `2:30.345`, `1:06:40.345`

Seconds-only Counter Labels keep their seconds-only setting, but use `M:SS` / `H:MM:SS` once the value reaches one minute.

## What is formatted

- The visible Platformer HUD timer, using the game's millisecond timer when 3 digits are selected.
- Timer Counter Labels, after the original `GJBaseGameLayer::update` has refreshed their displayed text.
- The special Platformer time Counter Label group (`-1`).

## Build

Open a terminal in this folder with the Geode SDK installed and `GEODE_SDK` set to the SDK directory, then run:

```sh
cmake -B build -G Ninja
cmake --build build
```

The project targets Windows Geometry Dash 2.2091 and Geode 6.0.0.
