# Platformer Timer Format

Platformer Timer Format changes Geometry Dash's Platformer time display from a large number of seconds to a clock-style format.

## Display format

- Less than one minute: `12.34`
- One minute or more: `2:30.00`
- One hour or more: `1:06:40.00`

## Decimal Places setting

The **Decimal Places** option in the Geode mod settings controls the fractional precision:

- **2** — hundredths of a second, for example `2:30.34`
- **3** — milliseconds, for example `2:30.345`

The default is 2 digits. The setting is read during each Platformer update, so changing it takes effect without restarting the game.

The setting applies to the built-in Platformer timer and active Timer Counter Labels. Counter Labels configured to hide decimals keep that option while using the same minute/hour format.

## Compatibility

- Geometry Dash for Windows 2.2091
- Geode 6.0.0
