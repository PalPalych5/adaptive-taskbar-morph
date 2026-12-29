const fs = require('node:fs');
const vm = require('node:vm');
const assert = require('node:assert/strict');
const html = fs.readFileSync(process.argv[2] || require('node:path').join(__dirname, 'showcase-site', 'index.html'), 'utf8');
const script = html.match(/<script>([\s\S]*?)<\/script>/)[1];
function setup(reduce = false, autoplay = false) {
  let time = 0, id = 0;
  const frames = new Map(), timers = new Map(), events = {};
  const elements = {};
  const element = () => ({value:'64', textContent:'', disabled:false, events:{}, addEventListener(n,f){this.events[n]=f;},setAttribute(n,v){this[n]=v;}});
  for (const name of ['#play-toggle','#previous','#next','#restart','#speed','.counter']) elements[name]=element();
  const scenes = Array.from({length:11}, (_,i)=>({offsetTop:i*1100}));
  const media = {matches:reduce,addEventListener(n,f){this.change=f;}};
  const context = {URLSearchParams,Math,String,Number,scrollY:0,innerHeight:1000,
    location:{search:autoplay?'?autoplay=1':''},performance:{now:()=>time},
    matchMedia:()=>media,
    document:{hidden:false,documentElement:{scrollHeight:12100},body:{classList:{add(){},remove(){}}},
      querySelectorAll:()=>scenes,querySelector:n=>elements[n],addEventListener(n,f){events[n]=f;}},
    addEventListener(n,f){events[n]=f;},
    scrollTo(arg,y){context.scrollY=typeof arg==='object'?arg.top:y;},
    requestAnimationFrame(f){frames.set(++id,f);return id;},cancelAnimationFrame(i){frames.delete(i);},
    setTimeout(f,ms){timers.set(++id,{f,at:time+ms});return id;},clearTimeout(i){timers.delete(i);},
    IntersectionObserver:class{observe(){}}
  };
  vm.runInNewContext(script,context);
  return {context,elements,media,events,frames,
    click(id){elements[id].events.click();},
    step(ms=1000/60){time+=ms;for(const [i,t] of [...timers])if(t.at<=time){timers.delete(i);t.f();}const batch=[...frames];frames.clear();for(const [,f] of batch)f(time);},
    run(n){for(let i=0;i<n;i++)this.step();}
  };
}
const s=setup();
s.click('#play-toggle');s.run(121);
assert(s.context.scrollY>100,'Autoplay must move immediately, without a scene hold');
let previous=s.context.scrollY;
for(let i=0;i<1300;i++){
 s.step();const delta=s.context.scrollY-previous;
 assert(delta>0 && delta<2,`Continuous movement must cross scene boundaries without stops or jumps: ${delta}`);
 previous=s.context.scrollY;
}
s.click('#play-toggle');const paused=s.context.scrollY;s.run(120);
assert.equal(s.context.scrollY,paused,'Pause must freeze the exact position');
s.click('#play-toggle');s.run(61);assert(Math.abs(s.context.scrollY-paused-64)<.01,'Resume must continue at 64 px/s');
s.elements['#speed'].value='110';previous=s.context.scrollY;s.run(60);
assert(Math.abs(s.context.scrollY-previous-110)<.01,'Speed change must preserve position and apply new speed');
previous=s.context.scrollY;s.step(5000);assert(s.context.scrollY-previous<=5.51,'Long frame must not cause a large jump');
s.events.wheel();previous=s.context.scrollY;s.run(60);assert.equal(s.context.scrollY,previous,'Wheel must release autoplay');
s.click('#next');previous=s.context.scrollY;s.step();assert.equal(s.context.scrollY,previous,'Manual navigation must not jump on first frame');
s.run(200);assert.equal(s.context.scrollY,2200,'Next must reach next scene');
s.click('#restart');s.run(200);assert.equal(s.context.scrollY,0,'Restart must reach top');
s.context.scrollY=11099;s.click('#play-toggle');s.run(10);assert.equal(s.context.scrollY,11100);
s.click('#play-toggle');s.run(30);assert.equal(s.context.scrollY,11100,'Play at end must not wrap');
const reduced=setup(true,true);reduced.run(400);assert.equal(reduced.context.scrollY,0,'Reduced motion must disable autoplay');
reduced.click('#next');assert.equal(reduced.context.scrollY,1100,'Reduced-motion manual navigation must work');
const hidden=setup(false,true);hidden.run(30);hidden.context.document.hidden=true;hidden.events.visibilitychange();previous=hidden.context.scrollY;hidden.run(100);assert.equal(hidden.context.scrollY,previous,'Hidden document must pause');
const dragged=setup(false,true);dragged.run(60);dragged.context.scrollY=3000;dragged.events.scroll();dragged.run(60);assert.equal(dragged.context.scrollY,3000,'Scrollbar drag must release animation ownership');
for (const fps of [30,60,120]) { const rate=setup(false,true); rate.step(1000/fps); for(let i=0;i<fps*5;i++)rate.step(1000/fps); assert(Math.abs(rate.context.scrollY-320)<.01,'Speed must be frame-rate independent'); }
assert(!/scroll-snap-type|scroll-behavior:smooth/.test(html),'CSS must not compete with the animation loop');
console.log('PASS: actual page script; continuous motion, boundaries, pause/resume, speed, long frames, manual navigation, end, reduced motion, visibility, CSS ownership');
