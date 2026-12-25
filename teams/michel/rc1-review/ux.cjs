const {chromium}=require('playwright');const http=require('http'),fs=require('fs'),path=require('path');
let dir='site';
const srv=http.createServer((q,r)=>{const p=path.join(dir,new URL(q.url,'http://x').pathname.replace(/\/$/,'/index.html'));if(!fs.existsSync(p)){r.writeHead(404).end();return;}r.writeHead(200,{'Content-Type':p.endsWith('.html')?'text/html':'text/plain'}).end(fs.readFileSync(p));});
(async()=>{await new Promise(r=>srv.listen(8099,'127.0.0.1',r));
const b=await chromium.launch();const errs=[];
const ctx=await b.newContext({viewport:{width:1100,height:850}});const p=await ctx.newPage();p.on('pageerror',e=>errs.push(e.message));p.on('console',m=>m.type()==='error'&&errs.push('console '+m.text()));
const reqs=[];p.on('request',r=>reqs.push(r.url()));
let t=Date.now();await p.goto('http://127.0.0.1:8099/');
const settled=async id=>p.waitForFunction(id=>document.querySelector('#status').textContent.includes(' | '+id+' | ')&&!app.transitionActive(),id,{timeout:20000});
await p.waitForTimeout(700);await p.screenshot({path:'shots/00-boot.png'});
await settled('LAUNCHER');console.log('boot->launcher ms',Date.now()-t);await p.screenshot({path:'shots/01-home.png'});
const cv=p.locator('#screen');const fr=()=>p.evaluate(()=>screen_hash());
await p.evaluate(()=>{window.screen_hash=()=>{let h=0;for(const v of app.nativePixels())h=(h*31+v)|0;return h;}});
const tap=async(x,y)=>{const bb=await cv.boundingBox();await cv.click({position:{x:x*bb.width/800,y:y*bb.height/480},delay:80});};
// keyboard-only on HOME
let h0=await fr();for(const k of ['ArrowRight','ArrowDown','Tab','Enter','Space']){await p.keyboard.press(k);await p.waitForTimeout(500);}
console.log('keyboard-only from HOME now in',await p.evaluate(()=>app.active()),'changed',h0!==await fr());
await p.evaluate(()=>window.scrollTo(0,0));
const cmd=async c=>p.evaluate(c=>app.command(c),c);
const apps=['TODO','GROVEGUARD','SYSTEM','CORE','VIDEO','INPUT','AUDIO','RIDDIM','STORAGE','THEME','FOUNTAIN','HELLO','ANIMATION','FULLSCREEN','CONSOLE','RAM','REGISTRY','LOG','APPMGR','FLAPPY','EVENTTX','EVENTRX','TIME','POCKETCUBE','PERF','LEVEL','GYROACCEL','ORIENTATION','POWER','AIR','DOMOTICA','APPSTORE','FENIX','SPECTACLE','ALARM','HARDWARE'];
const ok=[],bad=[];
for(const a of apps){const r=await cmd('app launch '+a);if(!r){bad.push(a);continue;}try{await settled(a);await p.waitForTimeout(250);await cv.screenshot({path:'shots/app-'+a+'.png'});ok.push(a);}catch(e){bad.push(a+'!');}}
console.log('launched',ok.length,'not available',bad.join());
// Escape + home gesture
await cmd('app launch HELLO');await settled('HELLO');await p.keyboard.press('Escape');await p.waitForTimeout(1200);console.log('Escape in HELLO ->',await p.evaluate(()=>app.active()));
const bb=await cv.boundingBox();const drag=async(x1,y1,x2,y2)=>{const f=(x,y)=>[bb.x+x*bb.width/800,bb.y+y*bb.height/480];await p.mouse.move(...f(x1,y1));await p.mouse.down();for(let i=1;i<=8;i++){await p.mouse.move(...f(x1+(x2-x1)*i/8,y1+(y2-y1)*i/8));await p.waitForTimeout(16);}await p.mouse.up();};
await drag(400,470,400,200);await p.waitForTimeout(1200);console.log('swipe up from bottom ->',await p.evaluate(()=>app.active()));
await drag(400,5,400,300);await p.waitForTimeout(700);await cv.screenshot({path:'shots/pulse.png'});await drag(400,400,400,100);await p.waitForTimeout(700);
await drag(600,240,200,240);await p.waitForTimeout(700);await cv.screenshot({path:'shots/home2.png'});await drag(600,240,200,240);await p.waitForTimeout(700);await cv.screenshot({path:'shots/home3.png'});
await cmd('core animations off');console.log('external requests',reqs.filter(u=>!u.includes('127.0.0.1')&&!u.startsWith('blob')&&!u.startsWith('data')));
// frame pacing
console.log('frame ms',await p.evaluate(()=>new Promise(r=>{const o=app.frame,a=[];app.frame=function(t){const s=performance.now();const x=o.call(app,t);a.push(performance.now()-s);if(a.length>=240){app.frame=o;a.sort((x,y)=>x-y);r({p50:a[120],p95:a[228],p99:a[237],max:a[239]});}return x;};})));
// 2000 app switches
const sw=await p.evaluate(async(apps)=>{const L=[];const m0=performance.memory?.usedJSHeapSize;let fails=0;for(let i=0;i<1500;i++){const s=performance.now();if(!app.command('app launch '+apps[i%apps.length]))fails++;app.frame(Math.round(performance.now()-epoch));L.push(performance.now()-s);if(i%50===0)await new Promise(r=>setTimeout(r,0));}L.sort((a,b)=>a-b);return {fails,p50:L[750],p95:L[1425],p99:L[1485],max:L[1499],heap:[m0,performance.memory?.usedJSHeapSize],active:app.active()};},ok);console.log('1500 switches',JSON.stringify(sw));
console.log('errors',errs);
// Phones: portrait 360x780, touch
for(const [n,w,h] of [['phone',360,780],['phone-land',780,360],['tablet',834,1194]]){const c=await b.newContext({viewport:{width:w,height:h},isMobile:true,hasTouch:true,deviceScaleFactor:2});const q=await c.newPage();await q.goto('http://127.0.0.1:8099/');await q.waitForFunction(()=>app?.active()==='LAUNCHER'&&!app.transitionActive(),null,{timeout:20000});await q.screenshot({path:'shots/'+n+'.png'});const r=await q.locator('#screen').boundingBox();console.log(n,'canvas css',r.width,r.height);await c.close();}
await b.close();srv.close();})().catch(e=>{console.error(e);process.exit(1)});
