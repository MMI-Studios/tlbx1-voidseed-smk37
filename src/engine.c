/* SPDX-License-Identifier: GPL-3.0-only
 * Void Seed's variable-size swarm and quarter-second feedback topology.
 * Control-rate drift/coefficient work; no allocation, transcendental library
 * calls or parameter-dependent alternate renderer in the audio path.
 */
#include "engine.h"
#include "sine_table.h"
#include "saturation_table.h"
const float ve_defaults[VE_COUNT]={40,.5f,.2f,.8f,.5f,.1f,.8f,.5f,1,4,.5f,.2f,0,1};
const float ve_min[VE_COUNT]={10,0,0,-1,0,0,0,0,0,1,0,0,0,0};
const float ve_max[VE_COUNT]={2000,1,1,1,1,1,1,1,1,20,1,1,1,1};
const char *const ve_labels[VE_COUNT]={"BASE HZ","CHAOS","ENTROPY","FEEDBACK","DIFFUSION","MOD RATE","LEVEL","PAN","WIDTH","CLOSE SEC","CUTOFF","RESONANCE","DRIVE","FILTER PRE"};
static const float lfo_hz[24]={.05f,.12f,.07f,.15f,.03f,.18f,.09f,.11f,.04f,.14f,.06f,.17f,
 .045f,.135f,.075f,.155f,.035f,.185f,.095f,.115f,.055f,.145f,.065f,.165f};
static float clamp(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}
static float sine(uint32_t p){unsigned i=p>>23;float t=(float)(p&0x7fffffu)*(1.f/8388608.f);return ve_sine[i]+(ve_sine[i+1]-ve_sine[i])*t;}
static float saturate(float x){float sign=x<0?-1.f:1.f;x*=sign;if(x>=3)return sign;float pos=x*(512.f/3.f);unsigned i=(unsigned)pos;return sign*(ve_sat[i]+(ve_sat[i+1]-ve_sat[i])*(pos-i));}
float ve_note(unsigned n){float f=8.1757989f;for(unsigned i=0;i<n&&i<128;i++)f*=1.059463094f;return f;}
void ve_init(ve_engine *e){unsigned char*p=(unsigned char*)e;for(unsigned i=0;i<sizeof *e;i++)p[i]=0;e->oscillators=12;for(unsigned i=0;i<VE_COUNT;i++)e->param[i]=e->smooth[i]=ve_defaults[i];}
int ve_set(ve_engine *e,unsigned p,float v){if(p>=VE_COUNT||!(v>=ve_min[p]&&v<=ve_max[p]))return 0;e->param[p]=p==VE_ORDER?(v>=.5f):v;return 1;}
void ve_gate(ve_engine *e,unsigned on){e->gate=!!on;}
/* Bounded four-pole feedback ladder approximation. This is not FunDSP's Moog
 * implementation; the difference is documented, rather than claiming parity.
 */
static float ladder(ve_engine *e,unsigned ch,float in,float a,float r){
 float *z=e->ladder[ch];float x=saturate(in-r*z[3]);
 for(unsigned k=0;k<4;k++){z[k]+=a*(x-z[k]);x=z[k];}return x;
}
/* One channel's diffusion delay, ladder and drive for a block. */
typedef struct {ve_engine *e;const float *low;unsigned n,ch,write;float a,r;float out[VE_BLOCK];} ve_channel_job;
static void ve_channel(ve_channel_job *j){
 ve_engine *e=j->e;const float *p=e->smooth;float *line=e->delay[j->ch];unsigned w=j->write;
 for(unsigned s=0;s<j->n;s++){
  float delayed=line[w];
  float v=j->low[s]*(1-p[VE_DIFFUSION])+delayed*p[VE_DIFFUSION];
  line[w]=clamp(j->low[s]+delayed*p[VE_FEEDBACK],-4,4);
  if(e->param[VE_ORDER]>=.5f)v=ladder(e,j->ch,v,j->a,j->r);
  if(p[VE_DRIVE]>.00001f)v=saturate(v*(1+p[VE_DRIVE]*8));
  if(e->param[VE_ORDER]<.5f)v=ladder(e,j->ch,v,j->a,j->r);
  j->out[s]=v;
  if(++w==VE_DELAY)w=0;
 }
}
/* Platform mailbox (audio_worker.h): CPU1 runs the right channel while CPU0
 * runs the left, then CPU0 joins before mixing. If CPU1 faults or stalls it is
 * retired: that one block's right channel repeats the left (its state may be
 * partly advanced, so it is not rerun), and CPU0 renders both afterwards. */
