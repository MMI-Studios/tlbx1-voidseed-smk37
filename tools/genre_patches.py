#!/usr/bin/env python3
"""Void Seed factory banks 2-4 (Industrial, Ambient, Techno/Trance).

Writes src/genre_sequences.h and src/genre_presets.h from tools/genre_songs.py.
Void is one evolving twelve-oscillator swarm with a fixed four-second opening
and an adjustable closing time, so each patch picks one part of the shared
song and plays it as pitch movement: sequence steps retune the swarm (with
glide) and keep its gate open. Every step strikes a pitch: held notes and rests repeat
the previous pitch, so the swarm stays open and the part is heard as pitch
movement shaped by glide and the closing time.

Run: python3 tools/genre_patches.py  (from voidengine-firmware)
"""
from pathlib import Path
import genre_songs as G

ROOT = Path(__file__).resolve().parents[1]

# name, part, octave, chaos, entropy, feedback, diffusion, mod rate, level, width,
# close s (at least 6: the gate opens over a fixed 4 s), cutoff, resonance, drive, filter-pre, fx(dist, chorus, delay, reverb, level, pan, glide)
D = [
 # ---- Industrial (E minor) ----
 ('PISTON LUNG', 'drone', 2, .62, .28, -.58, .30, .55, .71, .70, 6.0, .26, .46, .30, 0, (22, 0, 14, 18, 120, 0, 6)),
 ('RIVET STORM', 'drone', 2, .88, .55, .42, .20, .80, .93, .90, 6.0, .58, .30, .18, 1, (14, 0, 24, 10, 118, 0, 0)),
 ('GHOST BELT', 'lead', 3, .44, .18, -.74, .70, .28, .88, 1.0, 6.0, .36, .40, .08, 0, (0, 26, 30, 46, 120, 0, 44)),
 ('ACID LUNG', 'drone', 2, .70, .40, .60, .34, .92, 1.0, .70, 6.0, .22, .70, .300, 1, (18, 0, 30, 14, 127, 0, 10)),
 ('SOOT ENGINE', 'drone', 2, .95, .72, -.40, .44, .30, .55, 1.0, 6.0, .17, .36, .42, 0, (30, 0, 0, 30, 116, 0, 0)),
 ('FROST GEARS', 'arp', 3, .26, .06, .84, .24, .85, 1.0, .45, 6.0, .5, .58, .215, 1, (0, 0, 22, 8, 127, 0, 12)),
 ('WELD SPARK', 'lead', 4, .84, .60, -.30, .14, .96, .76, 1.0, 6.0, .74, .32, .20, 0, (16, 0, 28, 20, 118, 0, 0)),
 ('RUST CHANT', 'drone', 3, .56, .26, -.84, .58, .14, 1.0, .80, 6.0, .40, .50, .198, 0, (8, 22, 18, 30, 127, 0, 60)),
 ('IRON RAIN', 'drone', 2, .98, .80, .30, .22, .82, .65, .95, 6.0, .52, .24, .30, 1, (24, 0, 0, 18, 116, 0, 0)),
 ('BOUNCE PLANT', 'bass', 2, .60, .24, .66, .28, .62, .96, .80, 6.0, .34, .52, .16, 1, (10, 0, 34, 16, 120, 0, 20)),
 ('SLAG HYMN', 'drone', 2, .36, .14, .90, .78, .10, .46, 1.0, 9.0, .30, .34, .10, 1, (0, 30, 12, 64, 120, 0, 30)),
 ('STEAM VALVE', 'drone', 3, .76, .50, .55, .40, .88, .92, .90, 6.0, .62, .44, .22, 1, (12, 0, 40, 18, 118, 0, 0)),
 ('RELAY HAZE', 'bass', 2, .50, .20, -.62, .52, .40, .92, .75, 6.0, .38, .48, .18, 0, (10, 18, 26, 24, 120, 0, 18)),
 ('MAGNET HUM', 'arp', 2, .66, .34, .72, .36, .74, 1.0, .85, 6.0, .28, .62, .20, 1, (14, 0, 20, 22, 120, 0, 8)),
 ('FUSED WIRE', 'lead', 3, .90, .66, -.46, .26, .70, .62, 1.0, 6.0, .48, .36, .32, 0, (24, 0, 36, 22, 116, 0, 24)),
 ('NIGHT SHIFT', 'drone', 3, .48, .22, .78, .50, .58, .89, 1.0, 6.0, .56, .34, .12, 1, (6, 24, 30, 40, 120, 0, 36)),
 # ---- Ambient (D dorian) ----
 ('DORIAN HAZE', 'drone', 2, .22, .07, .86, .88, .06, .41, 1.0, 14.0, .40, .12, 0, 1, (0, 46, 16, 92, 120, 0, 90)),
 ('ICE HALO', 'lead', 3, .08, .02, .60, .94, .75, .90, 1.0, 12.0, .78, .06, 0, 1, (0, 58, 28, 100, 118, 0, 70)),
 ('TIDE ORGAN', 'bass', 2, .30, .10, .80, .74, .08, .68, .90, 10.0, .30, .18, .02, 1, (0, 30, 10, 80, 120, 0, 96)),
 ('REED FIELD', 'drone', 3, .16, .05, .70, .90, .12, .71, 1.0, 16.0, .50, .10, 0, 1, (0, 50, 0, 96, 120, 0, 84)),
 ('SHADOW PULSE', 'bass', 2, .40, .16, -.70, .66, .16, .84, .85, 6.0, .26, .26, .04, 0, (0, 20, 24, 78, 120, 0, 50)),
 ('PAPER WINGS', 'drone', 3, .12, .04, .52, .96, .22, .87, 1.0, 15.0, .62, .08, 0, 1, (0, 54, 22, 104, 118, 0, 100)),
 ('SLOW ORBIT', 'arp', 3, .20, .06, .76, .84, .45, .84, 1.0, 9.0, .48, .14, 0, 1, (0, 40, 30, 88, 120, 0, 64)),
 ('BLUE DEPTHS', 'drone', 1, .34, .12, .90, .80, .04, .28, .80, 18.0, .22, .20, .03, 1, (0, 24, 0, 90, 120, 0, 110)),
 ('CANOPY GLASS', 'arp', 3, .06, .02, .48, .96, .8, 1.0, 1.0, 8.0, .82, .05, .056, 1, (0, 60, 34, 92, 127, 0, 40)),
 ('CHOIR CLOUD', 'drone', 3, .14, .06, .88, .86, .07, .63, 1.0, 16.0, .44, .12, .01, 1, (0, 44, 8, 100, 120, 0, 88)),
 ('MOON RIPPLE', 'lead', 3, .3, .03, -.48, .86, .6, .85, .90, 10.0, .52, .09, 0, 0, (0, 30, 26, 86, 118, 0, 54)),
 ('WARM CURRENT', 'bass', 2, .24, .08, .78, .70, .12, .64, .85, 12.0, .26, .16, .02, 1, (0, 34, 14, 70, 120, 0, 80)),
 ('RAIN GLINT', 'lead', 3, .07, .02, .66, .94, .7, .83, 1.0, 11.0, .70, .06, 0, 1, (0, 50, 24, 90, 118, 0, 46)),
 ('NORTH LIGHTS', 'arp', 3, .18, .07, .82, .90, .45, .71, 1.0, 13.0, .50, .10, 0, 1, (0, 42, 28, 94, 120, 0, 72)),
 ('DEEP SWELL', 'drone', 1, .30, .11, .86, .76, .03, .39, .80, 20.0, .20, .22, .03, 1, (0, 18, 0, 92, 120, 0, 108)),
 ('EMBER GLOW', 'lead', 3, .12, .04, .60, .92, .5, .72, 1.0, 14.0, .58, .08, 0, 1, (0, 50, 20, 98, 120, 0, 76)),
 # ---- Techno/Trance (A minor) ----
 ('NEON HIVE', 'drone', 2, .40, .14, .62, .46, .50, .93, .90, 6.0, .54, .22, .03, 1, (0, 20, 28, 26, 120, 0, 10)),
 ('ACID SWARM', 'drone', 2, .54, .20, -.56, .30, .80, 1.0, .65, 6.0, .24, .64, .224, 0, (12, 0, 30, 14, 127, 0, 14)),
 ('TUNNEL PULSE', 'drone', 1, .26, .07, .72, .32, .34, 1.0, .50, 6.0, .18, .34, .084, 1, (0, 0, 18, 8, 127, 0, 8)),
 ('ORBIT MOTOR', 'bass', 2, .44, .18, .56, .52, .66, .90, .95, 6.0, .44, .26, .05, 1, (0, 26, 30, 34, 120, 0, 22)),
 ('PLASMA WALL', 'drone', 2, .62, .28, .82, .62, .86, .94, 1.0, 6.0, .64, .32, .08, 1, (6, 40, 24, 44, 118, 0, 20)),
 ('LIQUID HIVE', 'arp', 3, .30, .08, -.60, .72, .8, 1.0, .85, 6.0, .38, .26, .078, 0, (0, 26, 34, 30, 127, 0, 30)),
 ('HYPER CLOUD', 'arp', 3, .56, .24, .70, .44, .95, 1.0, .90, 6.0, .72, .22, .140, 1, (4, 30, 22, 24, 127, 0, 10)),
 ('CHROME BEES', 'arp', 3, .22, .05, .48, .36, .9, 1.0, .75, 6.0, .75, .16, .132, 1, (0, 16, 34, 18, 127, 0, 4)),
 ('DUB TUNNEL', 'bass', 2, .36, .12, -.72, .64, .28, .96, .90, 6.0, .28, .30, .04, 0, (0, 30, 44, 46, 120, 0, 36)),
 ('ION SHOWER', 'drone', 3, .48, .18, .76, .50, .72, 1.0, 1.0, 6.0, .50, .28, .090, 1, (4, 26, 30, 32, 127, 0, 14)),
 ('MIRAGE CALL', 'lead', 3, .32, .10, .64, .80, .8, 1.0, .90, 6.0, .42, .20, .044, 1, (0, 46, 30, 40, 127, 0, 34)),
 ('SKY RUSH', 'lead', 4, .52, .22, .58, .48, .88, 1.0, 1.0, 6.0, .68, .20, .106, 1, (0, 36, 32, 30, 127, 0, 18)),
 ('SUB DRIFT', 'drone', 1, .18, .04, .80, .34, .22, 1.0, .40, 6.0, .14, .36, .075, 1, (0, 0, 16, 10, 127, 0, 24)),
 ('PHASE COMB', 'arp', 3, .42, .13, -.48, .70, .58, 1.0, .95, 6.0, .52, .26, .072, 0, (0, 40, 30, 28, 127, 0, 20)),
 ('DAWN CHORUS', 'lead', 3, .24, .07, .70, .86, .75, 1.0, 1.0, 6.0, .58, .12, .032, 1, (0, 44, 20, 58, 127, 0, 50)),
 ('LAST ASCENT', 'lead', 3, .50, .20, .84, .72, .76, .87, 1.0, 6.0, .64, .24, .04, 1, (0, 38, 32, 48, 118, 0, 26)),
]


