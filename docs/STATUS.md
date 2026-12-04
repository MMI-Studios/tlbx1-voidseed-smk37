# Implementation and validation

## Implemented

The desktop Void Seed algorithm guided the twelve-oscillator swarm, drift rates,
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
- Sixteen compiled-in factory presets (four with sequences), browsed with PATCH;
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
