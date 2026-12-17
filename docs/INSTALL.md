# Installing the Void candidate

## Candidate 2026-12-16: BUILD 3, USB MIDI to the computer

USB-MIDI moves from endpoint 1 to bulk endpoint 4 (0x84 / 0x04), the layout M-VAVE's
stock firmware uses: on endpoint 1 nothing the keyboard sent ever reached the
computer (see
[Animate USB MIDI investigation](https://github.com/MMI-Studios/tlbx1-animate-smk37/blob/9dffe1b176f1a22e2e00da14377b0fd5c2a80dfe/docs/USB_MIDI_OUT_INVESTIGATION.md)).
Same `usb.c` change as SynDRM BUILD 8, which passed the owner's hardware check (MIDI into
a DAW, Connect and check, saved-data backup and restore, with USB audio on). USB audio
stays on endpoints 2 and 3; bcdDevice 3.07. The RAM updater is unchanged
(`smk37-loader.bin` `4280ccc7…`). This updater page also accepts a keyboard running
SynDRM now. About → BUILD 3. Reproducible; all tests pass. Not yet tested on hardware.

| File | SHA-256 |
| --- | --- |
| `void-candidate.bin` (97,776 bytes) | `739328bd8d04b18056ca6ac980c22bc646d60b8dd1738c78c512fa03b8b3d8e6` |
| `void-update.bin` | `536399ee8b3fd0d5ae877656147dd2a211492c63ef1838d93684eb57a72041df` |
| `Void-SMK-37-Pro_983.fwsc` | `2e78538c078501870b1adfcbb2ca903338e4109e93e80255733365ec17883606` |
| `Void-SMK-37_983.fwsc` | `6840bb34b0a989247a7a138495c5085bf6f55567d414df95fbe680ee97e9fb77` |

## Candidate 2026-12-09e: About page "BUILD 1" and website

About page: build number on its own line below the version (BUILD 1), website
**tlbx.mmistudios.io**. Supersedes 2026-12-09d. Reproducible; tests pass. Not
tested on hardware.

| File | SHA-256 |
| --- | --- |
| `void-candidate.bin` (74816 bytes) | `b52a70cfd896bd3827e13c272a89bc4e4f3b834bc08dd3cefa21ba27156c0779` |
| `void-update.bin` | `963229ead8b23adbe58ba40fd19f3959926c36b4d2ddd1601464a7079ffa2d8b` |
| `Void-SMK-37-Pro_983.fwsc` | `e487c16360e81e2bb68fa1f1df9d03e814ee38b9b06c967032bc28c5f79b9105` |
| `Void-SMK-37_983.fwsc` | `a94c1e6688ff1ab178f231a78cfac4bc53ad9f664382c890fb82fbb20ba48214` |

## Candidate 2026-12-09d: Global About page

Global gains a read-only **About** page just before Overload (Overload stays Left
once from Audio; About is Left twice): name, version, firmware ID, MMI Studios /
Richard Bakos, Melodee credits, GPL-3.0, tlbx.mmistudios.io. Includes every
earlier change. Reproducible; tests pass (About drawn within the command budget).
Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `void-candidate.bin` (74816 bytes) | `08b3323503a703fdbe0bd8b36f18153ccb6fc7e2634f7df8843da5ef57fc4fd5` |
| `void-update.bin` | `01d2a53a35c2efbe6d9461ffbb9b10a0524fdc2b990cff6a60dd049171b58fe9` |
| `Void-SMK-37-Pro_983.fwsc` | `ac1a475e2db38092ad167b226952b63b08dac3c01a61b79cb1411544a340d369` |
| `Void-SMK-37_983.fwsc` | `bb2a25f1aa2373d6bb608acd13944410953a4abb304fec5cbdb3b21421760779` |

## Candidate 2026-12-09c: USB names "TLBX-1 Void-Seed SMK37"

Windows, DAWs and the updater now show **TLBX-1 Void-Seed SMK37** (audio: **TLBX-1 Void-Seed SMK37 Out** /
**In**; updater mode: **TLBX-1 Void-Seed SMK37 Update**), manufacturer **MMI Studios**,
instead of Melodee. USB IDs unchanged (shared by all four firmwares), so remove
old Melodee / other TLBX-1 entries in Device Manager if Windows keeps an old
name. The updater accepts all four TLBX-1 names, Melodee and SMK-37.
Includes the MIDI page. Reproducible; tests pass. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `void-candidate.bin` (74496 bytes) | `84f9e83186d6d2b4b02e1733507e5b50233337017c0436436f161e146186b305` |
| `void-update.bin` | `e5dd695db037ade29f1d1cd4734eaef7d16bcf2023fa9a89a3b9f6f9eb47fceb` |
| `Void-SMK-37-Pro_983.fwsc` | `03c3372990e853685f235f2db9f98775dab45d5b6caa03c72276b61fd2c530a2` |
| `Void-SMK-37_983.fwsc` | `e9fb6be27f8bfa570721f7f4bedd346d879e2fe308de1f30c86a8565f400b7ed` |

## Candidate 2026-12-09: MIDI page (channel, clock, transport) and USB MIDI out

Ported from Animate BUILD 5 (hardware-confirmed there): Global **MIDI** page with
MIDI CHANNEL, MIDI CLOCK (INT / MIDI IN) and TRANSPORT (OFF / ON); incoming USB
clock steps the sequencer and sets TEMPO; Start / Continue / Stop drive it. Keys,
wheels and sustain are queued as USB MIDI out (still not received by hosts; open
USB issue). Settings not saved (no device-settings storage in this firmware).
Reproducible; native tests pass incl. a sync test. Not tested on hardware.

| File | SHA-256 |
| --- | --- |
| `void-candidate.bin` (74368 bytes) | `17a3f80fdadd6633e457ff8dd360b4ed1ec30aef91ef57f7dd5b44b3733c2e2f` |
| `void-update.bin` | `0b0fb780b43071e553261374eee650b964931a90dbcd907e2cad34e53af2aaab` |
| `Void-SMK-37-Pro_983.fwsc` | `43e235ca674111333375ec326a16ebd8b0f950841ca71c5645b4dc097c5b599e` |
| `Void-SMK-37_983.fwsc` | `b971c8849369cec62372f44b6937dfd85df2b90d1806a687dc58a89a5f339a2d` |

The original dry build received owner hardware acceptance. This new FX/navigation
build has not yet been hardware-tested. Its filter and feature differences
are listed in [STATUS](STATUS.md). Installing replaces Animate's application;
it does not add a second selectable engine. Save any current sound first.

1. Build and package using the README commands. Check `build/smk/package-report.json`.
2. Start the server **from this child directory**:
   `python -m http.server 8796 --bind 127.0.0.1`.
3. Open <http://127.0.0.1:8796/web/update.html> in Chrome or Edge.
4. Select `build/smk/void-update.bin`. The page checks it against this build's
   generated hash. Do not select the raw `void-candidate.bin`.
5. With other MIDI/updater applications closed (one browser window only), tick the
   saved-state confirmation and click **Start device updater**. The page finds the
   SMK output (Melodee, TLBX-1 Animate SMK37 or SMK-37) itself, switches to the
   built-in updater (sound stops) and waits for its identity; if several outputs
   are visible it asks you to choose under **Other options**. **Connect and check**
   (running-firmware identity, no sound stop) is kept there as a diagnostic.
6. Then **Install / resume Void 983**. Keep power and USB
   connected until verification and restart finish. Interrupted programming can
   require hardware recovery.
7. Lower external playback volume before first audition. Use Shift + REPEAT for
   Hold, play a note, then FX to audition the effects. Inspect GLOBE Audio/Timing
   while changing controls; check Play/Hold LEDs and effect tails on Stop.

For the official M-UPGRADE utility, the Pro wrapper is
`build/smk/Void-SMK-37-Pro_983.fwsc`; the generic custom identity wrapper is
`Void-SMK-37_983.fwsc`. Use the wrapper matching the currently reported identity.
The browser route is intended for compatible custom SMK firmware/loaders.
Do not infer success solely from an updater timeout: inspect the screen and
the verified readback result. This task has not flashed or reset your device.
