# Void firmware handoff — 2026-12-01

## 2026-12-19 bug fixes

Use the updated local updater with the matching firmware for two-pass restore.
Storage recovery, MIDI reconnect handling and G8 bypass changed. Local storage,
simulated restore, WASM and SMK builds and offline packaging passed. Hardware
checks remain open. Back up saves and export user audio separately before
testing migration and reconnect on a spare keyboard.

## Audio (2026-12-18)

Audio K2 selects 4–24 oscillators. Pre-saturation gain doubled. All 64 presets passed at each count in WASM. Check loudness and CPU at 24 on hardware.
Native, storage, WASM device checks and SMK build passed. Packaging pending.

## Vectorscope (2026-12-18)

The display now uses up to 16× automatic vectorscope zoom.
Native display checks and WASM and SMK builds passed. Verify quiet and
loud patches on the keyboard next. Updater packages have not been refreshed.

## Void-Seed devices (2026-12-17)

Added Granulator and G8 with active-grain processing, patch and browser
project recall and Tape-Deck updater recognition. Native, storage, WASM,
live budget changes, legacy patch loading, simulated MIDI, SMK build and
offline packaging passed. The image uses 102,820 bytes and leaves 68,512
audio resource bytes. The owner reported a manual hardware pass and
especially liked how Granulator and G8 sound together on Void-Seed.
Individual grain budgets, Hold, routing and patch recall were not
reported separately.

## Firmware release automation (2026-12-13)

Added release branch PR builds and tag-matched GitHub Release uploads.
Local SMK builds and offline packaging passed. Workflow YAML and portable
hashes checked locally. Configure SMK37_V016_URL and verify the first hosted
run. No releases published or hardware flashed.
Restored Void-Seed read-error protection on both A/B selections. Native
fault injection passed for all pre-erase reads. The SMK build and offline
packaging passed (void-update.bin SHA-256
39f7c7487844f913ed0b38fb34d16ced1c290897450ec3af50d90fffa3d7d515).
Physical save/reboot/load remains unverified.

## Genre factory banks (2026-12-10)

Bank 1 is unchanged. Banks 2–4 now contain 48 distinct Industrial (E minor),
Ambient (D dorian), and Techno/Trance (A minor) sounds and 128-step sequences.
Matching family slots use shared tempos/keys. No storage format, DSP, or
transport changes. Bank labels expose genres; browser confirmation distinguishes
sequence-bearing factory loads from sound-only loads. See docs/FACTORY_BANKS.md.

Native catalog/storage tests, WASM build and worklet checks passed. Full-cycle
sequence-only renders confirm non-silent, bounded output for every new patch,
without Hold or played keys. Per-patch level/closing retuning produced Industrial
peaks 924–2985 Q15, Techno/Trance 698–3368 and softer Ambient 242–1117 over
one complete pattern. Fixed four-second opening is unchanged; longer closing
times sustain the evolving swarm between gates. These numeric checks do not establish musical quality or hardware
performance. SMK build and offline packaging passed (application 97808 bytes;
portable SHA-256 bd8aa0d5519f2dd6926fe90563ab4262e6fbd345d3aa1423603bba7776c4e717).
Genre-bank browser loading/playback passed in isolated Chromium; hosted assets
were verified and staged locally. Hardware audition remains pending.
No flashing, Git actions or deployment performed.

## Four factory/user banks (2026-12-10)

Implemented 64 factory sounds and 64 user slots, shared PATCH controls and
engine-specific browser/device persistence. User payload is compact and validated
before application; user loading preserves sequence/transport. Factory loads retain
their existing sequence behavior with an explicit confirmation warning. Hardware
storage uses grouped A/B replacement and ownership checks; browser IndexedDB writes
are acknowledged only after transaction commit. Device setup backs up before explicit
initialization when the namespace is not blank.

Validated native runtime plus all64 factory loads and all64 user round-trips,
invalid payload/stale acknowledgement/failed save handling, sequence preservation,
storage interruption/ownership tests, WASM build and worklet tests. Root browser
validation in Chromium passed all3 instruments: edit parameter, save User4 Patch16,
reload, load exact value, with no page errors in isolated browser contexts.
SMK compilation and offline packaging passed. Current local package identities and
hashes are recorded in build/smk/package-report.json. No hardware flashing or
physical persistence/manual sound audition was performed. Next: owner auditions
new presets and verifies save/reboot/load on hardware.


## Independent repository initialized (2026-12-04)

Owner requested independent Void Seed/FMMI repositories like Animate. Initialized
this directory on main, added portable line-ending rules and documented repository
boundaries. Existing source/vendor dependencies remain local; ignore checks
exclude build output, WASM, updater manifest and user-supplied stock firmware.
No staging, commits, remote creation, push, build, test or flashing performed.
Parent ignore rules unchanged. Initial commit/remote and parent submodule
registration remain owner-controlled next steps; see docs/REPOSITORY.md.

## Shared local simulator host (2026-12-04)

