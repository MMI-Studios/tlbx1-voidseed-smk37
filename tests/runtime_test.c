/* SPDX-License-Identifier: GPL-3.0-only */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "runtime.h"
#include "presets.h"
static ve_engine e;
static int32_t audio[64];
static void tap(unsigned b){af_button(b,1,0);af_button(b,0,0);}
static void(*job_fn)(void*);static void*job_ctx;
static int sync_submit(void(*f)(void*),void*c){job_fn=f;job_ctx=c;return 1;}
static int sync_join(void){job_fn(job_ctx);return 1;}
static unsigned energy(void){unsigned peak=0;for(unsigned i=0;i<64;i++){int v=audio[i];unsigned a=(unsigned)(v<0?-v:v);assert(a<=24576);if(a>peak)peak=a;}return peak;}
#include "patch_banks_test.h"
int main(void){patch_banks_test();
 /* Genre catalogs use 128 authored steps, synchronized tempos/keys, and
  * distinct phrases. A factory load may replace a pattern, never start it. */
 static const unsigned bpm[3][16]={{128,132,126,136,130,124,134,128,138,132,126,140,130,136,124,134},{64,68,72,60,76,66,70,62,80,74,68,72,64,78,66,70},{132,136,138,128,140,134,142,130,136,138,132,144,128,140,134,138}};
 static const unsigned tonic[3]={4,2,9};
 for(unsigned i=16;i<VP_COUNT;i++){
  const vp_preset *p=&vp_presets[i];unsigned genre=(i-16)/16,notes=0,late=0;
  assert(p->seq&&p->length==128&&p->tempo==bpm[genre][i%16]);
  for(unsigned s=0;s<128;s++)if(p->seq[s]){unsigned pc=(p->seq[s]-1+12-tonic[genre])%12;
   assert(pc==0||pc==2||pc==3||pc==5||pc==7||pc==(genre==1?9:8)||pc==10);notes++;if(s>=64)late++;}
  assert(notes>=8&&late>0);
  for(unsigned j=16;j<i;j++){assert(strcmp(p->name,vp_presets[j].name));assert(memcmp(p->seq,vp_presets[j].seq,128));}
 }
 ve_init(&e);assert(!ve_set(&e,VE_FREQ,0));assert(!ve_set(&e,99,1));
 ve_render(&e,audio,32);assert(energy()==0);ve_gate(&e,1);
 unsigned peak=0;for(unsigned b=0;b<14000;b++){ve_render(&e,audio,32);unsigned p=energy();if(p>peak)peak=p;}assert(peak>100);
 /* Every exposed parameter endpoint, both orderings, with persistent feedback. */
 for(unsigned p=0;p<VE_COUNT;p++)for(unsigned end=0;end<2;end++){
  assert(ve_set(&e,p,end?ve_max[p]:ve_min[p]));
  for(unsigned b=0;b<2000;b++){ve_render(&e,audio,32);energy();}
  assert(ve_set(&e,p,ve_defaults[p]));
 }
 ve_set(&e,VE_DECAY,1);ve_gate(&e,0);for(unsigned b=0;b<20000;b++)ve_render(&e,audio,32);assert(energy()<2);
 af_init();af_key(60,100);af_key(60,0);assert(!af_voice_count());
 af_button(AC_SHIFT,1,0);tap(AC_REPEAT);af_button(AC_SHIFT,0,0);af_key(60,100);af_key(60,0);assert(af_voice_count());assert(af_button_lights()&(1u<<7));
 for(unsigned b=0;b<10000;b++){af_render_q15(audio,32);}
 assert(af_voice_count());
 af_release();assert(vf_setting(1)==0);
 af_init();assert(af_control_get(0)==V_HOME);float before=vf_get(VE_CHAOS);af_button(AC_SHIFT,1,0);tap(AC_ARP);float first=vf_get(VE_CHAOS);tap(AC_ARP);assert(first!=before&&vf_get(VE_CHAOS)!=first);assert(vf_get(VE_LEVEL)==.8f);
 af_button(AC_SHIFT,0,0);assert(vf_set_step(0,61));af_button(AC_PLAY,1,0);af_render_q15(audio,32);assert(af_voice_count());assert(vf_set_step(1,73));assert(vf_step(1)==73);
 assert(!vf_set_step(128,1));assert(!vf_set_setting(0,0));
 assert(af_button_lights()&(1u<<16));unsigned lit=af_pad_lights(0);tap(AC_FX);assert(af_control_get(0)==V_FX&&af_pad_lights(0)==lit);
 af_encoder(0,30);assert(vf_fx_get(VF_DIST)==30);float unchanged=vf_get(VE_LEVEL);af_fader(0,0);assert(vf_get(VE_LEVEL)==unchanged);
 tap(AC_GLOBE);assert(af_control_get(0)==V_GLOBAL);tap(AC_GLOBE);assert(af_control_get(0)==V_FX);
 af_button(AC_SHIFT,1,0);assert(af_button_lights()&(1u<<11));tap(AC_GLOBE);af_button(AC_SHIFT,0,0);assert(af_control_get(0)==V_HOME);
 tap(AC_PARA);tap(AC_RIGHT);assert(af_control_get(1)==1);tap(AC_FX);tap(AC_PARA);assert(af_control_get(1)==1);
 tap(AC_GLOBE);assert(af_control_get(6)==0);af_encoder(0,-27);assert(vf_setting(4)==100);tap(AC_RIGHT);af_encoder(0,3);assert(vf_setting(0)==123);tap(AC_RIGHT);af_encoder(4,1);assert(vf_setting(2)==1);
 tap(AC_SEQ);af_pad(2,1);af_encoder(0,12);assert(vf_step(2)==61);af_pad(2,0);af_encoder(0,12);assert(vf_step(2)==61);
 vf_fx_init();for(unsigned i=0;i<64;i++)audio[i]=(int32_t)i*30-1000;
 int32_t dry[64];for(unsigned i=0;i<64;i++)dry[i]=audio[i];vf_fx_process(audio,32,120);for(unsigned i=0;i<64;i++)assert(audio[i]==dry[i]);
 for(unsigned fxid=0;fxid<4;fxid++){vf_fx_init();vf_fx_set(fxid,100);unsigned tail=0,changed=0;for(unsigned b=0;b<1600;b++){for(unsigned i=0;i<64;i++)audio[i]=b==0&&i<2?12000:0;vf_fx_process(audio,32,120);energy();if(b==0)changed=audio[0]!=12000;if(b>0)tail|=energy();}assert(fxid==0?changed:tail);}
 /* Factory presets: PATCH browses without changing the sound; Pad 1 asks,
  * Pad 1 or PARA confirms, Pad 2 or Left cancels. Every preset loads exactly. */
 for(unsigned i=0;i<VP_COUNT;i++){const vp_preset*f=&vp_presets[i];af_init();vf_set_step(5,61);float before=vf_get(VE_CHAOS);
  tap(AC_PATCH);assert(af_control_get(0)==9);af_patch_select(i);af_draw();assert(ac_display_count()<=64);assert(vf_get(VE_CHAOS)==before);
  af_pad(0,1);af_pad(0,0);assert(af_control_get(0)==10);af_draw();assert(ac_display_count()<=64);
  if(i&1)tap(AC_PARA);else{af_pad(0,1);af_pad(0,0);}
  assert(af_control_get(0)==9);assert(!(af_button_lights()&(1u<<16)));
  for(unsigned p=0;p<VE_COUNT;p++)assert(vf_get(p)==(p==VE_ORDER?(f->param[p]>=.5f):f->param[p]));
  for(unsigned k=0;k<VF_FX_COUNT;k++)assert(vf_fx_get(k)==f->fx[k]);
  if(f->seq){assert(vf_setting(0)==f->tempo);for(unsigned s=0;s<128;s++)assert(vf_step(s)==f->seq[s%f->length]);}
  else{assert(vf_step(5)==61);assert(vf_setting(0)==120);}
  if(i>=16){unsigned audible=0;tap(AC_PLAY);unsigned blocks=(VE_RATE*60/f->tempo/4/32+1)*128;for(unsigned b=0;b<blocks;b++){af_render_q15(audio,32);unsigned level=energy();if(level>audible)audible=level;}assert(audible>(i>=32&&i<48?200u:650u));tap(AC_PLAY);}
  af_button(AC_SHIFT,1,0);tap(AC_REPEAT);af_button(AC_SHIFT,0,0);af_key(48,100);af_key(48,0);tap(AC_PLAY);for(unsigned b=0;b<8000;b++){af_render_q15(audio,32);energy();}tap(AC_PLAY);af_release();}
 af_init();tap(AC_PATCH);tap(AC_RIGHT);tap(AC_PATCH);assert(af_control_get(0)==10);tap(AC_LEFT);assert(af_control_get(0)==9&&vf_get(VE_FREQ)==vp_presets[0].param[VE_FREQ]);
 af_pad(1,1);af_pad(1,0);assert(af_control_get(0)==V_HOME);af_pad(8,1);af_pad(8,0);assert(af_control_get(0)==9);
 /* CPU1 right-channel split (synchronous stand-in for the mailbox) is sample-identical. */
 {static ve_engine x,y;ve_init(&x);ve_init(&y);ve_set(&x,VE_DRIVE,.4f);ve_set(&y,VE_DRIVE,.4f);ve_set(&x,VE_ORDER,0);ve_set(&y,VE_ORDER,0);ve_gate(&x,1);ve_gate(&y,1);int32_t ax[64],ay[64];
  for(unsigned b=0;b<6000;b++){ve_worker_hooks(0,0);ve_render(&x,ax,32);ve_worker_hooks(sync_submit,sync_join);ve_render(&y,ay,32);for(unsigned k=0;k<64;k++)assert(ax[k]==ay[k]);}
  assert(ve_worker_stats(0)>0);ve_worker_hooks(0,0);}
 /* Preset 1 is the startup sound; Animate-style navigation: four Global pages
  * (Left from Audio reaches Overload), Shift + Pad 16 / Home Pad 16 visualizer,
  * and every view draws within the 64-command display list. */
 af_init();for(unsigned p=0;p<VE_COUNT;p++)assert(vf_get(p)==vp_presets[0].param[p]||(p==VE_ORDER));
 tap(AC_GLOBE);tap(AC_LEFT);assert(af_control_get(6)==5);af_draw();assert(ac_display_count()<=64);tap(AC_RIGHT);assert(af_control_get(6)==0);tap(AC_GLOBE);
 af_button(AC_SHIFT,1,0);af_pad(15,1);af_pad(15,0);af_button(AC_SHIFT,0,0);assert(af_control_get(0)==AC_VIEW_VIS);tap(AC_RIGHT);af_draw();assert(ac_display_count()<=64);
 af_button(AC_SHIFT,1,0);af_draw();assert(ac_display_count()<=64);tap(AC_GLOBE);af_button(AC_SHIFT,0,0);assert(af_control_get(0)==V_HOME);af_pad(15,1);af_pad(15,0);assert(af_control_get(0)==AC_VIEW_VIS);
 {static const unsigned buttons[]={AC_PARA,AC_FX,AC_SEQ,AC_GLOBE,AC_PATCH};for(unsigned i=0;i<5;i++){af_button(AC_SHIFT,1,0);tap(AC_GLOBE);af_button(AC_SHIFT,0,0);tap(buttons[i]);for(unsigned r=0;r<4;r++){af_draw();assert(ac_display_count()<=64);tap(AC_RIGHT);}}
  for(unsigned p=1;p<16;p++){af_button(AC_SHIFT,1,0);af_pad(p,1);af_pad(p,0);af_button(AC_SHIFT,0,0);af_draw();assert(ac_display_count()<=64);}}
 af_draw();assert(ac_display_stride()==56&&ac_display_count()<=64);
 /* Global MIDI page (Overload moves to page 5): send channel, MIDI CLOCK, TRANSPORT. */
 {static int32_t q[64];af_midi(0xFC,0,0);tap(AC_GLOBE);tap(AC_LEFT);assert(af_control_get(6)==5);tap(AC_LEFT);assert(af_control_get(6)==4);af_draw();assert(ac_display_count()>11&&ac_display_count()<=64);tap(AC_LEFT);assert(af_control_get(6)==3);af_draw();assert(ac_display_count()<=64);
  assert(af_midi_channel()==0);af_encoder(0,20);assert(af_midi_channel()==15);af_encoder(0,-3);assert(af_midi_channel()==12);af_encoder(0,-20);assert(af_midi_channel()==0);
  if(af_control_get(4))tap(AC_PLAY);
  af_midi(0xFA,0,0);assert(af_control_get(4)==0);                                   /* transport off: Start ignored */
  af_encoder(2,1);af_midi(0xFA,0,0);assert(af_control_get(4)==1&&af_control_get(5)==0);af_midi(0xFC,0,0);assert(af_control_get(4)==0);
  af_encoder(1,1);af_draw();assert(ac_display_count()<=64);                          /* MIDI CLOCK: MIDI IN */
  af_midi(0xFA,0,0);for(unsigned b=0;b<3000;b++)af_render_q15(q,32);assert(af_control_get(4)==1&&af_control_get(5)==0); /* waits for clock */
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==0);
  for(unsigned t=0;t<5;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}assert(af_control_get(5)==0);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==1);
  for(unsigned t=0;t<24;t++){af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);}
  assert(af_control_get(5)==5);assert(vf_setting(0)>=118&&vf_setting(0)<=120);       /* 928-sample ticks: about 119 BPM */
  af_midi(0xFC,0,0);assert(af_control_get(4)==0);af_midi(0xFB,0,0);assert(af_control_get(4)==1&&af_control_get(5)==5);
  af_midi(0xF8,0,0);for(unsigned b=0;b<29;b++)af_render_q15(q,32);assert(af_control_get(5)==5);
  af_midi(0xFC,0,0);af_encoder(1,-1);af_encoder(2,-1);vf_set_setting(0,120);tap(AC_GLOBE);}
 printf("Void: silence, evolving Hold, endpoint bounds, release, repeated randomization and live sequence checks passed; peak %u\n",peak);
}
