# Resident Evil Village Enhanced — 0.1.0 First Light

**Gughech Industries | Experimental first visual test**

This is the first ReShade-side test package for Resident Evil Village. It deliberately keeps the initial scope small and reversible: subtle bloom, optional chromatic aberration, vignette, and optional restrained colour tuning.

## What is included

- `Shaders/Gughech_Village.fx` — One self-contained ReShade effect with in-game sliders.
- `Docs/TEST_PLAN.md` — first-run checklist and feedback notes.

## What is not included yet

- No DLSS/VillageDLSS binaries. Install VillageDLSS separately from its official release and follow its own instructions.
- No VMB or motion-vector bridge. VillageDLSS's internal velocity processing is not automatically exposed to arbitrary ReShade shaders.
- No depth-of-field or depth-based defocus yet; depth access and depth-buffer selection need to be validated in the actual game.
- No game executable patching, memory modification, or replacement of game assets.

## Requirements

- Resident Evil Village (DX12)
- ReShade 6.x with the standard ReShade shader runtime
- VillageDLSS 2.1.0 / bundled REFramework may be installed separately; this shader does not depend on it directly.

## Install

1. Back up your current ReShade preset and configuration.
2. Copy `Shaders/Gughech_Village.fx` into the ReShade `Shaders` directory used by Resident Evil Village.
3. Open ReShade in-game and make sure that directory is listed under **Settings → Effect Search Paths**.
4. Reload the effects, then enable `Gughech_Village_FirstLight`.
5. Keep **Enable Colour Tuning** and **Enable Chromatic Aberration** off for the first baseline. Bloom and vignette are enabled at restrained defaults.
6. Adjust one control at a time and compare against the effect disabled.

## Recommended first test

- Start at native output resolution with DLAA in VillageDLSS.
- In VillageDLSS, use its Advanced option to disable the game's own sharpening. Also keep the game's Sharpness setting at zero if the option remains exposed by the game.
- Leave extra RCAS sharpening disabled.
- Initially test only bloom and vignette. Then test CA and colour tuning separately.
- Check bright lamps, candles, fog, dark interiors, the village outdoors, menus, HUD, and cutscenes.

## Important compatibility note

VillageDLSS 2.x performs its own DirectX 12 interception and documents coexistence with ReShade. This effect is a conventional post-process shader; it does not access VillageDLSS's private depth or velocity resources. Do not install the old VillageDLSS 1.x ReShade add-on alongside the 2.x plugin.

## Known limitations of 0.1.0

- The bloom is a lightweight five-tap highlight gather, not a multi-resolution bloom pyramid. It is intended for initial compatibility and tuning, not final image quality.
- The effect samples the ReShade back buffer. It does not selectively exclude HUD elements; keep CA and bloom restrained if UI halos or colour fringing appear.
- The effect's pass order relative to other add-ons and HDR pipelines must be checked in-game.
- This package has not been compiled or runtime-tested against the user's exact ReShade/game installation yet. Treat it as an experimental first test, not a verified stable release.

## Feedback to capture

1. ReShade log if the effect fails to compile or load.
2. Screenshot with the effect off, then on, from the same camera position.
3. Whether the HUD, inventory, map and subtitles show halos/fringing.
4. Whether bloom lifts fog or dark interiors too much.
5. GPU frame-time difference, if measurable.

## Version history

### 0.1.0 — First Light

- Initial ReShade effect and user-facing controls.
- Conservative bloom and vignette defaults.
- CA and colour tuning opt-in.
- No unverified depth or motion-vector integration.
