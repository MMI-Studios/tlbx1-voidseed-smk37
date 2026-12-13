# Void hardware controls

PARA opens sound controls, preserving the selected bank; FX opens effects. Left/Right switches banks. K1–K8
correspond to the eight displayed rows; the second bank has six controls.
Hold Shift while turning a sound knob for smaller increments.

| Knob | Bank 1 | Bank 2 |
|---|---|---|
| K1 | Base frequency, 10–2000 Hz | Width, 0–100% |
| K2 | Chaos, 0–100% | Close decay, 1–20 seconds |
| K3 | Entropy, 0–100% | Cutoff, 0–100% |
| K4 | Feedback, −100–100% | Resonance, 0–100% |
| K5 | Diffusion, 0–100% | Drive, 0–100% |
| K6 | Mod rate, 0–100% | Filter PRE: 1 before drive, 0 after |
| K7 | Level, 0–100% | Inactive |
| K8 | Pan, −50 left / 0 centre / +50 right | Inactive |

Cutoff maps linearly from 20 to 20,000 Hz. Mod rate retains the desktop control's
effect on the swarm filter; the twelve oscillator drift rates remain fixed.
Opening approaches its target over a four-second time constant; close decay is
also a time constant, not a hard end time.

In PARA, faders control **level, cutoff, resonance, drive**, respectively.
Pitch wheel controls **chaos** (center = 50%); modulation wheel controls
**entropy**. These are direct assignments, not pitch bend/vibrato.

## Drone and Hold

- Shift + REPEAT toggles **Hold**. Play a note, release it,
  and the swarm continues evolving until Hold is disabled.
- GLOBE opens the Global pages (see below): Audio K1 master, Timing K1 tempo, Engine K1 Hold and K5 Open Void.
- GLOBE again returns to the previous view; Shift + GLOBE returns Home. Other Global rows are read-only; rate/depth remain fixed.
- Hold and Open Void are independent gates: turn both off to close a drone.
- Keys retune the single swarm to the last pressed note; they do not create
  separate voices. Frequencies outside the supported range clamp to its ends.
- Sustain pedal holds the gate. Octave buttons transpose keyboard/MIDI pitch.
- Simulator **Close / release** or MIDI All Notes Off closes all gates and stops
  sequencing, using the configured release time.

## Randomization

Shift + Pad 6 opens the mask. Turn a knob right to include its parameter, left
to exclude it. Left/Right changes the mask bank. Shift + ARP applies a fresh
randomization each time, including while Hold is sounding. Level and frequency
start excluded; all other sound parameters start included.

## Sequencing

SEQ or Shift + Pad 2 opens the sequence. There are 128 steps, eight pages of
sixteen. Left/Right selects the page. Pads toggle steps; a newly enabled step
starts at MIDI note 48. Hold a pad while turning K1 to edit its note.
PLAY starts/stops at step 1; enabled steps have a fixed half-step gate at 1/16
division. Edits apply during playback. Hold/Open Void can keep sounding between
steps and after transport stops.

Shift + Pad 3 returns to sound parameters, preserving the bank.
Shift + Pad 4 opens Mixer (K1 level, K2 pan, F1 level; F2–F4 inactive).
Shift + PARA or Shift + Pad 8 opens modulation (K1 chaos, K2 entropy, K3 rate,
K4 width). Faders are inactive outside PARA/Mixer. PLAY toggles transport even
with Shift held; it does not close a held drone.

Startup uses Home: Pad 1 sound, 5 modulation, 7 mixer, 8 sequence, 9 presets,
10 Global, 11 masks, 13 FX, 16 visualizer. Other Home pads are inactive. Play, Shift and Hold light their
physical buttons; enabled step pads stay lit across views, matching Animate.
REC, SCALE, CHORD, Shift + PATCH and unshifted ARP/REPEAT are not implemented. Browser export
v2 saves sound, steps, tempo, Hold/Open state, masks, FX and master. Hardware user
banks save sounds separately from sequences. Import validates the complete file
before replacing the project.

## Patch banks and saving

PATCH (or Home Pad 9) opens the selected bank without changing sound. Pad 1
loads, Pad 2 returns Home, Pad 3 saves, and Pad 4 selects a bank. On the bank
screen, Pads 1–4 select Factory 1–4 and Pads 9–12 select User 1–4. Each bank has
16 patches. Left/Right or K1 moves within that bank and stops at its first/last
patch. Pad 1 or PARA confirms a load/save; Pad 2 or Left cancels.

