const test=require("node:test");
const assert=require("node:assert/strict");
const fs=require("node:fs");
const {execFileSync}=require("node:child_process");
const root="teams/vincent/pager/";
const entry=fs.readFileSync("llms.txt","utf8");
const doc=fs.readFileSync(root+"README.md","utf8");
const advanced=fs.readFileSync(root+"RAITH.md","utf8");
test("default route explicitly forbids app and launcher loading",()=>{
 assert.match(entry,/DEFAULT: TEXT MODE/);
 assert.match(entry,/Do not fetch pager\.html on the default route/);
 assert.match(doc,/Do not load pager\.html/);
 assert.match(doc,/ordinary chat/);
});
test("advanced is opt-in and fails back to text",()=>{
 assert.match(entry,/Only a separate explicit request/);
 assert.match(advanced,/separate, explicit RAITH request/);
 assert.match(advanced,/return to ordinary text mode/);
});
test("ordinary typed actions cover refresh, navigation and confirmed reply",()=>{
 for(const cmd of ["REFRESH RX","INBOX","OUTBOX","OPEN M-0024","NEXT / PREV","REPLY","SEND REPLY","TEXT MODE","HELP"])
  assert.ok(doc.includes("| "+cmd+" |"),cmd);
 assert.match(doc,/user explicitly confirms/);
 assert.match(doc,/no write/);
 assert.match(entry,/same commands must work as typed text/);
});
test("truthful incomplete data and no phantom background",()=>{
 assert.match(doc,/not counts of fully fetched bodies/);
 assert.match(doc,/Never pretend that no data means zero messages/);
 assert.match(doc,/hash not verified/);
 assert.match(doc,/No background polling in text mode/);
 assert.match(doc,/Never write an ACK merely by opening the pager/);
});
test("RAITH launcher differs from original only in the approved light palette",()=>{
 const before=execFileSync("git",["show","7f1cdd69b79f67338b7c384bcad3f1d280a14b43:"+root+"pager.html"]);
 const html=fs.readFileSync(root+"pager.html","utf8");
 const frozen=": [[243,250,250],[183,231,207],[49,84,86],[18,43,47],[23,100,132],[148,194,44]];";
 const original=": [[255,255,255],[225,225,225],[100,100,100],[8,8,8],[20,101,172],[43,148,235]];";
 assert.equal(html.split(frozen).length,2);
 assert.equal(html.replace(frozen,original),before.toString("utf8"));

});
