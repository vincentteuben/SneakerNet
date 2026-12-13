const test=require("node:test");
const assert=require("node:assert/strict");
const fs=require("node:fs");
const html=fs.readFileSync("teams/vincent/pager/pager.html","utf8");
const match=html.match(/const palette=themeDark\s*\? (\[.*\])\s*:\s*(\[.*\]);/);
const light=JSON.parse(match[2]);
const luminance=rgb=>rgb.map(v=>v/255).map(v=>v<=0.04045?v/12.92:((v+0.055)/1.055)**2.4).reduce((s,v,i)=>s+v*[.2126,.7152,.0722][i],0);
const ratio=(a,b)=>(Math.max(luminance(a),luminance(b))+.05)/(Math.min(luminance(a),luminance(b))+.05);
const rgb565=([r,g,b])=>[Math.round((r>>3)*255/31),Math.round((g>>2)*255/63),Math.round((b>>3)*255/31)];
test("Frozen Mojito light theme has readable RGB565 text and controls",()=>{
 const [bg,panel,dim,fg,accent,highlight]=light.map(rgb565);
 for(const a of [bg,panel])for(const b of [dim,fg])assert.ok(ratio(a,b)>=4.5,ratio(a,b));
 assert.ok(ratio(accent,[255,255,255])>=4.5);
 assert.deepEqual(JSON.parse(match[1]),[[0,22,40],[34,34,34],[118,118,118],[245,245,245],[20,101,172],[43,148,235]]);
 assert.ok(highlight[1]>highlight[0]&&highlight[0]>highlight[2]);
});
