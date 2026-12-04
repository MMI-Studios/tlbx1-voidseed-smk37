# Installing the Void candidate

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
5. With other MIDI/updater applications closed, click **Connect and check**.
   If application discovery fails, use **Refresh MIDI ports**, select the SMK's
   Melodee output and explicitly start its device updater as the page explains.
6. Confirm replacement, then **Install / resume Void 983**. Keep power and USB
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
