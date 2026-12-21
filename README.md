# TLBX Void Seed for SMK-37 Pro

![Static Badge](https://img.shields.io/badge/Version-0.3.1-orange)

## Switching SMK instruments

All seven instruments share one hardware bank. Compatible updates preserve it. Before switching or migrating, use **Back up saved data** with the original firmware running. A `-complete-` file includes all persistent user audio for Animate, SynDRM, HexR or Tape-Deck. Other instruments save patches and settings only. Unsaved edits, live Tape-Deck recordings and browser projects are excluded. Confirming a switch erases previous banks, settings and user audio.

Use the [updater](web/update.html) with one keyboard connected. After restart, use **Finish storage setup** if needed. Restore a matching backup with the updated browser and firmware. The updater checks the file and restores the bank, then restores and verifies audio in the original slots. Empty slots in a complete backup clear the corresponding overrides. Older patch-only files leave audio untouched. If interrupted, keep the file and retry the full restore. Restart to reload settings.

## GitHub firmware releases

Set the Actions variable `SMK37_V016_URL` to a direct public HTTPS download of the [official V016 input](assets/stock/README.md). Use a URL without credentials because pull requests can read it. The workflow verifies the stock hash and requires the JieLi 20260730.1 tools on GitHub-hosted Linux.

Set `package.json` to X.Y.Z and target `release/X.Y.Z`. PRs build the proposed merge and retain the portable update and checksum as Actions artifacts. After merging, push tag `vX.Y.Z` at the release commit. Branch pushes with a matching tag and tag pushes publish `TLBX-VoidSeed-SMK37-Firmware-X.Y.Z.bin` and its SHA-256 file to the GitHub Release. Different existing assets are never overwritten. The raw candidate and stock file are excluded.

See [CHANGELOG.md](CHANGELOG.md) for consolidated changes and current MIDI/updater limitations.

A standalone, single-engine Void Seed instrument for the M-VAVE SMK-37 Pro. It owns its C runtime, simulator, build tools and required board sources. It does not load Animate, its presets or its wavetables.

## Current instrument

- Twelve continuously drifting sine/saw/square/triangle oscillators.
- Chaos and entropy, swarm filtering, quarter-second stereo feedback/diffusion, filter-before/after-drive, pan, width and slow opening/closing.
- One evolving swarm with keyboard/MIDI pitch control, latched Hold and Open Void.
- All fourteen sound controls in two knob banks; contextual faders.
- Animate-style FX: distortion, chorus, delay/reverb sends, level, pan and glide.
- Shared Home/PARA/FX/GLOBE navigation and Play/Shift/Hold LED meanings.
- Per-parameter randomization masks and repeated Shift + ARP randomization.
- One live-editable 128-step note sequence across eight pad pages.
- Shared C synthesis and 240×240 display in the hardware-layout browser simulator.
- Validated browser project export/import, including sound, steps, masks, effects and master.
- Dedicated SMK-37_983 application, official-updater packages and local browser updater.

The owner accepted the initial dry firmware on hardware. This effects/navigation update still needs hardware acceptance; host checks do not establish timing or physical output quality. Read [status and differences](docs/STATUS.md) before installation.
In particular, the bounded ladder filter approximates the desktop Moog; this is not a claim of desktop sound parity. Void is one continuously evolving swarm, not multiple polyphonic Animate-style voices.

## Start the simulator

After compiling its WebAssembly module, run from this directory:

```powershell
python -m http.server 8796 --bind 127.0.0.1
```

Open <http://127.0.0.1:8796/web/> and click **Enable audio**. Shift + REPEAT toggles Hold; play a key to pitch the swarm. GLOBE → Engine → Open Void also opens the sound without a held key. See [controls](docs/CONTROLS.md).

## Build

This directory has its own Git repository. See [repository boundaries](docs/REPOSITORY.md) for local dependencies, ignored outputs and parent/submodule setup.

Use Linux or WSL, Python 3, a native C compiler, Node.js and Zig 0.13.0. SMK builds also require the JieLi pi32v2 Linux toolchain. Tool binaries are external build prerequisites, not source dependencies on another firmware directory.

```sh
python3 tools/build.py test
ZIG=/absolute/path/to/zig python3 tools/build.py wasm
JIELI_TOOLCHAIN=/absolute/path/to/toolchain python3 tools/build.py smk
node tools/package.mjs --stock '/absolute/path/to/SMK-37 Pro_016.fwsc'
```

The toolchain directory contains `pi32v2/` and `common/`. The build uses the existing Melodee toolchain driver; see [its build reference](vendor/melodee/BUILDING.md). The official stock input is user-supplied: [instructions](assets/stock/README.md). No build or packaging command accesses MIDI or flashes a device.

Outputs in `build/smk/`: `void-candidate.bin` (raw, not an installer), `void-update.bin` (browser updater), `Void-SMK-37-Pro_983.fwsc` (stock Pro identity) and `Void-SMK-37_983.fwsc` (custom identity). See [installation](docs/INSTALL.md).

GPL-3.0-only; see [LICENSE](LICENSE) and [attribution](LICENSING.md).


## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1 loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has 16 patches. Left/Right or K1 moves within that bank and stops at its first/last patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection. Choose a user bank, choose a destination patch, then press Pad 3 and confirm. Factory Bank 1 preserves the original sixteen sounds. Bank 2 is Industrial in E minor, Bank 3 Ambient in D dorian, and Bank 4 Techno/Trance in A minor. Every patch in Banks 2–4 includes a distinct 128-step sequence; matching bank and patch numbers share tempo/key with the other instrument firmwares. Factory loads warn before replacing sequence/tempo and do not start playback. See [Factory banks](docs/FACTORY_BANKS.md) for the catalog.

User patches store sound parameters, all seven FX settings and randomization masks. FMMI additionally stores mono/poly mode and voice limit. User sound loading preserves sequencer notes, tempo, transport, master level and performance gates. Storage failure or an empty/corrupt patch leaves the current sound unchanged. A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device banks. Export project still saves the complete browser project, including its sequence. Normal Save cannot erase another instrument’s bank.

## Release version

Run `npm run version:sync` to increment the patch version or
`npm run version:sync -- X.Y.Z` to set a specific version. The command
updates package.json, the README badge and, inside the TLBX-1 workspace,
the expected docs release version. Run `npm run version:sync -- --check`
to check these values without changing them.

The hardware and WASM builds read package.json for **GLOBE → About**.
Rebuild both after a version change, then package the firmware and refresh
the docs snapshot. The hosted installer checks the downloaded version.
Use matching `release/X.Y.Z` and `vX.Y.Z` refs for release builds.
