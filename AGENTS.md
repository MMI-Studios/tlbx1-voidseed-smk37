# Void firmware contributor instructions

This project is a standalone Void Seed instrument for SMK-37 Pro, not Animate
or a multi-engine firmware. Read README.md, docs/STATUS.md, docs/CONTROLS.md and
HANDOFF.md before changing behavior. When working inside the parent workspace,
its AGENTS.md and continuity records also apply.

## Ownership and scope

`src/engine.c` owns synthesis; `src/runtime.c` owns controls, note gating and
sequencing. `src/hardware_entry.c` adapts the retained board services.
`vendor/` contains the required Melodee/Felucca platform and display sources;
preserve their licenses and credits. `web/` uses the same C runtime via WASM.
Do not introduce build-time source references into sibling/private projects.
Compilers and the user-supplied official stock packaging input are external
prerequisites. Never bundle proprietary stock firmware.

## Changes and validation

Keep common navigation, FX knob order and physical LEDs consistent with Animate:
PARA sound banks, FX effects, Shift + REPEAT Hold, Shift + ARP randomize,
GLOBE paged globals, Shift + GLOBE Home. Unavailable controls stay inactive.

State the user-visible behavior and ownership boundary before editing. Use
apply_patch for repository edits; obtain approval before another editing method.
Do not run Git commands, flash hardware or publish without explicit owner
authorization. Tests/builds require authorization. The current task authorizes
focused Void regressions and simulator/SMK compile checks, not flashing.

Authorized checks: `python3 tools/build.py test`, `python3 tools/build.py wasm`
(ZIG configured), and `python3 tools/build.py smk` (JIELI_TOOLCHAIN configured).
Offline packaging: `node tools/package.mjs --stock <official-V016-file>`.
Keep generated artifacts under ignored build paths. No allocation or expensive
per-sample library calls in DSP; keep critical code/data SRAM-resident and
preserve USB/scanner interrupt ownership. Do not restore automatic voice shedding.

Sequencer edits must work during playback. Document approximations and inactive
controls honestly. Compiling or simulator success does not establish hardware
acceptance. Update HANDOFF.md and current release notes after meaningful work;
reconcile existing release entries rather than appending contradictory history.
