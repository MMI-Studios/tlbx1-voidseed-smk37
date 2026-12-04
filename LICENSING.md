# Licensing and source provenance

Void firmware is GPL-3.0-only; the full text is in LICENSE.

The SMK platform, RAM update loader, USB implementation, build driver and
packaging modules derive from Melodee/Felucca, credited to Leo Kuroshita
(@kurogedelic), Hügelton Instruments, Kerem Kilic (Ellic Studio), and the
SMK adaptations by Chance Roth / ChanceTheMaker. Original notices remain in
the vendored sources. The hardware-panel geometry also retains its attribution.

TLBX supplies the Void synthesis port, application controls, display, sequencing
and integration. The desktop Void Seed signal topology is the design reference;
this C implementation does not include FunDSP source and does not claim its
exact Moog response. No Animate wave bank or third-party synth samples are used.

The upstream LICENSING.md in vendor/melodee describes the larger upstream tree;
its third-party synth engines and assets are not included in this platform subset.
Official M-VAVE V016 is a user-supplied packaging input, never a distributed asset.

The effects subset in src/effects/ derives from Animate's Melodee effects:
distortion, chorus, delay and reverb, with local buffer/output integration.
The space-delay-derived code retains Charles Vestal's MIT notice in
vendor/melodee/LICENSES/MIT-schwung-space-delay.txt. Other original notices remain
in the imported source. Only effects/helpers/tables are included, not synth engines.

The TLBX-1 splash (src/splash.c), screen layout and output visualizer
(src/visual.c, vendor/tlbx-display/visual.*) are copied from the TLBX Animate
firmware. vendor/melodee/firmware/src/audio_worker.h is Melodee's CPU1 mailbox,
copied unchanged with its notices.