static int (*ve_hook_submit)(void (*)(void *),void *);
static int (*ve_hook_join)(void);
static unsigned ve_jobs,ve_lost;
void ve_worker_hooks(int (*submit)(void (*)(void *),void *),int (*join)(void)){ve_hook_submit=submit;ve_hook_join=join;}
unsigned ve_worker_stats(unsigned which){return which?ve_lost:ve_jobs;}
static void ve_channel_worker(void *context){ve_channel((ve_channel_job *)context);}
void ve_render(ve_engine *e,int32_t *out,unsigned frames){
 while(frames){unsigned n=frames>VE_BLOCK?VE_BLOCK:frames;float *p=e->smooth;
  for(unsigned j=0;j<VE_COUNT;j++){float coefficient=j==VE_FREQ&&e->glide>0?32.f/(800.f+e->glide*88200.f):.04f;p[j]+=(e->param[j]-p[j])*coefficient;}
  uint32_t inc[24];
  const unsigned count=e->oscillators;
  /* sqrt(12/count) keeps nominal swarm power consistent across groups. */
  static const float scale[6]={1.7320508f,1.2247449f,1.f,.8660254f,.7745967f,.7071068f};
  const float norm=scale[count/4-1];
  for(unsigned i=0;i<count;i++){
   e->lfo[i]+=(uint32_t)(lfo_hz[i]*(4294967296.f/VE_RATE)*n);
   /* +/-20 cents, using a small-exponent quadratic approximation. */
   float x=sine(e->lfo[i])*(20.f/1200.f)*.69314718f;
   float ratio=1+x+x*x*.5f;
   float frac=i*1.618f-(unsigned)(i*1.618f);
   float hz=p[VE_FREQ]*(i*.5f+1)*(1+(frac-.5f)*p[VE_ENTROPY])*ratio;
   inc[i]=(uint32_t)(clamp(hz,1,VE_RATE*.45f)*(4294967296.f/VE_RATE));
  }
  e->chaos+=(uint32_t)(.02f*(4294967296.f/VE_RATE)*n);
  float chaos=sine(e->chaos),fm=.2f+(chaos*.5f+.5f)*p[VE_CHAOS]*5;
  float cutoff=150+p[VE_MOD_RATE]*500*fm;
  /* sin(x) ~= x-x^3/6 at this bounded swarm cutoff. */
  float x=3.141592654f*cutoff/VE_RATE,f=clamp(2*x*(1-x*x/6),0,.99f);
  float hz=20+p[VE_CUTOFF]*19980;
  float a=(6.2831853f*hz)/(VE_RATE+6.2831853f*hz),r=p[VE_RESONANCE]*3.6f;
  uint32_t pan_phase=(uint32_t)(p[VE_PAN]*1073741824.f);
  float pl=sine(1073741824u-pan_phase),pr=sine(pan_phase);
  float gain_target=e->gate?.8f:0,step=(gain_target-e->gain)/((e->gate?4:p[VE_DECAY])*VE_RATE);
  /* Swarm and swarm filter per sample, then each channel's delay/ladder/drive
   * path, then the stereo mix. Same arithmetic in the same order as the single
   * per-sample loop; the two channel paths are independent, so CPU1 can run
   * the right channel while CPU0 runs the left. */
  float low[VE_BLOCK];
  for(unsigned s=0;s<n;s++){
   float swarm=0;
   for(unsigned i=0;i<count;i+=4){
    float phase;
    e->phase[i]+=inc[i];swarm+=sine(e->phase[i])*.04f;
    e->phase[i+1]+=inc[i+1];phase=e->phase[i+1]*(1.f/4294967296.f);swarm+=(phase*2-1)*.04f;
    e->phase[i+2]+=inc[i+2];phase=e->phase[i+2]*(1.f/4294967296.f);swarm+=(phase<.5f?1:-1)*.04f;
    e->phase[i+3]+=inc[i+3];phase=e->phase[i+3]*(1.f/4294967296.f);swarm+=(phase<.5f?phase*4-1:3-phase*4)*.04f;
   }
   float l=e->svf[1]+f*e->svf[0],high=swarm*norm-l-.5f*e->svf[0];
   e->svf[0]+=f*high;e->svf[1]=l;low[s]=l;
  }
  ve_channel_job right={e,low,n,1,e->write,a,r,{0}},left={e,low,n,0,e->write,a,r,{0}};
  int split=ve_hook_submit&&ve_hook_submit(ve_channel_worker,&right);
  ve_channel(&left);
  if(split){if(ve_hook_join())++ve_jobs;else{++ve_lost;for(unsigned s=0;s<n;s++)right.out[s]=left.out[s];}}else ve_channel(&right);
  for(unsigned s=0;s<n;s++){
   float c[2]={left.out[s],right.out[s]};
   float decor=chaos*p[VE_WIDTH]*(.01f*(.25f+p[VE_ENTROPY])+.06f);
   c[0]-=decor;c[1]+=decor;
   float mid=(c[0]+c[1])*.5f,side=(c[0]-c[1])*.5f*p[VE_WIDTH];
   e->gain=clamp(e->gain+step,0,.8f);
   /* Deliberate output headroom. Saturation is continuous, never voice removal. */
   float g=e->gain*p[VE_LEVEL]*.70f;
   out[s*2]=(int32_t)(saturate((mid+side)*g*pl)*24576);
   out[s*2+1]=(int32_t)(saturate((mid-side)*g*pr)*24576);
  }
  e->write=(e->write+n)%VE_DELAY;
  out+=n*2;frames-=n;
 }
}
