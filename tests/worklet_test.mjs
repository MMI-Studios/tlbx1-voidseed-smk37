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
const initial=save();p.command(['load',{...initial,params:[NaN,...initial.params.slice(1)]}]);
assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),initial);
const changed=structuredClone(initial);changed.params[1]=.73;changed.steps[127]=85;changed.settings=[93,1,0,3,100];changed.fx=[12,30,40,50,104,0,0];
p.command(['load',changed]);assert.deepEqual(save(),{...changed,params:changed.params.map(Math.fround)});
const output=[[new Float32Array(128),new Float32Array(128)]];let peak=0;
for(let b=0;b<4000;b++){assert(p.process([],output));for(const channel of output[0])for(const v of channel){assert(Number.isFinite(v)&&Math.abs(v)<=.75);peak=Math.max(peak,Math.abs(v));}}
assert(peak>.01);p.command(['button',10,1,0]);p.command(['button',10,0,0]);assert.equal(messages.at(-1).state.knobLabels[0],'DISTORTION');
p.command(['button',9,1,0]);p.command(['button',9,0,0]);p.command(['button',15,1,0]);p.command(['button',15,0,0]);assert.equal(messages.at(-1).state.knobLabels[0],'WIDTH');
p.command(['button',0,1,0]);p.command(['button',3,1,0]);p.command(['button',3,0,0]);const first=save();p.command(['button',3,1,0]);p.command(['button',3,0,0]);assert.notDeepEqual(save().params,first.params);
const legacy={...initial,version:1,settings:initial.settings.slice(0,4)};delete legacy.fx;p.command(['load',legacy]);assert.deepEqual(save().fx,[0,0,0,0,104,0,0]);assert.equal(save().settings[4],127);
const preserved=save();p.command(['load',{...preserved,fx:[999,0,0,0,104,0,0]}]);assert.equal(messages.at(-1).type,'error');assert.deepEqual(save(),preserved);
console.log('WASM worklet: audio, bank navigation, validated project round-trip, rejected import preservation and repeated randomization passed');


const {checkPatchStorage}=await import('./patch_worklet_check.mjs');
checkPatchStorage(p,messages);
