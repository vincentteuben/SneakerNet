const {chromium}=require('playwright');const http=require('http'),fs=require('fs'),path=require('path');
let dir='siteold';
const srv=http.createServer((q,r)=>{const p=path.join(dir,new URL(q.url,'http://x').pathname.replace(/\/$/,'/index.html'));if(!fs.existsSync(p)){r.writeHead(404).end();return;}r.writeHead(200,{'Content-Type':'text/html'}).end(fs.readFileSync(p));});
(async()=>{await new Promise(r=>srv.listen(8098,'127.0.0.1',r));const b=await chromium.launch();
const c=await b.newContext({viewport:{width:1100,height:850}});const p=await c.newPage();p.on('pageerror',e=>console.log('PAGEERR',e.message));
const go=async(d)=>{dir=d;await p.goto('http://127.0.0.1:8098/');await p.waitForFunction(()=>app?.active()==='LAUNCHER'&&(!app.transitionActive||!app.transitionActive()),null,{timeout:20000});await p.waitForTimeout(400);};
const cv=p.locator('#screen');const shot=n=>cv.screenshot({path:'shots/'+n+'.png'});
const tap=async(x,y)=>{const bb=await cv.boundingBox();await cv.click({position:{x:x*bb.width/800,y:y*bb.height/480},delay:100});await p.waitForTimeout(450);};
const launch=async a=>{await p.evaluate(a=>app.command('app launch '+a),a);await p.waitForTimeout(1300);};
const keys=()=>p.evaluate(()=>Object.fromEntries(Object.entries(localStorage).map(([k,v])=>[k.split(':').pop(),v.length])));
await go('siteold');await launch('TODO');await shot('t-old0');await tap(400,440);await shot('t-old1');await p.keyboard.type('Buy milk');await p.waitForTimeout(500);await p.keyboard.press('Enter');await p.waitForTimeout(600);await shot('t-old2');console.log('old keys',await keys());
await go('site');await launch('TODO');await shot('t-new0');console.log('after upgrade',await keys());
await tap(400,440);await p.keyboard.type('Second task');await p.keyboard.press('Enter');await p.waitForTimeout(700);await shot('t-new1');console.log('new keys',await keys());
// theme persistence
await p.evaluate(()=>{app.command('service set THEME mode dark');});await launch('THEME');await tap(300,120);await shot('dark-theme');await launch('LAUNCHER');await shot('dark-home');await launch('DOMOTICA');await tap(200,130);await p.waitForTimeout(600);await shot('domotica-tap');
await go('site');await shot('home-after-reload');console.log('keys',await keys());
await launch('TODO');await shot('t-new2');
const good=await p.evaluate(()=>JSON.stringify(localStorage));
// rollback
await go('siteold');await launch('TODO');await shot('t-rollback');console.log('rollback keys',await keys());
// corrupt
const corrupt=async(name,f)=>{await p.evaluate(([g,fs])=>{localStorage.clear();for(const[k,v]of Object.entries(JSON.parse(g)))localStorage.setItem(k,v);eval(fs);},[good,f]);const before=await p.evaluate(()=>JSON.stringify(localStorage));await go('site');await launch('TODO');await shot('t-'+name);await tap(400,440);await p.keyboard.type('X');await p.keyboard.press('Enter');await p.waitForTimeout(700);await shot('t-'+name+'-add');console.log(name,'file unchanged after add:',before===await p.evaluate(()=>JSON.stringify(localStorage)));};
const T="const k=Object.keys(localStorage).find(k=>/todo/i.test(k));let s=localStorage.getItem(k);";
await corrupt('trunc',T+"localStorage.setItem(k,s.slice(0,40));");
await corrupt('flip',T+"localStorage.setItem(k,s.slice(0,60)+(s[60]==='A'?'B':'A')+s.slice(61));");
await corrupt('garbage',T+"localStorage.setItem(k,'!!notbase64');");
await corrupt('full',"localStorage.setItem('pocketos.interactive.v1:apps/zz','A'.repeat(349400));");
// localStorage blocked
const c2=await b.newContext();const q=await c2.newPage();await q.addInitScript(()=>{Object.defineProperty(window,'localStorage',{get(){throw new Error('blocked');}});});dir='site';await q.goto('http://127.0.0.1:8098/');await q.waitForFunction(()=>app?.active()==='LAUNCHER',null,{timeout:20000});await q.evaluate(()=>app.command('app launch TODO'));await q.waitForTimeout(1500);await q.locator('#screen').screenshot({path:'shots/t-nostore.png'});
await b.close();srv.close();})().catch(e=>{console.error(e);process.exit(1)});
