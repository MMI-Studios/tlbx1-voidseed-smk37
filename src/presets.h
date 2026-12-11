/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef VOID_PRESETS_H
#define VOID_PRESETS_H
#include <stdint.h>
#include "engine.h"
#include "effects.h"
/* Factory presets. A preset with a sequence replaces the 128-step lane; its
 * pattern of `length` steps repeats across the loop.
 * Steps: 0 = rest, otherwise MIDI note + 1.
 */
typedef struct {
 const char *name;
 float param[VE_COUNT];
 int8_t fx[VF_FX_COUNT];
 uint16_t tempo;
 uint8_t length;
 const uint8_t *seq;
} vp_preset;
#define VP_COUNT 64u
extern const vp_preset vp_presets[VP_COUNT];
#endif
