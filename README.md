# RE Engine Enhanced

## Introduction

Experimental graphics modifications for supported RE Engine PC titles.

| Supported game | Graphics enhancements |
| --- | --- |
| [Devil May Cry 5](https://github.com/takagiginjo/ReEngine-Enhanced/tree/dmc5-enhanced) | DX12 native ReShade addon: pre-HUD experimental velocity blur, soft bloom, CA, exposure/contrast/saturation/temperature, vignette, and experimental raw-depth contact AO. Outdoor AO coverage is not confirmed. |
| [Resident Evil Village](https://github.com/takagiginjo/ReEngine-Enhanced/tree/resident-village-enhanced/first-light-0.1.0/ResidentEvilVillage-Enhanced) | Experimental standalone ReShade FX shader: adjustable highlight bloom, chromatic aberration, vignette, contrast and saturation. Depth effects and VMB are not included in the first test build. |

Features vary by branch and build; successful compilation does not imply in-game validation. Experimental effects may need adjustment or fallback to native rendering.

## How to install

1. Back up your existing mod files and configuration. Close the game.
2. Download the package for your exact game and branch from [Releases](../../releases) or a successful [Actions build](../../actions). Extract the archive; do not install probe/debug artifacts.
3. Install [ReShade 6.8 with full add-on support](https://github.com/crosire/reshade/releases/tag/v6.8.0), where the selected package requires it. Only use add-ons where permitted (offline/single-player recommended).
4. Follow the game's package instructions for the exact directory. Remove previous versions of the same addon; preserve any required companion folders and DLLs. Only install the game-specific binary.
5. Launch and open the ReShade overlay (Home by default). Verify that the mod's panel appears before enabling effects.

An RTX GPU and a compatible separately obtained NVIDIA runtime are required for DLSS/DLAA, where offered; they are not requirements for standalone effects unless the selected build specifically says so.

Use DX12 and a working ReShade full-addon installation for builds that require it. The Resident Evil Village First Light shader is a standard ReShade FX effect and does not require the full add-on build. Copy only the shader into the ReShade shader directory listed in that branch's README.

## Menus and sliders

Pre-HUD graphics: exposure, bloom, colors and vignette; motion controls: shutter, velocity scale/rejection; CA and contact AO as independent options. The captured shader/resource guards may skip effects when unrecognized. Start with neutral lens settings and the lower sample preset where offered.

## Acknowledgements

Based on our Watch Dogs: Legion native graphics experiments. Thanks to the REFramework, ReShade and related RE Engine modding community; individual builds may be ReShade add-ons or standard ReShade FX shaders, not necessarily REFramework plugins.

Thanks to [crosire and the ReShade contributors](https://github.com/crosire/reshade) and the maintainers of the underlying SDKs. Custom rendering and testing by the Enhanced project, with AI-assisted development. All upstream credits and license notices remain applicable. Unofficial community mods.
