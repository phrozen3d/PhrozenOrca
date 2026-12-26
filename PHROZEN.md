# PhrozenOrca rules

PhrozenOrca is a fork of OrcaSlicer for Phrozen printers. `AGENTS.md` and `tests/AGENTS.md` are
upstream files: keep them unchanged, and put every Phrozen rule here. Where they disagree, this file wins.

## Branches and versions

- Develop on `phrozen-custom-dev`, release from `release`. There is no `main`.
- `version.inc` holds two versions. `Phrozen_VERSION` is the product version that users see.
  `SoftFever_VERSION` is the OrcaSlicer version the code is based on. Projects, profiles and the update
  check compare it, so it changes only when an OrcaSlicer release is merged.
- Bring in OrcaSlicer releases with `git merge <tag>` and a merge commit. Do not cherry-pick, squash or
  copy upstream code: git then no longer knows what is merged, and the next merge conflicts everywhere.
- Resin is a separate project. Do not change `build_education.yml` or resin code here.

## Keep the difference to upstream small

- Put Phrozen code in its own files (`src/slic3r/GUI/PhrozenGUI/`, `src/slic3r/Utils/Phrozen*`) and
  connect it with a small hook. Do not rewrite upstream functions.
- Internal names stay `OrcaSlicer` (CMake targets, functions, the dependency folder `OrcaSlicer_dep`).
  Only what a user sees is named PhrozenOrca: executable, installer, icons, window text.
- Source strings keep the OrcaSlicer name. `I18N::brand()` replaces it when a string is shown, so the
  upstream translations stay valid. Use `I18N::translate_unbranded()` for text about the OrcaSlicer project.
- Links to the OrcaSlicer wiki go through `wiki_link()`.

## Never let a merge overwrite these

- The accent colour `#FF7C3F` (hover `#F05E20`) and the icons drawn with it.
- `PhrozenGUI/`, `Utils/Phrozen*`, the host type `htPhrozenConnect` at position 0.
- The Phrozen tool-change order in `GCode.cpp`: lift, change the filament, then move to the tower.
- `resources/profiles/Phrozen*`. The Phrozen filaments live in the Phrozen folder.
- Orca Cloud stays off (`AppConfig::CLOUD_SERVICES_AVAILABLE`), and so does full access for plugins
  (`PLUGIN_FULL_ACCESS_ALLOWED`). A slicing plugin needs a confirmation before it is enabled.
- The macOS signing steps and secrets, NSIS 3.11 and the artifact names in `.github/`.
- Do not bring back upstream workflows that act on issues, pull requests or releases.

## G-code and profiles

- `M106 P2` is the auxiliary fan and `M106 P3` is the exhaust fan.
- `;AUTO_LEVELING_2` in the start G-code is read by the printer. Do not remove it.
- A change to a profile needs a higher `version` in `resources/profiles/Phrozen.json`.
- Compare the sliced G-code with the last release before you merge a change to the slicing code, the
  start or end G-code, or a profile. Explain every difference.

## Build

```bash
build_win.bat -d --msvc --msbuild            # dependencies
build_win.bat -s --tests -i --msvc --msbuild # application and unit tests
./build_release_macos.sh -dx -a universal -t 12.0
./build_release_macos.sh -sx -a universal -t 12.0
```

Windows x64 and macOS 12 or later are supported. Linux code must keep compiling, but it is not shipped.
