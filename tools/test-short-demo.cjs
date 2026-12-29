const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
const path=require('node:path');
const source=fs.readFileSync(process.argv[2]||path.join(__dirname,'showcase-site','short-demo.js'),'utf8');
function setup({reduced=false,surface='monitor',fps=60}={}) {
 let now=0,id=0,stopped=0;
 const frames=new Map(),events={},elements={},classes=new Set(),saved=new Map();
 const element=()=>({hidden:false,disabled:false,textContent:'',events:{},addEventListener(n,f){this.events[n]=f;}});
 for(const n of ['#short-panel','#short-status','#short-countdown','#short-preview','#short-record','#short-folder'])elements[n]=element();
 const scenes=['news','video','shop','map','music','chat','dashboard','code','portfolio','documents','calibration'].map(scene=>({dataset:{scene}}));
 const media={matches:reduced,addEventListener(n,f){this.change=f;}};
 const track={events:{},getSettings:()=>({displaySurface:surface,frameRate:fps,width:1920,height:1080}),addEventListener(n,f){this.events[n]=f;},stop(){stopped++;}};
 const stream={getVideoTracks:()=>[track],getTracks:()=>[track]};
 class Recorder {
  static isTypeSupported(){return true;}
  constructor(){this.state='inactive';this.events={};}
  addEventListener(n,f){this.events[n]=f;}
  start(){this.state='recording';}
  stop(){this.state='inactive';this.events.dataavailable({data:new Blob(['video'])});this.events.stop();}
 }
 const context={URLSearchParams,Math,String,Number,Date,JSON,Blob,MediaRecorder:Recorder,
  location:{search:'?demo=short'},scrollY:0,innerHeight:1000,performance:{now:()=>now},
  navigator:{mediaDevices:{getDisplayMedia:async()=>stream}},
  document:{hidden:false,activeElement:{blur(){}},body:{dataset:{},classList:{add(n){classes.add(n);},remove(n){classes.delete(n);}}},
   documentElement:{scrollHeight:3300},querySelectorAll:()=>scenes,querySelector:n=>elements[n],addEventListener(n,f){events[n]=f;}},
  matchMedia:()=>media,addEventListener(n,f){events[n]=f;},scrollTo({top}){context.scrollY=top;},
  requestAnimationFrame(f){frames.set(++id,f);return id;},cancelAnimationFrame(i){frames.delete(i);},
  showDirectoryPicker:async()=>({name:'short-demo',getFileHandle:async(name)=>({createWritable:async()=>({write:async data=>saved.set(name,data),close:async()=>{}})})})};
 context.window=context;
 vm.runInNewContext(source,context);
 return {context,events,elements,classes,scenes,saved,track,stops:()=>stopped,
  click(n){return elements[n].events.click();},
  step(ms=1000/60){now+=ms;const batch=[...frames];frames.clear();batch.forEach(([,f])=>f(now));},
  run(ms){for(let i=0;i<Math.round(ms/(1000/60));i++)this.step();},
  key(code){events.keydown({code,preventDefault(){}});},
  state(){return context.document.body.dataset.demoState;}
 };
}
const flush=()=>new Promise(resolve=>setImmediate(resolve));
(async()=>{
 const s=setup();assert.deepEqual(s.scenes.filter(x=>!x.hidden).map(x=>x.dataset.scene),['news','shop','music']);
 s.click('#short-preview');s.run(2900);assert.equal(s.context.scrollY,0);assert.equal(s.state(),'countdown');
 s.run(1100);assert.equal(s.context.scrollY,0,'Initial frame holds for one second');
 const start=s.context.scrollY;s.run(15000);assert(Math.abs(s.context.scrollY-1150)<2,'Halfway through continuous scroll');
 s.run(15000);s.step(1000/30);assert.equal(s.context.scrollY,2300,'At bottom after 30 seconds, within one frame');assert(s.classes.has('take-running'),'Final frame still hides controls');
 s.run(1050);assert.equal(s.state(),'complete');assert(!s.classes.has('take-running'));
 s.click('#short-preview');assert.equal(s.context.scrollY,0,'Repeat starts from top during countdown');s.key('Escape');assert.equal(s.state(),'cancelled');
 for(const event of ['resize']){const t=setup();t.click('#short-preview');t.events[event]();assert.equal(t.state(),'cancelled',event);}
 const hidden=setup();hidden.click('#short-preview');hidden.context.document.hidden=true;hidden.events.visibilitychange();assert.equal(hidden.state(),'cancelled');
 const reduced=setup({reduced:true});assert(reduced.elements['#short-preview'].disabled);reduced.click('#short-preview');assert.equal(reduced.state(),'ready');
 const gap=setup();gap.click('#short-preview');gap.step(150);assert.equal(gap.state(),'countdown','A brief busy frame must not cancel countdown');
 const busy=setup();await busy.click('#short-folder');await busy.click('#short-record');busy.run(3100);busy.step(180);assert.equal(busy.state(),'recording','Recorder startup delay must not discard a take');busy.run(32000);await flush();await flush();assert.equal(busy.state(),'saved');
 const busyMetadata=JSON.parse([...busy.saved].find(([name])=>name.endsWith('.json'))[1]);assert(busyMetadata.maxAnimationGapMs>=180,'Preserve timing evidence for independent quality review');
 for(const event of ['wheel','touchmove']){const t=setup();t.click('#short-preview');let prevented=false;t.events[event]({preventDefault(){prevented=true;}});assert(prevented);assert.equal(t.state(),'countdown','Incidental scrolling should not discard the take');}
 const capture=setup();await capture.click('#short-folder');await capture.click('#short-record');capture.run(35100);await flush();await flush();
 assert.equal(capture.state(),'saved');assert.equal(capture.saved.size,2);assert.equal(capture.stops(),1);
 const metadata=JSON.parse([...capture.saved].find(([name])=>name.endsWith('.json'))[1]);assert(metadata.measuredDurationSeconds>=32&&metadata.measuredDurationSeconds<32.05);
 for(const options of [{surface:'browser'},{fps:30}]){const bad=setup(options);await bad.click('#short-folder');await bad.click('#short-record');assert.equal(bad.state(),'error');assert.equal(bad.stops(),1);}
 const cancel=setup();await cancel.click('#short-folder');await cancel.click('#short-record');cancel.run(5000);cancel.key('Escape');await flush();assert.equal(cancel.saved.size,0);assert.equal(cancel.stops(),1);
 const resized=setup();await resized.click('#short-folder');await resized.click('#short-record');resized.run(4000);resized.events.resize();await flush();assert(resized.elements['#short-status'].textContent.includes('Window resized'),'Preserve the specific cancellation reason after recorder stop');
 console.log('PASS: short route; 3+1+30+1 timing; repeat; interruption; reduced motion; stalls; recording save/discard; monitor and 60 fps requirements');
})().catch(error=>{console.error(error);process.exitCode=1;});
