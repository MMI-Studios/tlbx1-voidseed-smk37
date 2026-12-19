# Implementation and validation

## Void-Seed devices (2026-12-17)

Added Granulator and G8 with active-grain processing, patch and browser
project recall and Tape-Deck updater recognition. Native, storage, WASM,
live budget changes, legacy patch loading, simulated MIDI, SMK build and
offline packaging passed. The image uses 102,820 bytes and leaves 68,512
audio resource bytes. The owner reported a manual hardware pass and
especially liked how Granulator and G8 sound together on Void-Seed.
Individual grain budgets, Hold, routing and patch recall were not
reported separately.

## Genre-bank validation (2026-12-10)

Banks 2–4 now hold 48 distinct Industrial/Ambient/Techno-Trance sounds with
128-step phrases. Bank 1 was compared with its pre-change source and preserved.
All complete sequence-only renders passed bounded/non-silent output checks;
native/storage checks, WASM/worklet, SMK build and offline packaging passed.
Application: 97808 bytes; package identity is in build/smk/package-report.json.
Chromium genre loading, replacement warnings and playback passed. Hosted assets
were staged locally. Fixed slow opening remains; longer patch closing times
let the swarm evolve between gates. Hardware listening remains untested.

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


## Implemented

The desktop Void Seed algorithm guided the default twelve-oscillator swarm, drift rates,
entropy offsets, 50-second chaos cycle, swarm filter, 250 ms feedback loop,
diffusion, width/pan, filter ordering and opening/closing behavior. The board
adapter retains the working SMK scanner cadence, audio DMA/Q15 scaling, USB
service ownership, incremental LCD renderer and application-update loader.
As on Animate, CPU1 runs the right channel's diffusion/ladder/drive path through
the donor mailbox while CPU0 runs the swarm, the left channel and the mix
(sample-identical; build with AF_DUAL_CORE=0 for CPU0 only). A CPU1 fault or
stall retires it and CPU0 renders alone. There is no automatic overload voice
removal.

## Explicit differences and missing behavior

- The final filter is a bounded four-pole feedback ladder approximation, not
  FunDSP's exact Moog implementation. Saturation and sine use interpolated tables;
  modulation/coefficient work runs every 32 samples.
- Output has conservative gain and continuous saturation, not desktop gain parity.
  Feedback writes are bounded to prevent unbounded accumulation at ±100%.
- One swarm is retuned by the keyboard; velocity does not set its level.
- Sequence: one 128-step note lane, fixed 1/16 division and 50% gate. No recording,
  per-step parameter locks, probability, scale/chord mapping or arpeggiator yet.
- 64 compiled-in factory presets (52 with sequences), browsed with PATCH;
  see CONTROLS.md. Animate-style screen, Shift overlay, Overload page, splash and
  visualizer. Host-measured held-drone peaks are about −20 to −33 dBFS,
  matching the existing conservative gain; not measured on hardware.
- No device patch/project storage, arbitrary sources or
  visualizer. Browser project export/import is implemented.
- Fixed 44.1 kHz output; no selectable sample rate or bit depth. TRS MIDI disabled.
- No Animate sound, preset or wavetable data is linked.

## Checks

Native tests cover startup silence, evolving sustained output, all exposed
parameter endpoints, output bounds, closing, Hold after key release, repeated
randomization and edits while the sequencer runs. The WebAssembly module and
SMK application compile. The SMK linker checks flash/RAM bounds and key audio/
interrupt functions' SRAM placement. Packaging verifies the official input hash,
application hash/size, embedded loader and protected-byte preservation, and
round-trips both firmware wrappers.

The WASM worklet regression also passed project round-trip, malformed-import
preservation, repeated randomization and output-bound checks. Browser inspection
confirmed audio-worklet startup and both parameter banks fitting the shared
240×240 display. The updater accepted the generated package without MIDI access.
Exact candidate hashes are recorded in [HANDOFF](../HANDOFF.md).

These checks do not establish physical output level, key feel, worst-case CPU
load or subjective resemblance to desktop Void. The owner reports the initial dry build installed and ran perfectly to its
specifications. That report does not cover this subsequent FX/navigation update.
The working Animate application has not been changed or replaced.

## Effects and shared navigation

Distortion, chorus, tape delay and room reverb reuse the Animate/Melodee DSP,
with the same FX knob order. Dedicated preallocated buffers replace its shared
resource allocator. Default dry samples remain unchanged; the accepted output
bound is retained after effects. This is not a claim of identical complete
instrument output: Void remains stereo, has its own gain and frequency glide.
Common Home/PARA/FX/GLOBE/Shift routes and physical indicator bits now match
Animate. Unsupported performance modes remain inactive, not repurposed.
Browser project v2 adds effects/master and migrates v1 to dry defaults.

## Next hardware acceptance

After a deliberate installation: check a low-level held drone, all parameter
banks and wheel/fader routing; monitor GLOBE AUDIO % / LATE as feedback, drive
and resonance change; confirm USB identity still answers. Record the exact
package hash and observations before claiming hardware stability.
