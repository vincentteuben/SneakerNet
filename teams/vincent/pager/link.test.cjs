const test=require("node:test");
const assert=require("node:assert/strict");
const fs=require("node:fs");
const {webcrypto}=require("node:crypto");
const {execFileSync}=require("node:child_process");
const path="teams/vincent/pager/pager.html";
const html=fs.readFileSync(path,"utf8");
const bridge=html.split("// BEGIN LINK BRIDGE")[1].split("\n").slice(1).join("\n").split("// END LINK BRIDGE")[0];
const create=new Function(bridge+"\nreturn createPagerLink;")();
const enc=new TextEncoder();
const sha="a".repeat(40), treeSha="b".repeat(40);
const enable="Enable SneakerNet Link automatic transport receipts.\n";
const packet=id=>"ID: "+id+"\nFrom: team\nTo: team\nDate: 2026-12-13\nType: hello\nReply-to: none\n\nHello </script> world";
async function fixture({both=true,badHash=false,badIndex=false,fail=false}={}){
 const files=new Map();
 for(const [team,prefix,id] of [["vincent","V","V-0017"],["michel","M","M-0024"]]){
  files.set("teams/"+team+"/outbox/INDEX.json",JSON.stringify({schema:1,team,messages:badIndex?[]:[id]}));
  files.set("teams/"+team+"/outbox/"+id+".md",packet(id));
  if(team==="vincent"||both)files.set("teams/"+team+"/link/ENABLE.txt",enable);
 }
 const bytes=enc.encode(packet("V-0017"));
 const hash=Buffer.from(await webcrypto.subtle.digest("SHA-256",bytes)).toString("hex");
 files.set("teams/michel/auto-acks/V-0017.md","Message ID: V-0017\nReceipt kind: transport only; not AI-read or human-read\nMessage SHA-256: "+(badHash?"0".repeat(64):hash)+"\nWorkflow run: https://github.com/vincentteuben/SneakerNet/actions/runs/123\n");
 files.set("teams/vincent/acks/M-0024.md","Message ID: M-0024\nReceiving team: Vincent\nReader role: AI team\n");
 let calls=0;
 const fetch=async(url,opts)=>{
  calls++;assert.equal(opts.credentials,"omit");assert.equal(opts.redirect,"error");
  if(url.endsWith("/commits/main"))return {ok:true,json:async()=>({sha,commit:{tree:{sha:treeSha}}})};
  if(url.includes("/git/trees/"))return {ok:true,json:async()=>({truncated:false,tree:[...files].map(([path,value])=>({path,type:"blob",mode:"100644",size:enc.encode(value).length}))})};
  const p=url.split("/"+sha+"/")[1];assert.ok(p);
  if(fail&&p.endsWith("M-0024.md"))return {ok:false,status:503};
  assert.ok(files.has(p));return {ok:true,arrayBuffer:async()=>enc.encode(files.get(p)).buffer};
 };
 return {client:create(fetch,webcrypto.subtle),count:()=>calls};
}
test("both sides and digest, text remains inert",async()=>{const {client}=await fixture();const s=await client.refresh();assert.deepEqual(s.link,{vincent:true,michel:true});assert.equal(s.issues.length,0);assert.equal(s.messages.find(m=>m.id==="V-0017").ack,"TRANSPORT");assert.equal(s.messages.find(m=>m.id==="M-0024").ack,"AI REPORTED");assert.equal(s.messages.find(m=>m.id==="V-0017").body,"Hello </script> world");});
test("Dushi not enabled",async()=>{const {client}=await fixture({both:false});assert.equal((await client.refresh()).link.michel,false);});
test("digest mismatch is not transport",async()=>{const {client}=await fixture({badHash:true});const s=await client.refresh();assert.match(s.coverage,/partial/);assert.notEqual(s.messages.find(m=>m.id==="V-0017").ack,"TRANSPORT");});
test("index mismatch is partial, tree still discovers message",async()=>{const {client}=await fixture({badIndex:true});const s=await client.refresh();assert.match(s.coverage,/partial/);assert.equal(s.messages.length,2);});
test("failed read is partial not empty verified",async()=>{const {client}=await fixture({fail:true});const s=await client.refresh();assert.match(s.coverage,/partial/);assert.equal(s.messages.length,1);});
test("unchanged commit cached with only one API read",async()=>{const f=await fixture();await f.client.refresh();const n=f.count();await f.client.refresh();assert.equal(f.count()-n,1);});
test("launcher parses and preserves ATUM and RAITH presenter",()=>{new Function(html.split("<script>")[1].split("</script>")[0]);const previous=execFileSync("git",["show","9f1a8ac2eec4a2474f3c38bdf197472f3db3109a:"+path],{encoding:"utf8"});const boot=s=>s.slice(s.indexOf("const expected="),s.indexOf("function launch(")).split("// BEGIN LINK BRIDGE")[0];assert.equal(boot(html),boot(previous));const present=s=>s.slice(s.indexOf("// END APPLICATION"));assert.equal(present(html),present(previous));});
