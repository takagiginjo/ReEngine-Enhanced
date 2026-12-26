# Resident Evil Village Enhanced — Native Add-on 0.1.0

**Gughech Industries | Diagnostics only | DX12 | ReShade 6.8 API**

## Purpose
This first native milestone is deliberately read-only. It records D3D12 device initialization; large 2D texture creation, dimensions, formats, sample counts and usage; resource-view creation; pixel/compute shader hashes; render-target/depth bindings; and per-frame draw/dispatch counts.

The log is written beside re8.exe as Gughech-Village-Diagnostics.log.

## Safety boundary
0.1.0 does not modify render targets or depth buffers, issue GPU copies/barriers/dispatches/draws, replace or skip game pipelines, inject post-processing, select a pre-HUD pass, or read/alter game memory. It observes ReShade API events only. It is not a graphics enhancement and cannot guarantee zero performance overhead.

## Build
Windows 10/11, Visual Studio 2022 C++ x64 tools, CMake 3.20+, and ReShade v6.8.0 headers. GitHub Actions builds the .addon64 on Windows.

## Diagnostic install
1. Close the game.
2. Confirm ReShade is installed for re8.exe using DirectX 12 with full add-on support.
3. Copy only Gughech-Village-Diagnostics.addon64 into ReShade's add-ons directory (normally reshade-addons).
4. Launch and load a 3D scene. Visit a few areas and open/close the inventory once.
5. Exit normally, then send Gughech-Village-Diagnostics.log for analysis.

Do not install the earlier Gughech_Village.fx First Light shader for this native-addon branch. That older shader is a back-buffer post-process and cannot keep the HUD untouched.

## Compatibility and next steps
VillageDLSS is not required. It can be installed separately, but the first capture should ideally match the intended final settings.

A resource format alone does not identify motion vectors or depth encoding. Those require correlation with pass ordering, shader inputs/outputs and temporal behaviour.

- 0.2: correlate pass ordering and identify scene colour before HUD composition.
- 0.3: validate a no-op pre-HUD insertion point.
- 0.4: first scene-only effect after proving target lifetime, format and ordering.
- Later: depth-aware defocus and VMB only after motion/depth semantics are verified.
