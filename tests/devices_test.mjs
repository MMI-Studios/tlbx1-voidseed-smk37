// SPDX-License-Identifier: GPL-3.0-only
import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
const messages=[];let Processor;
globalThis.AudioWorkletProcessor=class{constructor(){this.port={postMessage:m=>messages.push(m)};}};
globalThis.registerProcessor=(name,type)=>{assert.equal(name,'void-seed');Processor=type;};
await import('../web/worklet.js');
const module=await WebAssembly.compile(await fs.readFile(new URL('../web/void.wasm',import.meta.url)));
const p=new Processor({processorOptions:{module}});
assert(messages.some(m=>m.type==='font'&&m.data.length===480));
const save=()=>{p.command(['save']);return messages.findLast(m=>m.type==='project').data;};

const e=p.e,press=b=>{e.af_button(b,1,0);e.af_button(b,0,0);};
const initial=save();
assert.equal(initial.grainBudget,12);
e.af_button(0,1,0);press(10);e.af_button(0,0,0);
assert.equal(e.af_control_get(0),12);
e.af_encoder(5,1);e.af_pad(1,1);e.af_pad(1,0);
assert.equal(e.vf_setting(29),0);
press(15);assert.equal(e.af_control_get(0),13);
e.af_encoder(0,1);e.af_encoder(1,50);e.af_encoder(2,64);e.af_encoder(3,225);
press(15);assert.equal(e.af_control_get(0),14);
press(7);
assert.equal(initial.oscillators,12);
for(const n of [8,4,4,8,12,16,20,24,24]){
 e.af_encoder(1,n<12&&e.vf_setting(90)>=n?-1:1);
 assert.equal(e.vf_setting(90),n);
}
e.af_encoder(2,2);e.af_encoder(3,1);
assert.equal(e.vf_setting(9),1);assert.equal(e.vf_setting(7),24);
const render=()=>{
 let peak=0;
 for(let i=0;i<250;i++){
  e.af_render(128);
  for(const x of new Float32Array(e.memory.buffer,e.af_output(),256))
   peak=Math.max(peak,Math.abs(x));
 }
 return peak;
};
e.af_key(57,1);
for(const n of [24,8,12,16]){
 assert(e.vf_set_setting(7,n));assert(render()>0);
 const signal=enabled=>{
  const synth=new Processor({processorOptions:{module}}).e;
  synth.vf_set_setting(7,n);
  synth.vf_set_setting(76,enabled);
  synth.vf_set_setting(77,100);
  synth.af_key(57,1);
  for(let i=0;i<250;i++)synth.af_render(128);
  return new Float32Array(synth.memory.buffer,synth.af_output(),256).slice();
 };
 const wet=signal(1),dry=signal(0);
 assert(wet.some(x=>Math.abs(x)>1e-5));
 assert(wet.some((x,i)=>Math.abs(x-dry[i])>1e-5));
}
e.vf_set_setting(83,1);
for(let i=12;i<76;i++)e.vf_set_setting(i,0);
e.vf_set_setting(8,1);e.vf_set_setting(11,0);
assert.equal(render(),0);
e.vf_set_setting(9,0);for(let i=12;i<76;i++)e.vf_set_setting(i,15);
assert(render()>0);
const full=save();
assert(e.af_patch_save(0));
const buffer=new Uint8Array(e.memory.buffer,e.af_patch_buffer(),e.af_patch_bytes());
assert.equal(buffer.length,198);
assert(e.af_patch_complete(e.af_patch_request_id(),1,0));
assert(e.af_patch_load(1));assert.equal(e.vf_setting(76),0);
assert(e.af_patch_load(64));assert(e.af_patch_complete(e.af_patch_request_id(),1,198));
assert.deepEqual(save().devices,full.devices);
let hash=2166136261;
for(const b of buffer.slice(0,112))hash=Math.imul(hash^b,16777619);
new DataView(buffer.buffer,buffer.byteOffset).setUint32(112,hash,true);
assert(e.af_patch_load(64));assert(e.af_patch_complete(e.af_patch_request_id(),1,116));
assert.deepEqual(save().devices,initial.devices);
p.command(['load',full]);assert.deepEqual(save(),full);
p.command(['load',{...full,oscillators:13}]);assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),full);
const legacy=structuredClone(full);delete legacy.oscillators;
p.command(['load',legacy]);assert.equal(save().oscillators,12);
p.command(['load',full]);
const bad=structuredClone(full);bad.devices[70]=0;
p.command(['load',bad]);assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),full);
p.command(['load',{...initial,version:2}]);assert.deepEqual(save().devices,initial.devices);
for(const count of [4,8,12,16,20,24]){
 assert(e.vf_set_setting(90,count));
 for(let patch=0;patch<64;patch++){
  assert(e.af_patch_load(patch));
  assert.equal(e.vf_setting(90),count);
  e.af_key(57,1);
  const peak=render();
  assert(peak>0&&peak<=1,`patch ${patch} at ${count} oscillators peaked at ${peak}`);
  e.af_key(57,0);
 }
}
console.log('Void devices, 64 patches at six oscillator counts, gate and project checks passed');