Factory banks are read-only: Save from a factory bank opens user-bank selection.
Choose a user bank, choose a destination patch, then press Pad 3 and confirm.
Factory Bank 1 preserves the original sixteen sounds. Bank 2 is Industrial in
E minor, Bank 3 Ambient in D dorian, and Bank 4 Techno/Trance in A minor.
Every patch in Banks 2–4 includes a distinct 128-step sequence; matching bank
and patch numbers share tempo/key with the other instrument firmwares.
Factory loads warn before replacing sequence/tempo and do not start playback.
See [Factory banks](FACTORY_BANKS.md) for the catalog.

User patches store sound parameters, all seven FX settings and randomization
masks. FMMI additionally stores mono/poly mode and voice limit. User sound loading
preserves sequencer notes, tempo, transport, master level and performance gates.
Storage failure or an empty/corrupt patch leaves the current sound unchanged.
A save is reported successful only after storage commits.

Browser user banks use engine-specific IndexedDB and remain separate from device
banks. Export project still saves the complete browser project, including its
sequence. Device storage is isolated by firmware; switching firmware does not
share user patches between engines. If an existing device region is not blank,
use [Device storage setup](../web/provision.html) to back it up and explicitly
initialize this firmware's storage. Normal Save never silently erases foreign data.

## Screen, Shift shortcuts and visualizer

The screen uses Animate's layout and colours: the view name on the left of the
header, the step page on the right, `*` when the sound has been edited since the
last preset load, label/value rows with a position bar (bipolar values such as
feedback and pan fill from the centre), a legend line and a status footer
(PLAY/STOP, HOLD). In PARA the legend shows the four fader values (LVL, CUT, RES,
DRV). Power-on shows the TLBX-1 splash with VOID SEED for about 1.6 seconds
while the pads sweep; keys already play and any button or encoder skips it.

Holding **Shift** shows the available Shift shortcuts until you use one (or turn
a knob, which also keeps fine adjustment working). **Shift + Pad 16** (or Home
Pad 16) opens the visualizer; Left/Right switches oscilloscope, spectrum and
vectorscope. It shows the final stereo output after effects and master.

## Global pages

GLOBE toggles Global/previous view. Arrows select Audio, Timing, Engine, MIDI, About and
Overload (Left once from Audio reaches Overload, twice About, three times MIDI):
- Audio: K1 master (0–127, 127 unity); synth rate, AUDIO % CPU, active swarm and
  LATE BUFFERS.
- Timing: K1 tempo 30–300 BPM; length/division, HELD KEYS, SHED VOICES (always
  0: no automatic voice removal) and RENDER/IRQ/OTHER microseconds per buffer.
- Engine: K1 Hold, K5 Open Void; wheel use, loaded preset number and CPU1
  ONLINE/JOBS/TIMEOUTS.
- MIDI: K1 **MIDI CHANNEL** 1–16 (send channel for keys, wheels and sustain;
  default 1), K2 **MIDI CLOCK** INT / MIDI IN, K3 **TRANSPORT** OFF / ON. MIDI IN:
  the sequencer steps every 6 incoming clock ticks (sixteenths) and TEMPO follows
  the measured beat; with no clock, a playing sequence waits. TRANSPORT ON: MIDI
  Start restarts from step 1 (on the next tick with MIDI clock), Continue resumes,
  Stop stops. Same behaviour as Animate. These three are not saved: they return
  to 1 / INT / OFF at power-on. In FL Studio enable the keyboard's MIDI output
  and Send master sync. Keyboard -> computer MIDI is sent but does not yet
  arrive (open USB issue, see animate-firmware/docs/USB_MIDI_OUT_INVESTIGATION.md).
- About (read-only): TLBX-1 Void-Seed, version, build number, firmware ID SMK-37_983, MMI Studios /
  Richard Bakos, credits (based on Melodee by Leo Kuroshita; SMK port by
  ChanceTheMaker), license GPL-3.0, tlbx.mmistudios.io.
- Overload: the first buffer that crossed the overload budget since boot
  (total/render/scan/USB/other µs, voices, limit, scanner IRQs), read-only.
Hardware-only values show -- in the simulator.

## Effects

FX uses Animate's algorithms and control order: K1 distortion, K2 chorus,
K3 delay send, K4 reverb send, K5 track level, K6 track pan, K7 glide.
K8 is inactive (Void has no slot solo). Amounts are 0–127; pan −64–63.
Default FX are off, track level 104, centered pan and glide off, preserving
accepted dry output. Chorus, tempo-synced tape delay and room reverb retain
the inherited defaults. Glide smooths the swarm's base frequency.
Stop lets effect tails finish. Master attenuates the complete output including
tails. Randomization masks affect sound parameters, not FX.
Legacy v1 browser projects load with dry effects and unity master.