Started serve-sims.py on loopback port 8797 (PID 23056 at launch), with
/animate/, /voidseed/, /fmmi/ and /tlbx-loader. The loader is a chooser for
existing engine-specific verified updaters, not a replacement flashing protocol.
Added reusable serve-sims.cmd. No hosts-file edit is needed for the requested IP
URLs; no Windows startup service was installed. Browser launch commands succeeded;
CUA browser host and agent-browser were unavailable, so no interactive browser
acceptance is claimed. All pages/updaters/WASM returned HTTP 200. Each served
WASM initialized and rendered finite nonzero audio in Node. Void/FMMI current
WASM builds passed after adding their existing local freestanding header path;
Animate uses the just-built slot-LFO candidate. No device writes or Git actions.
Port changes create a different browser-storage origin; export old Animate
projects for transfer. Desktop packaging discussed only: Electron recommended
for existing Web MIDI/SysEx workflow; Tauri needs platform webview MIDI proof.
Next: owner auditions all three and decides whether to request desktop packaging.

## Animate-consistent UI, CPU1 and 16 presets (2026-12-04)

Owner asked (2026-12-04) for 16 fresh presets, Animate-consistent UI/navigation/
FX/global/diagnostic views (sequencers stay instrument-specific) and performance
and UI improvements. Chose factory-only presets, a fresh set of 16, and
authorized script edits, tests, SMK builds and offline packaging; no flashing,
no Git. No hardware CPU readings were available, so performance work is from
host profiling only.

Done: Animate screen layout ported into src/display.c (ui_* helpers: header,
rows with position bars, legend, footer); Shift overlay, numbered Home menu,
Animate-style preset browser/confirmation, four Global pages with Overload,
visualizer (Shift + Pad 16 / Home 16) using Animate's tlbx-display analyzer, the
TLBX-1 boot splash with this instrument's name, edited-sound `*`. CPU1 enabled
(AF_DUAL_CORE, default 1) with audio_worker.h copied from Animate's Melodee tree.
Void: render split into swarm/filter, per-channel delay/ladder/drive and mix;
CPU1 runs the right channel (bit-identical to the previous engine in a
14-million-sample host comparison, single and split). Oscillator switch replaced
by a fixed four-wave group (same arithmetic order). 16 presets (4 SEQ), host
held-drone peaks −20 to −33 dBFS. Pan now displays −50…+50.

Validation: native tests (all presets load exactly, preset 1 = startup sound,
CPU1-split equivalence, page/visualizer navigation, ≤64 display commands in
every view), inherited flash/updater tests, Node worklet test on the existing
WASM, host screen renders inspected. SMK build reproducible: raw 72,592 bytes,
SHA-256 `76d0190f5dd16f29b53c9b09df27453e396540d51ae78afa12d50fb42e0c8922`.
Packaged (V016 2d98ce72…): void-update.bin
`7341ef9f0b1ab10557f9bd80d125de1f016457e066bc393e41f362dfc9f0a345`, Pro .fwsc
`1239808e0ce05e3a42009cc66643a5d7887acef9e53046a53e63a98a05151b8a`, custom
`584340fc9190355810267c943d56c7bf5e735f9e8cee9e77e2bbcfd61ef3e757`.
WASM simulator NOT rebuilt (no Zig here). Next: owner hardware check of CPU1
ONLINE/JOBS/TIMEOUTS, AUDIO %, LATE with FX, splash, visualizer and presets.

## Factory presets (2026-12-01, later; superseded by the 2026-12-04 bank)

Owner asked for presets, adding preset functionality where missing. Chosen
scope: compiled-in factory presets only, a mix of sound-only and sound + sequence;
no device saving. Added `src/presets.c/.h` (10 presets, 2 with sequences) and a
PATCH browser/confirmation in `src/runtime.c` following Animate's shared layout
(Home Pad 9; Pad 1/PATCH ask; Pad 1/PARA confirm; Pad 2/Left cancel). Loading
replaces sound and FX (a sounding swarm glides to them); SEQ presets also replace
the lane and tempo. Gates, Hold/Open Void, transport, mask and master untouched.
SEQ presets are meant to be heard with Hold/Open Void (half-step gates against a
four-second opening). Host held-drone peaks about −23 to −33 dBFS.

Owner authorized edits by script (no apply_patch tool available), tests, builds
and offline packaging; no flashing, no Git. Native tests (new: every preset loads
exactly through the UI, display command bound, confirm/cancel paths, bounded
output with Hold + sequence) and inherited flash/updater tests passed. SMK build
reproducible: raw 58,700 bytes, SHA-256
`20cb39238d452530f8b405665ce23789d0ec1be291a34ae8c80bd921305da59a`. Packaged
with the official V016 input (2d98ce72…): void-update.bin
`043109ae3e12160532e3c0adc0488d7760abf69de7b63cfa65ba14d0e13f80b3`, Pro .fwsc
`8e151f93ba2debc9e78da90a7c74d2da186124aca57c58e484e1fd675f933650`, custom
`8c8ec17a865ff288c3294d715308fe1243a885ce416a1016fdc035edf3458ac6`;
web/update-release.json pins the new portable hash. **WASM simulator not
rebuilt** (Zig unavailable here); run `python3 tools/build.py wasm`. Hardware
audition of presets pending.

