# Changelog

User-visible changes for the standalone Void-Seed firmware for SMK-37 Pro. Consolidated from the implementation and project records on 2026-12-09; no unrecorded release dates are assigned. SMK-37_983 is the update identity.

## [0.3.1] - 2026-12-19

- Added a two-pass restore that checks the backup before writing, verifies each sector and commits bank ownership last. Retry an interrupted restore with the updated updater and matching firmware.
- Protected legacy saves during setup. The updater now saves persistent audio with the running instrument’s patches and settings. Complete restores reproduce every audio slot. Older patch-only backups leave audio unchanged.
- Improved USB MIDI recovery and updater port selection during reconnects.
- Fixed G8 smoothing so bypass returns to unity gain.

## [0.3.0] - 2026-12-19

- Added USB MIDI access to read, replace and clear individual user patches from the Library Manager.
- Added shared SMK-37 storage and verified backup and restore in the updater. Compatible updates keep saves. Confirming an instrument switch erases the previous banks and settings. Back up each instrument before switching.
- Raised gain by about 6 dB before output saturation. GLOBE → Audio K2 selects 4–24 oscillators with level compensation. Browser projects remember the count and older projects default to 12.
- Added automatic vectorscope zoom up to 16× for quiet signals while preserving stereo balance and audio levels.
- Added `npm run version:sync` for package.json, the README badge and the hosted release version. Hardware and simulator About screens, installer metadata and release assets now use the package version.

## [0.2.0] - 2026-12-17

- Added a live stereo Granulator and a 64-step G8 gate with editable factory rhythms. Both start bypassed. GLOBE → Audio selects 8, 12 (default), 16 or 24 grains and G8 placement before or after FX.
- Saved device settings with user patches and browser projects. Older patches and v1/v2 projects load with devices bypassed. Older firmware cannot read newly saved patches.
- Updated the browser updater to recognize Tape-Deck MIDI ports.
- When resuming an update, the browser rechecks the MIDI ports after the keyboard replies. It stops if another SMK appears or an original updater port changes.
- **Connect and check** now explains when it clears a verified connection and how to enable installation again with **Start device updater**.

## [0.1.2] - 2026-12-11

### Fixes

- The browser updater now stops if another updater conflicts with the selected keyboard. During the switch to update mode, it checks that the selected output disconnects, other keyboards stay connected and only one matching updater appears. Before installation, it rechecks the device identity and requires both MIDI ports to remain connected with matching IDs.
- Migrated USB MIDI streaming to endpoint 4 to restore outbound MIDI messages and device identity communication.
- Retained USB audio functionality and the existing device updater implementation.
- Extended MIDI discovery and updater port filtering to recognize keyboards running SynDRM.
- Updated browser asset versioning to prevent cached updater modules from interfering with device discovery.
- Expanded loader regression coverage for cross-firmware compatibility.
- Advanced the firmware build identifier to BUILD 3 and updated installation documentation and package references.

## [0.1.1] - 2026-12-11

- Added four factory and four user banks, each with 16 patches. Factory Bank 1 retains the original sounds; Banks 2–4 contain Industrial, Ambient and Techno/Trance sounds with individual 128-step sequences and coordinated tempos and keys across the four instruments. Loading confirms sound/sequence replacement.
- Added PATCH Pad 4 bank selection: Pads 1–4 select factory banks and Pads 9–12 select user banks. Left/Right and K1 stay within the selected 16-patch bank.
- Added confirmed user sound Save/Load on hardware and in separate browser-local banks. Sound parameters, FX and masks are saved without replacing sequencer data. Factory banks stay read-only; Save directs users to a user bank.
- Added backup and explicit initialization for nonblank storage. Save leaves unowned data untouched and aborts before erasing if either copy fails to read. Save reports success after durable commit, and failed or corrupt loads preserve the current sound.

## [0.1.0] - 2026-12-09

### Instrument

- Added a twelve-oscillator evolving swarm with sine/saw/square/triangle sources, drift, chaos, entropy, swarm filtering, stereo feedback/diffusion, pan and width.
- Added filter-before/after-drive routing, opening/closing behavior, keyboard/MIDI pitch control, latched Hold, sustain and Open Void for continuous drones.
- Exposed fourteen sound controls in two knob banks, contextual faders and per-parameter randomization masks with repeatable Shift + ARP randomization.
- Added one live-editable 128-step note sequence across eight pages.
- Added sixteen factory presets, four with sequences, replacing the earlier bank.
- Split right-channel diffusion/filter/drive processing onto CPU1, with CPU0 fallback if the worker fails. Kept bounded feedback and conservative output; automatic overload voice removal remains disabled.

### Effects and interface

- Added Animate-style distortion, chorus, delay/reverb sends, level, pan and glide.
- Unified Home/PARA/FX/GLOBE navigation, Shift overlay, preset confirmation, Play/Shift/Hold LED meanings, boot splash and edited-sound indicator.
- Added oscilloscope, spectrum and vectorscope views, plus performance diagnostics.
- Added a hardware-layout simulator using the C runtime and validated browser project import/export. Project v2 includes effects/master and migrates v1 to dry FX.

### MIDI and installation

- Added a Global MIDI page with channel selection, internal/external MIDI clock and optional Start/Continue/Stop following. External clock advances sixteenth steps every six ticks and measures tempo per beat. Settings reset at power-on.
- Added outgoing key/wheel/sustain MIDI queuing; host reception remains unresolved.
- Renamed USB strings to MMI Studios / TLBX-1 Void-Seed SMK37, including audio and updater suffixes. Updater filters accept all four TLBX-1 and legacy names.
- Made the browser updater use the device-updater-first route by default after package verification and saved-work confirmation. Retained direct identity probing under Other options and opt-in raw MIDI logging with `?rawlog`.
- Added independent local source dependencies, dedicated portable and official updater packages, and checked packaging with user-supplied official V016 input.

### Known limitations

- USB MIDI output and running-firmware identity replies remain unresolved; default loader entry works around discovery rather than fixing USB output.
- Void is one evolving swarm, not a polyphonic voice pool. The embedded ladder filter approximates desktop behavior; desktop sound/gain parity is not claimed.
- No device patch/project storage, recording, step parameter locks, probability, arpeggiator, scale/chord mapping, TRS MIDI or selectable sample format.
- Recent MIDI/USB-name changes have not received recorded hardware acceptance.
