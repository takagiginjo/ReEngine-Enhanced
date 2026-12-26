# First Light — Test Plan

## Before enabling the effect

- Confirm the game launches normally with the selected VillageDLSS version.
- Confirm DLAA works at native output resolution.
- Disable VillageDLSS extra RCAS sharpening.
- Use VillageDLSS Advanced → disable the game's sharpening (verify the exact label in the installed build).
- Keep a copy of the original ReShade preset and log.

## Pass A — baseline

Enable only `Gughech_Village_FirstLight` with its default settings. Compare it on/off in the same location.

## Pass B — bloom

- Test candle flames, lamps, windows and other bright highlights.
- Raise Bloom Threshold before raising Bloom Strength.
- Watch for fog washout, clipped highlights and halos around HUD text.

## Pass C — vignette

- Check whether the corners darken naturally without crushing detail.
- Adjust Radius before Strength; keep it subtle.

## Pass D — chromatic aberration

- Enable only after the baseline looks correct.
- Start at the minimum useful CA Amount.
- Check white UI text, inventory edges and subtitles for colour separation.

## Pass E — colour tuning

- Optional and disabled by default.
- Test contrast and saturation independently; do not compensate for a poor baseline with aggressive values.

## Capture

Provide matching screenshots with the effect off/on, plus the ReShade log if there are compile or runtime problems. Note the game resolution, DLAA/DLSS mode, HDR state, and whether the issue appears in gameplay, menus, or cutscenes.
