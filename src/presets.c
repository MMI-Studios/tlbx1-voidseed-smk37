/* SPDX-License-Identifier: GPL-3.0-only
 * Void Seed factory presets. Parameter order: base Hz, chaos, entropy,
 * feedback, diffusion, mod rate, level, pan, width, close seconds, cutoff,
 * resonance, drive, filter pre (1 before drive, 0 after).
 * FX order: distortion, chorus, delay send, reverb send, level, pan, glide.
 * Preset 1 equals the startup sound (engine defaults).
 */
#include "presets.h"
#define N(x) ((x)+1)
static const uint8_t slow_tide[32]={N(38),0,0,0,N(45),0,0,0,N(41),0,0,0,N(43),0,0,0,
 N(38),0,0,0,N(50),0,0,0,N(48),0,0,0,N(45),0,0,0};
static const uint8_t pulse_walk[32]={N(36),0,N(36),0,N(39),0,N(41),0,N(36),0,N(43),0,N(41),0,N(39),0};
static const uint8_t orbit[32]={N(45),0,0,0,0,0,0,0,N(52),0,0,0,0,0,0,0,N(48),0,0,0,0,0,0,0,N(55),0,0,0,N(50),0,0,0};
static const uint8_t machine_hum[32]={N(33),0,N(33),N(33),0,N(33),0,N(36),N(33),0,N(33),0,N(31),0,N(33),0};
#include "genre_sequences.h"
const vp_preset vp_presets[VP_COUNT]={
 {"INIT VOID",   {40,.5f,.2f,.8f,.5f,.1f,.8f,.5f,1,4,.5f,.2f,0,1},{0,0,0,0,104,0,0},120,0,0},
 {"DEEP SPACE",  {30,.3f,.15f,.9f,.8f,.05f,.85f,.5f,1,12,.25f,.15f,0,1},{0,0,0,80,104,0,0},120,0,0},
 {"SHIMMER",     {440,.2f,.08f,.6f,.7f,.3f,1,.5f,1,8,.85f,.1f,0,1},{0,70,0,90,104,0,0},120,0,0},
 {"RUST BELT",   {55,.7f,.35f,-.6f,.4f,.4f,.7f,.5f,.8f,5,.45f,.5f,.7f,0},{40,0,0,20,104,0,0},120,0,0},
 {"BEE SWARM",   {220,.8f,.6f,.3f,.3f,.7f,.9f,.5f,1,3,.6f,.25f,.1f,1},{0,40,0,20,104,0,0},120,0,0},
 {"SUB DRONE",   {36,.15f,.05f,.5f,.3f,.05f,1,.5f,.4f,10,.25f,.3f,.15f,1},{0,0,0,0,104,0,0},120,0,0},
 {"STORM FRONT", {80,1,1,.75f,.6f,.85f,.7f,.5f,1,6,.55f,.35f,.3f,1},{0,0,30,60,104,0,0},120,0,0},
 {"GLASS ORGAN", {660,.1f,.03f,.4f,.9f,.15f,1,.5f,.9f,6,.75f,.05f,0,1},{0,30,0,60,104,0,0},120,0,0},
 {"CATHEDRAL",   {110,.25f,.1f,.95f,.95f,.1f,.9f,.5f,1,15,.4f,.1f,0,1},{0,0,0,110,104,0,0},120,0,0},
 {"DARK MATTER", {25,.6f,.4f,-.85f,.7f,.2f,.9f,.5f,1,14,.18f,.55f,.25f,0},{0,0,0,50,104,0,0},120,0,0},
 {"RADIO GHOSTS",{330,.9f,.8f,.5f,.2f,.9f,.8f,.5f,.7f,4,.65f,.6f,.5f,0},{25,0,50,0,104,0,0},120,0,0},
 {"FROZEN LAKE", {165,.05f,.02f,.7f,.85f,.05f,.9f,.5f,1,18,.6f,.05f,0,1},{0,50,0,100,104,0,0},120,0,0},
 {"SLOW TIDE",   {73,.35f,.2f,.85f,.7f,.15f,.8f,.5f,1,10,.4f,.2f,0,1},{0,40,30,70,104,0,40},60,32,slow_tide},
 {"PULSE WALK",  {65,.6f,.3f,.5f,.4f,.5f,.75f,.5f,.8f,3,.5f,.4f,.35f,0},{15,0,45,25,104,0,10},100,16,pulse_walk},
 {"ORBIT",       {110,.4f,.25f,.8f,.6f,.25f,.85f,.5f,1,8,.5f,.2f,.1f,1},{0,0,0,80,104,0,60},72,32,orbit},
 {"MACHINE HUM", {55,.5f,.2f,.3f,.3f,.6f,.8f,.5f,.6f,2,.35f,.45f,.55f,0},{30,0,20,0,104,0,0},132,16,machine_hum},
#include "genre_presets.h"
};
