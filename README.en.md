# Expanded City Range (Compatible)

[中文](README.md)

A Civilization VI: Gathering Storm mod: cities work, buy and build on tiles up to 4 (or 5) rings away. A GameCore plugin for [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader); the loader is included.

Version 1.1.0. Steam Workshop: <https://steamcommunity.com/sharedfiles/filedetails/?id=3857527441>

## What it does

Adds the game setup option "City Work Range (Rings)": 3 (base game), 4 (default) or 5. On your own tiles within that range:

- citizens can work; the city panel's citizen management shows these tiles and lets you assign or remove citizens;
- the city can buy tiles with gold (the purchase view follows);
- districts and wonders can be placed (the placement view follows);
- automatic citizen assignment, AI cities and AI placement use these tiles too. Human players and the AI get the same.

Also:

- Conditions that check what a city has "in its borders" without naming a distance (for example "the city has a certain feature") follow the setting; conditions that name a distance (for example "within 3 tiles") keep it.
- Culture border growth and the minimum distance between cities are unchanged. With 3 rings everything is as in the base game.
- At most 5 rings (reasons in section 4 of the write-up).

Game setup option (advanced options):

| Option | Default | Values |
|---|---|---|
| City Work Range (Rings) | 4 | 3 Rings (same as the base game), 4 Rings (up to 61 tiles per city), 5 Rings (up to 91 tiles per city) |

The setting is saved with the game and fixed for that game; in multiplayer the host's setting applies.

## Install

1. Either:
   - subscribe on the Steam Workshop (link at the top of this page),
   - or download `CityRange-1.1.0.zip` from [Releases](https://github.com/bingyang1132/civ6-expanded-city-range/releases) and extract the `CityRange` folder into the game's Mods folder (`Documents\My Games\Sid Meier's Civilization VI\Mods\`).
2. Enable "Expanded City Range (Compatible)" in Additional Content.
3. Start a game (new or loaded). The first time, the Civ6DllLoader loader installs itself and asks you to restart the game; restart once, and the loader updates itself from then on. In the gear panel at the top right of the main menu, "enable GameCore plugins" must be ticked.
4. Loader already installed (gear button at the top right of the main menu)? Quit the game completely after enabling the mod and start it again.

## Compatibility and notes

- Works together with Harmony in Diversity (HD).
- Known limits: some HD scripts (for example the handling after resources are placed on a player's tiles) only look at tiles within 3 rings, and the builder lens of the third-party mod More Lenses shows tiles beyond 3 rings in grey. That is their code and does not affect what this mod does.
- Bonuses that count tiles (for example buildings and beliefs that give yields per Coast or Desert tile) grow with the number of rings.
- Can be enabled together with [Civ6 Performance](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548311) and [Civ6 Performance - Optional Plugins](https://steamcommunity.com/sharedfiles/filedetails/?id=3856548507), and with [Policy Card Expiry Fix (Compatible)](https://github.com/bingyang1132/civ6-policy-expiry-fix).
- **Do not enable it together with other mods that do the same thing** (for example [Workable 4th Ring](https://steamcommunity.com/sharedfiles/filedetails/?id=3220078106) on the Workshop, or other four-ring plugins). If another plugin with the same function is already active, this plugin stays inactive and says so in its log.
- **Not guaranteed to be compatible with DLL mods that do not use Civ6DllLoader (mods that replace the whole GameCore); DLL mods that use Civ6DllLoader are compatible in principle. If you run into a bug, first check whether a DLL mod that does not use Civ6DllLoader is enabled.**
- Requires Gathering Storm. Current game version only; after a game update the plugin notices the mismatch, stays inactive and writes a log line, and the game runs as in the base game.
- Multiplayer: all players need the same mods; the host's setting applies. Multiplayer is untested.
- Saves: old saves made without this mod load with 3 rings (same as the base game). Loading a game started with 4 or 5 rings **after disabling this mod has not been tested** (the code suggests it does not crash, but citizens on the outer rings may produce nothing for a while); better not to disable it in the middle of a game.
- More rings mean more tiles for every city to process (37/61/91 per city for 3/4/5 rings), so turn processing grows accordingly.
- In-game test (2026-12-16): alone and together with the Civ6 Performance plugins, everything worked; the loader log showed no conflict or rejection.

Log: `Logs\Civ6DllLoader_Loader.log` in the game's user folder (the Civilization VI folder under Documents). When it works it has the lines `[CityRange] version 1.1.0 loading`, `[CityRange] active; …` and `[CityRange] city work range = N rings (…)`; when something is wrong, the log says why.

## Thanks

Thanks to PhantomJ_M for their contributions to the mod community. PhantomJ_M's [Workable 4th Ring](https://steamcommunity.com/sharedfiles/filedetails/?id=3220078106) is not compatible with the Civ6DllLoader framework. This mod is a completely independent implementation whose purpose is compatibility with Civ6DllLoader, so that players can use the performance optimizations and this feature together. About the independent implementation: [CLEANROOM.md](CLEANROOM.md); functional requirements: [REQUIREMENTS.md](REQUIREMENTS.md).

Civ6DllLoader's shell and runtime are included with the loader author's permission (unchanged, see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt)): <https://github.com/sociometry/Civ6DllLoader>.

Thanks to Claude for its help. This credit is for the work itself and is not an endorsement of any company.

## Building from source

Needs: Visual Studio 2022 or Build Tools (C++ x64), Python 3 (no extra packages), and the [Civ6DllLoader 1.5.5](https://github.com/sociometry/Civ6DllLoader/releases) release (extracted; `SDK\HookAPI.h` is not distributed with this repository, sha256 `e1c74f2e8800b07c107e499a3d6ce1c6ed8f7fd94d319995619b354b016ae8f5`).

```
build.cmd <extracted release>\SDK
```

`build.cmd` checks the sha256 of the loader files, checks that the mod id matches the loader SQL, builds the plugin and assembles `out\Mods\CityRange\` (copy it into the game's Mods folder). This repository contains no tests.

## Layout

| Path | Content |
|---|---|
| `CityRange/src/` | plugin source and version resource |
| `CityRange/mod/` | mod folder template: modinfo, setup option, Chinese and English text, `Config/CityRange_LoaderShell.sql` for the loader |
| `common/` | code shared with the sister mod: logging, version check, reading setup options |
| `scripts/check_mod_ids.py` | build-time mod id check |
| `REQUIREMENTS.md` | functional requirements (Chinese) |
| `CLEANROOM.md` | about the independent implementation |

## License

Not affiliated with or endorsed by Firaxis Games or 2K. No game files are included in this repository or the release packages.

MIT ([LICENSE](LICENSE)). The two bundled Civ6DllLoader files are not covered; see [THIRD_PARTY_Civ6DllLoader.txt](THIRD_PARTY_Civ6DllLoader.txt).

The source corresponds to commit `a87ca19` (2026-12-16) of the implementation repository.