## Current FX/navigation update

Owner accepted the original dry build below: installed successfully and ran
perfectly to current specs. Subsequent changes add Animate/Melodee distortion,
chorus, tape delay and room reverb with matching FX controls, level/pan/glide,
master attenuation, common Home/PARA/GLOBE/Shift navigation and physical LEDs.
Dry default samples remain unchanged. Browser v2 projects add FX/master;
v1 imports use dry/unity defaults. Required sources are local and attributed.

Native FX impulse/tail, exact dry bypass, control/LED and held-step regressions
passed, as did inherited flash tests, SMK/WASM compilation, hot-path SRAM audit,
WASM project/audio tests and offline package verification. Browser FX canvas
inspected; Play LED class confirmed. No hardware writes or Git operations.
The new effects build still needs hardware output/load/control acceptance.
Free reserved pool: 109,472 bytes; raw application: 56,832 bytes.

| Current artifact | SHA-256 |
|---|---|
| void-candidate.bin | 459c84c0364ca6f80e45ae14d01aba67a4ba2e9e5857a22d5b4a8a5b6525d285 |
| void-update.bin | 1316fa726661eeee98061d8c58f55a3888042be75b8a60f7fa3ed1073fae3433 |
| Void-SMK-37-Pro_983.fwsc | d0944060e83c0eaf79f02a43009eb55f8bb786081563b8c8f2c59f1370fab4ca |
| Void-SMK-37_983.fwsc | ac5d85cbddaa2b8acfa1209d79e440548f7dab32bd6f97e87795f722b4bbafeb |

Use docs/CONTROLS.md for current mappings. Updater remains on port 8796.
Next: test new effects/tails/LEDs on hardware and monitor CPU/late buffers.

## Historical initial dry baseline (accepted subsequently)

Owner requested independent single-engine firmwares, starting Void Seed here.
Animate is the working hardware baseline and was left unchanged. No repository
initialization, commits, flashing or MIDI commands were performed for Void.
The owner authorized focused Void regressions and simulator/SMK compile checks.

## Current result

Void-only C swarm/drone engine, fourteen controls in two banks, Hold/Open Void,
masked randomization, live 128-step note sequence, shared runtime hardware-layout
simulator and validated browser project files. Local platform sources retain
the proven SMK scanner, USB ownership, Q15/DMA output and incremental display.
The port uses CPU0 only and never sheds voices automatically. See STATUS for
the ladder-filter approximation and missing functionality; do not claim desktop
sound parity or hardware stability from the following checks.

## Validation performed

- Native strict-warning build and regression tests: silence, sustained output,
  parameter extrema, bounds, closing, Hold, randomization and live edits passed.
- Inherited synthetic flash/profile tests passed, including changed host data,
  foreign/corrupt headers, failed-write retry and protected ranges.
- SMK and Zig 0.13.0 WebAssembly compile checks passed; hot-path SRAM and image
  bounds checked. Raw image 44,768 bytes; free reserved pool 192,032 bytes.
- Node WASM worklet test passed audio bounds, bank switching, complete project
  round-trip, rejection without mutation and repeated randomization.
- Browser: audio worklet started at 44.1 kHz; inspected both parameter-bank
  canvases in the physical layout. Corrected missing boolean play-state data
  that caused simulator-only pad cursor toggling.
- Browser updater loaded the final package and accepted its checksum/identity.
  No MIDI permission, probe or installation was requested.
- Packaging used the existing user-supplied V016 file read-only, with no stock
  binary copied into this child. All source dependencies are local; external
  compiler paths were supplied through environment variables.

## Candidate identity

Product `SMK-37_983`, version `Void 0.1`.

| Artifact | SHA-256 |
|---|---|
| `void-candidate.bin` | `dce563660a900238b3c1f3b2eb3c96785f9c5384b05ed79fa4d1af6de0a9b34c` |
| `void-update.bin` | `5bb989f80fcf6484b9a94222b92601238226c212f42664447d881405cd5b794b` |
| `Void-SMK-37-Pro_983.fwsc` | `e1103517e6e912613a7906f294d70fea75ca7bcb16518a41ca62d911719df69c` |
| `Void-SMK-37_983.fwsc` | `4742b522e33fd20d483ef38904cbfae07c525a19b8d4e9597e2a7b6cbc7d738e` |

Generated artifacts live in ignored `build/smk/`; the simulator module and
release JSON are generated too. Rebuild/repackage together after code changes.
Local server started on 127.0.0.1:8796, serving this directory.

Next: owner reviews the simulator and, when choosing to install, checks low-level
output, Hold, parameter extremes, timing, key feel and USB identity on hardware.
Do not reopen or modify Animate to address Void findings. Device persistence,
scale/chord/arp, recording and step parameter locks are optional follow-up work,
not implemented controls. Physical hardware acceptance remains outstanding.
