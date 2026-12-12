# Provenance

Where the code in this repository comes from, and under what terms.

## Sources

| Part | Repository | Commit |
|---|---|---|
| Dolphin + the UWP frontend | `danprice142/dolphin-uwp`, branch `uwp` | `4463b10186`, 2026-11-21 |
| Metroid Prime engine, mods and input changes | `shiiion/dolphin` (PrimeHack), branch `primehack-master` | `53f53e0f5b`, 2026-04-15 |
| PrimeHack's own base | Dolphin upstream | `d8558142ea`, 2026-03-11 |

`uwp` is the upstream UWP port, unmodified apart from the fork's own branch point.
`port/primehack-engine` merges PrimeHack into it; the merge commit `38b2ab5329` records the
conflict resolutions.

## What was taken from PrimeHack

- `Source/Core/Core/PrimeHack/` — 62 files, the engine and all 23 mods.
- Input changes: `InputCommon/ControllerEmu/ControlGroup/PrimeHack{Modes,AltProfile}.*`, the camera and
  beams/visors control groups inside `GCPadEmu` and `WiimoteEmu`, and the mouse abstraction
  (`GenericMouse`, `DInputMouseAbsolute`, `XInput2Mouse`, `QuartzInputMouse`).
- Hooks in roughly 120 existing Dolphin files: boot, MMU/memory, PowerPC VMCALL, ActionReplay frame
  tick, savestate stash/restore, hotkeys, config keys, ELF reader.

## What was deliberately not taken

PrimeHack's DolphinQt UI (18 files: graphics and cheats panes, mapping tabs, mod loader dialogs,
the CVar model). This build has no Qt; those screens are rebuilt in the ImGui frontend as later
phases. The files were removed rather than merged, so their absence is intentional, not a bad merge.

## Licence

Everything in the source tree is GPL-2.0-or-later: Dolphin and PrimeHack are both Dolphin forks
under the same terms, so the merge is licence-compatible and nothing is relicensed.

`COPYING` covers the aggregate and states the repo's convention that per-file licensing is declared
via SPDX tags. Files added by the PrimeHack merge carry:

```
// SPDX-License-Identifier: GPL-2.0-or-later
// From PrimeHack (https://github.com/shiiion/dolphin); see PROVENANCE.md
```

Files that PrimeHack *modified* keep Dolphin's original headers; the record of those changes is the
merge commit and the commits it brings in.

No copyright holder is asserted for the ported files — authorship is in the git history of
`shiiion/dolphin`, which this repository preserves.

## Third-party components

- `Externals/` — sources and licences, summarised in `Externals/licenses.md`.
- `Externals/FFmpeg-uwp/` — prebuilt FFmpeg DLLs with `LICENSE.txt`, shipped in the package under
  `licenses/ffmpeg`.

## Updating

```
# Dolphin UWP changes
git fetch upstream && git merge upstream/uwp

# PrimeHack changes (expect conflicts in the same ~17 files)
git fetch /path/to/primehack primehack-master && git merge FETCH_HEAD
```

## Naming

The package uses the identity assigned by Partner Center:

| Field | Value |
|---|---|
| `Identity Name` | `PeterV.PrimeHack` |
| `Publisher` | `CN=D2345E1D-E346-44D2-9606-50A7BA3AF5E1` |
| `PublisherDisplayName` | `Peter V` |
| Package Family Name | `PeterV.PrimeHack_yt2rj406wwjrj` |
| Store ID | `9P7SHV4VZP29` |
| `Application Id` | `PrimeHack` |
| URI scheme | `primehack:` |

It was renamed away from the upstream fork's Dolphin identity so this build installs side by side
with a Dolphin UWP install instead of sharing a package family and claiming the `dolphin:` scheme.

Consequences:

- Any certificate used to **sideload** this package must have the subject
  `CN=D2345E1D-E346-44D2-9606-50A7BA3AF5E1`, because the manifest publisher and the certificate subject
  must match exactly. Store submissions are signed by Microsoft instead.
- `Identity Version` must increase for every Store submission; the current value lives in
  `Source/Core/DolphinUWP/Package.appxmanifest`.
- Changing any identity field changes the Package Family Name, which moves the app's data directory
  (`%LOCALAPPDATA%\Packages\<PFN>\LocalState`).