def sequence(genre, song, part, octave):
    steps = [0] * 128
    for step, note, accent, hold in G.events(genre, song, part, octave):
        if part == 'arp' or part == 'lead':
            note = max(36, min(96, note))
        for k in range(hold + 1):
            steps[step + k] = note + 1
    # Void's gate opens over a fixed four seconds, so rests would starve the
    # swarm: every rest re-strikes the pitch before it. The sequence becomes
    # continuous pitch movement (glide shapes the jumps) and stays open.
    last = next(v for v in reversed(steps) if v)
    for s in range(128):
        if steps[s]:
            last = steps[s]
        else:
            steps[s] = last
    return steps


def c_float(v):
    s = repr(float(v))
    return (s if '.' in s or 'e' in s else s + '.0') + 'f'


def main():
    assert len(D) == 48 and len({d[0] for d in D}) == 48
    seq_lines = ['/* SPDX-License-Identifier: GPL-3.0-only */',
                 '/* Generated by tools/genre_patches.py from tools/genre_songs.py. Do not edit.',
                 ' * Eight-bar, 128-step phrases. 0 = rest; other values = MIDI note + 1. */',
                 'static const uint8_t genre_sequence[48][128]={']
    pre_lines = ['/* SPDX-License-Identifier: GPL-3.0-only */',
                 '/* Generated by tools/genre_patches.py from tools/genre_songs.py. Do not edit.',
                 ' * Rows 17-64 of vp_presets (factory banks 2-4); included inside its initializer. */']
    for i, d in enumerate(D):
        name, part, octave, chaos, entropy, fb, diff, rate, level, width, close, cut, res, drive, pre, fx = d
        assert len(name) <= 12 and name == name.upper()
        genre, slot = divmod(i, 16)
        song = G.SONGS[genre][slot]
        steps = sequence(genre, song, part, octave)
        assert any(steps[64:]) and steps[:64] != steps[64:], name
        base = G.degree_note(genre, 0, octave)
        hz = 440 * 2 ** ((base - 69) / 12)
        seq_lines.append(f' /* {G.GENRES[genre].title()} {slot + 1}: {name} — {G.TEMPOS[genre][slot]} BPM, {part} */')
        rows = [','.join(str(v) for v in steps[r:r + 16]) for r in range(0, 128, 16)]
        seq_lines.append(' {' + ',\n  '.join(rows) + '}' + (',' if i < 47 else ''))
        params = [hz, chaos, entropy, fb, diff, rate, level, .5, width, close, cut, res, drive, pre]
        sep = ',' if i < 47 else ''
        pre_lines.append(f' {{"{name}",{{{",".join(c_float(round(v, 4)) for v in params)}}},'
                         f'{{{",".join(str(v) for v in fx)}}},{G.TEMPOS[genre][slot]},128,genre_sequence[{i}]}}{sep}')
    seq_lines.append('};')
    (ROOT / 'src/genre_sequences.h').write_text('\n'.join(seq_lines) + '\n')
    (ROOT / 'src/genre_presets.h').write_text('\n'.join(pre_lines) + '\n')
    for i, d in enumerate(D):
        print(f'{i // 16 + 2}.{i % 16 + 1:02d} {d[0]:13s} {d[1]:6s} {G.TEMPOS[i // 16][i % 16]}')


if __name__ == '__main__':
    main()
