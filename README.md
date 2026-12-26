# RE Engine Enhanced

## Introduction
Experimental graphics modifications for supported RE Engine PC titles.

| Supported game | Graphics enhancements |
| --- | --- |
| [Devil May Cry 5](https://github.com/takagiginjo/ReEngine-Enhanced/tree/dmc5-enhanced) | DX12 native ReShade addon: pre-HUD experimental velocity blur, soft bloom, CA, exposure/contrast/saturation/temperature, vignette, and experimental raw-depth contact AO. Outdoor AO coverage is not confirmed. |
| [Resident Evil Village](https://github.com/takagiginjo/ReEngine-Enhanced/tree/resident-village-enhanced/native-addon-0.1.0/ResidentEvilVillage-Enhanced) | Native DX12 ReShade add-on, 0.1.0 diagnostics only. Read-only resource/pipeline/frame survey; no visual effects yet. |

## Development status
The previous Resident Evil Village Gughech_Village.fx First Light shader is retained in the earlier branch for reference only. It is a conventional back-buffer post-process and does not meet the pre-HUD requirement. Do not install it for the native-addon branch.

The native-addon branch is the active Village development path. Its first version only observes DX12 resources and command events; it does not alter rendering.

## Install
1. Back up existing mod files and configuration. Close the game.
2. Download the package for the exact game and branch from a successful GitHub Actions build or release. Do not install probe/debug artifacts.
3. Install ReShade with full add-on support for the game's rendering API, where required.
4. Follow the game-specific package instructions. Only install the game-specific binary.
5. Launch and verify the add-on appears in ReShade's Add-ons tab.

## Acknowledgements
Thanks to crosire and the ReShade contributors, the REFramework and RE Engine modding communities, and the maintainers of the underlying SDKs. Custom rendering and testing by the Enhanced project, with AI-assisted development. All upstream credits and license notices remain applicable. Unofficial community mods.
