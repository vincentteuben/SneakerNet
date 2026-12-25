const {chromium}=require('playwright');const http=require('http'),fs=require('fs'),path=require('path');
let dir='siteold';
const srv=http.createServer((q,r)=>{const p=path.join(dir,new URL(q.url,'http://x').pathname.replace(/\/$/,'/index.html'));if(!fs.existsSync(p)){r.writeHead(404).end();return;}r.writeHead(200,{'Content-Type':'text/html'}).end(fs.readFileSync(p));});
(async()=>{await new Promise(r=>srv.listen(8097,'127.0.0.1',r));const b=await chromium.launch();
const c=await b.newContext({viewport:{width:1100,height:850}});const p=await c.newPage();
const go=async(d,pg=p)=>{dir=d;await pg.goto('http://127.0.0.1:8097/');await pg.waitForFunction(()=>app?.active()==='LAUNCHER'&&(!app.transitionActive||!app.transitionActive()),null,{timeout:20000});await pg.waitForTimeout(400);};
const cv=p.locator('#screen');const shot=n=>cv.screenshot({path:'shots/'+n+'.png'});
const tap=async(x,y)=>{const bb=await cv.boundingBox();await cv.click({position:{x:x*bb.width/800,y:y*bb.height/480},delay:100});await p.waitForTimeout(350);};
const launch=async a=>{await p.evaluate(a=>app.command('app launch '+a),a);await p.waitForTimeout(1300);};
const add=async()=>{await tap(400,440);await tap(46,190);await tap(128,190);await tap(210,190);await tap(735,440);await p.waitForTimeout(400);};
await go('siteold');await launch('TODO');await add();await shot('u1-old');
await go('site');await launch('TODO');await shot('u2-new');await add();await shot('u3-new-added');
await go('siteold');await launch('TODO');await shot('u4-rollback');await add();await go('site');await launch('TODO');await shot('u5-forward-again');
// storage blocked: many screenshots over time, does anything ever warn?
const g=await p.evaluate(()=>JSON.stringify(localStorage));
await p.evaluate(()=>{const k=Object.keys(localStorage).find(k=>/todo/.test(k));const s=localStorage.getItem(k);localStorage.setItem(k,s.slice(0,60)+(s[60]==='A'?'B':'A')+s.slice(61));});
await go('site');await p.evaluate(()=>app.command('app launch TODO'));for(let i=0;i<8;i++){await p.waitForTimeout(400);if(i%2)await shot('w'+i);}
await tap(400,440);await tap(46,190);await tap(735,440);for(let i=0;i<6;i++){await shot('x'+i);await p.waitForTimeout(1000);}
await p.evaluate(()=>app.command('log tail 10'));await p.evaluate(()=>app.command('app launch CONSOLE'));await p.waitForTimeout(1200);await shot('log');
// phone landscape: can the user reach the bottom edge?
const c2=await b.newContext({viewport:{width:780,height:360},isMobile:true,hasTouch:true,deviceScaleFactor:2});const q=await c2.newPage();await go('site',q);const r=await q.locator('#screen').boundingBox();console.log('landscape phone: canvas y',r.y,'height',r.height,'viewport 360, bottom 10% band starts at',r.y+.9*r.height,'side margin',r.x);
// touch size and contrast at 360 wide
const c3=await b.newContext({viewport:{width:360,height:780},isMobile:true,hasTouch:true,deviceScaleFactor:3});const z=await c3.newPage();await go('site',z);const s=await z.locator('#screen').boundingBox();console.log('portrait scale',s.width/800,'label 12px ->',12*s.width/800,'tile 95 ->',95*s.width/800);
await b.close();srv.close();})().catch(e=>{console.error(e);process.exit(1)});
