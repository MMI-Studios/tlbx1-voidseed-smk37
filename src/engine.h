/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef VOID_ENGINE_H
#define VOID_ENGINE_H
#include <stdint.h>
#define VE_RATE 44100u
#define VE_BLOCK 32u
#define VE_DELAY 11025u
enum {VE_FREQ,VE_CHAOS,VE_ENTROPY,VE_FEEDBACK,VE_DIFFUSION,VE_MOD_RATE,
 VE_LEVEL,VE_PAN,VE_WIDTH,VE_DECAY,VE_CUTOFF,VE_RESONANCE,VE_DRIVE,VE_ORDER,VE_COUNT};
typedef struct {
 float param[VE_COUNT],smooth[VE_COUNT];
 uint32_t phase[24],lfo[24],chaos,write;
 unsigned oscillators;
 float delay[2][VE_DELAY],svf[2],ladder[2][4],gain,glide;
 unsigned gate;
} ve_engine;
extern const float ve_defaults[VE_COUNT],ve_min[VE_COUNT],ve_max[VE_COUNT];
extern const char *const ve_labels[VE_COUNT];
void ve_init(ve_engine *);
int ve_set(ve_engine *,unsigned,float);
void ve_gate(ve_engine *,unsigned);
void ve_render(ve_engine *,int32_t *,unsigned);
float ve_note(unsigned);
void ve_worker_hooks(int (*submit)(void (*)(void *),void *),int (*join)(void));
unsigned ve_worker_stats(unsigned);
#endif
