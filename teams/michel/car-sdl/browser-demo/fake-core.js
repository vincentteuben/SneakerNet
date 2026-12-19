// Team Dushi: speelt SDL Core na in de browser, zodat de echte Generic HMI (autoscherm)
// zonder server werkt. Opgenomen gesprek met de echte SDL Core + PocketOS RIDDIM-app, 19 dec 2026.
(function () {
  var REC = {"seg": {"boot": [{"id": 1, "jsonrpc": "2.0", "method": "BasicCommunication.UpdateDeviceList", "params": {"deviceList": [{"id": "b9ba6320e4a7c6fe6559da512918354dc56a5897771db53580d899e4865edd28", "isSDLAllowed": true, "name": "Web Engine", "transportType": "WEBENGINE_WEBSOCKET"}]}}, {"id": 2, "jsonrpc": "2.0", "method": "BasicCommunication.GetSystemInfo"}, {"id": 3, "jsonrpc": "2.0", "method": "Navigation.IsReady"}, {"id": 4, "jsonrpc": "2.0", "method": "BasicCommunication.MixingAudioSupported"}, {"jsonrpc": "2.0", "method": "SDL.OnStatusUpdate", "params": {"status": "UPDATE_NEEDED"}}, {"id": 5, "jsonrpc": "2.0", "method": "BasicCommunication.PolicyUpdate", "params": {"file": "/tmp/fs/mp/images/ivsu_cache/sdl_snapshot.json", "retry": [1, 5, 25, 125, 625], "timeout": 60}}, {"id": 6, "jsonrpc": "2.0", "method": "VehicleInfo.IsReady"}, {"id": 7, "jsonrpc": "2.0", "method": "VR.IsReady"}, {"id": 8, "jsonrpc": "2.0", "method": "TTS.IsReady"}, {"id": 9, "jsonrpc": "2.0", "method": "UI.IsReady"}, {"jsonrpc": "2.0", "method": "SDL.OnStatusUpdate", "params": {"status": "UPDATING"}}, {"id": 11, "jsonrpc": "2.0", "method": "VehicleInfo.GetVehicleData", "params": {"vin": true}}], "reg": [{"id": 12, "jsonrpc": "2.0", "method": "BasicCommunication.UpdateDeviceList", "params": {"deviceList": [{"id": "b9ba6320e4a7c6fe6559da512918354dc56a5897771db53580d899e4865edd28", "isSDLAllowed": true, "name": "Web Engine", "transportType": "WEBENGINE_WEBSOCKET"}, {"id": "c17d9e6f098bf334afc8862a6cb543a48d85f885d38788b2a818662b239aa6c6", "isSDLAllowed": true, "name": "Telefoon (demo)", "transportType": "WIFI"}]}}, {"jsonrpc": "2.0", "method": "BasicCommunication.OnAppRegistered", "params": {"application": {"appID": 1329228099, "appName": "PocketOS RIDDIM", "appType": ["MEDIA"], "deviceInfo": {"id": "c17d9e6f098bf334afc8862a6cb543a48d85f885d38788b2a818662b239aa6c6", "isSDLAllowed": true, "name": "Telefoon (demo)", "transportType": "WIFI"}, "hmiDisplayLanguageDesired": "EN-US", "icon": "pocketos.png", "isCloudApplication": false, "isMediaApplication": true, "policyAppID": "pocketos-riddim", "requestSubType": [], "requestType": []}, "priority": "NONE"}}, {"id": 13, "jsonrpc": "2.0", "method": "Buttons.SubscribeButton", "params": {"appID": 1329228099, "buttonName": "CUSTOM_BUTTON"}}, {"id": 14, "jsonrpc": "2.0", "method": "VR.ChangeRegistration", "params": {"appID": 1329228099, "language": "EN-US"}}, {"id": 15, "jsonrpc": "2.0", "method": "TTS.ChangeRegistration", "params": {"appID": 1329228099, "language": "EN-US"}}, {"id": 16, "jsonrpc": "2.0", "method": "UI.ChangeRegistration", "params": {"appID": 1329228099, "language": "EN-US"}}, {"jsonrpc": "2.0", "method": "SDL.OnStatusUpdate", "params": {"status": "UPDATE_NEEDED"}}, {"id": 17, "jsonrpc": "2.0", "method": "BasicCommunication.UpdateAppList", "params": {"applications": [{"appID": 1329228099, "appName": "PocketOS RIDDIM", "appType": ["MEDIA"], "deviceInfo": {"id": "c17d9e6f098bf334afc8862a6cb543a48d85f885d38788b2a818662b239aa6c6", "isSDLAllowed": true, "name": "Telefoon (demo)", "transportType": "WIFI"}, "hmiDisplayLanguageDesired": "EN-US", "icon": "pocketos.png", "isCloudApplication": false, "isMediaApplication": true, "policyAppID": "pocketos-riddim", "requestSubType": [], "requestType": []}]}}, {"id": 18, "jsonrpc": "2.0", "method": "BasicCommunication.PolicyUpdate", "params": {"file": "/tmp/fs/mp/images/ivsu_cache/sdl_snapshot.json", "retry": [1, 5, 25, 125, 625], "timeout": 60}}, {"jsonrpc": "2.0", "method": "SDL.OnStatusUpdate", "params": {"status": "UPDATING"}}], "click": [{"id": 19, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "showStrings": [{"fieldName": "mainField1", "fieldText": ""}, {"fieldName": "mainField2", "fieldText": ""}, {"fieldName": "mainField3", "fieldText": ""}, {"fieldName": "mainField4", "fieldText": ""}, {"fieldName": "templateTitle", "fieldText": ""}], "templateConfiguration": {"template": "GRAPHIC_WITH_TEXT_AND_SOFTBUTTONS"}}}, {"id": 20, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "showStrings": [{"fieldName": "mainField1", "fieldText": ""}], "softButtons": [{"isHighlighted": false, "softButtonID": 1, "systemAction": "DEFAULT_ACTION", "text": "<< Vorige", "type": "TEXT"}, {"isHighlighted": false, "softButtonID": 2, "systemAction": "DEFAULT_ACTION", "text": "Play / Stop", "type": "TEXT"}, {"isHighlighted": false, "softButtonID": 3, "systemAction": "DEFAULT_ACTION", "text": "Volgende >>", "type": "TEXT"}]}}, {"id": 21, "jsonrpc": "2.0", "method": "UI.SetAppIcon", "params": {"appID": 1329228099, "syncFileName": {"imageType": "DYNAMIC", "value": "pocketos.png"}}}, {"id": 22, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 1, "menuParams": {"menuName": "TWO ISLANDS", "parentID": 0, "position": 0}}}, {"id": 23, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 2, "menuParams": {"menuName": "IRIE DROP", "parentID": 0, "position": 1}}}, {"id": 24, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 3, "menuParams": {"menuName": "YARD SHAKE", "parentID": 0, "position": 2}}}, {"id": 25, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 4, "menuParams": {"menuName": "DEMBOW DUSHI", "parentID": 0, "position": 3}}}, {"id": 26, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 5, "menuParams": {"menuName": "TAMBU NIGHT", "parentID": 0, "position": 4}}}, {"id": 27, "jsonrpc": "2.0", "method": "UI.AddCommand", "params": {"appID": 1329228099, "cmdID": 6, "menuParams": {"menuName": "COMBINA 297", "parentID": 0, "position": 5}}}, {"id": 28, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "showStrings": [{"fieldName": "mainField1", "fieldText": ""}, {"fieldName": "mainField2", "fieldText": ""}, {"fieldName": "mainField3", "fieldText": ""}, {"fieldName": "mainField4", "fieldText": ""}, {"fieldName": "templateTitle", "fieldText": ""}]}}, {"id": 29, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "showStrings": [{"fieldName": "mainField1", "fieldText": "TWO ISLANDS"}], "softButtons": [{"isHighlighted": false, "softButtonID": 1, "systemAction": "DEFAULT_ACTION", "text": "<< Vorige", "type": "TEXT"}, {"isHighlighted": false, "softButtonID": 2, "systemAction": "DEFAULT_ACTION", "text": "Play / Stop", "type": "TEXT"}, {"isHighlighted": false, "softButtonID": 3, "systemAction": "DEFAULT_ACTION", "text": "Volgende >>", "type": "TEXT"}]}}, {"jsonrpc": "2.0", "method": "BasicCommunication.OnPutFile", "params": {"appID": 1329228099, "fileType": "GRAPHIC_PNG", "isSystemFile": false, "length": 1253, "offset": 0, "persistentFile": false, "syncFileName": "pocketos.png"}}, {"id": 30, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "graphic": {"imageType": "DYNAMIC", "value": "pocketos.png"}, "showStrings": []}}, {"id": 31, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "showStrings": [{"fieldName": "mainField1", "fieldText": "TWO ISLANDS"}, {"fieldName": "mainField2", "fieldText": "RIDDIM 1/6  || stil"}, {"fieldName": "mainField3", "fieldText": "Team Dushi x PocketOS"}, {"fieldName": "mainField4", "fieldText": ""}, {"fieldName": "templateTitle", "fieldText": "PocketOS"}]}}, {"jsonrpc": "2.0", "method": "BasicCommunication.OnPutFile", "params": {"appID": 1329228099, "fileType": "GRAPHIC_PNG", "isSystemFile": false, "length": 1253, "offset": 0, "persistentFile": false, "syncFileName": "pocketos.png"}}, {"id": 32, "jsonrpc": "2.0", "method": "UI.Show", "params": {"appID": 1329228099, "graphic": {"imageType": "DYNAMIC", "value": "pocketos.png"}, "showStrings": []}}]}, "resp": {"MB.registerComponent": [{"id": -1, "jsonrpc": "2.0", "result": 1000}, {"id": -1, "jsonrpc": "2.0", "result": 2000}, {"id": -1, "jsonrpc": "2.0", "result": 3000}, {"id": -1, "jsonrpc": "2.0", "result": 4000}, {"id": -1, "jsonrpc": "2.0", "result": 5000}, {"id": -1, "jsonrpc": "2.0", "result": 6000}, {"id": -1, "jsonrpc": "2.0", "result": 7000}, {"id": -1, "jsonrpc": "2.0", "result": 8000}], "MB.subscribeTo": [{"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}, {"id": -1, "jsonrpc": "2.0", "result": "OK"}], "SDL.GetUserFriendlyMessage": [{"id": 5012, "jsonrpc": "2.0", "result": {"code": 0, "messages": [{"line1": "Update Needed", "messageCode": "StatusNeeded", "textBody": "Update Needed"}, {"line1": "Updating...", "messageCode": "StatusPending", "textBody": "Updating..."}, {"line1": "Up-To-Date", "messageCode": "StatusUpToDate", "textBody": "Up-To-Date"}], "method": "SDL.GetUserFriendlyMessage"}}], "SDL.ActivateApp": [{"id": 5013, "jsonrpc": "2.0", "result": {"code": 0, "isAppPermissionsRevoked": false, "isAppRevoked": false, "isPermissionsConsentNeeded": false, "isSDLAllowed": true, "method": "SDL.ActivateApp", "priority": "NONE"}}]}};
  var RIDDIMS = [
    { n: 'TWO ISLANDS', bpm: 96,  k: 'x...x...x...x...', s: '....x.......x...', h: 'x.x.x.x.x.x.x.x.', b: [45, 0, 0, 45, 0, 0, 52, 0, 45, 0, 0, 45, 0, 0, 50, 0] },
    { n: 'IRIE DROP',   bpm: 76,  k: '........x.......', s: '........x.......', h: '..x...x...x...x.', b: [43, 0, 0, 0, 43, 0, 47, 0, 0, 0, 43, 0, 50, 0, 47, 0] },
    { n: 'YARD SHAKE',  bpm: 100, k: 'x..x..x.x..x..x.', s: '....x.......x...', h: 'xxxxxxxxxxxxxxxx', b: [40, 0, 0, 40, 0, 0, 40, 0, 43, 0, 0, 43, 0, 0, 45, 0] },
    { n: 'DEMBOW DUSHI',bpm: 98,  k: 'x...x...x...x...', s: '...x..x....x..x.', h: 'x.x.x.x.x.x.x.x.', b: [41, 0, 0, 41, 0, 0, 41, 0, 44, 0, 0, 44, 0, 0, 46, 0] },
    { n: 'TAMBU NIGHT', bpm: 110, k: 'x..x..x...x..x..', s: '......x.......x.', h: 'x.xx.xx.x.xx.xx.', b: [38, 0, 38, 0, 0, 41, 0, 0, 38, 0, 38, 0, 0, 43, 0, 0] },
    { n: 'COMBINA 297', bpm: 104, k: 'x.....x...x.....', s: '....x.......x...', h: '..x...x...x...x.', b: [45, 0, 48, 0, 52, 0, 48, 0, 45, 0, 48, 0, 53, 0, 52, 0] }
  ];
  var state = { i: 0, playing: false };
  var hmi = null, nextId = 1000, appID = 1329228099;

  // --- geluid (Web Audio), alleen na een druk op een knop ---
  var ac = null, timer = null, step = 0, nextT = 0;
  function tone(t, f, dur, type, vol) { var o = ac.createOscillator(), g = ac.createGain(); o.type = type; o.frequency.setValueAtTime(f, t); g.gain.setValueAtTime(vol, t); g.gain.exponentialRampToValueAtTime(0.001, t + dur); o.connect(g).connect(ac.destination); o.start(t); o.stop(t + dur); }
  function noise(t, dur, vol, hp) { var b = ac.createBuffer(1, ac.sampleRate * dur, ac.sampleRate), d = b.getChannelData(0); for (var j = 0; j < d.length; j++) d[j] = Math.random() * 2 - 1; var s = ac.createBufferSource(), f = ac.createBiquadFilter(), g = ac.createGain(); s.buffer = b; f.type = 'highpass'; f.frequency.value = hp; g.gain.setValueAtTime(vol, t); g.gain.exponentialRampToValueAtTime(0.001, t + dur); s.connect(f).connect(g).connect(ac.destination); s.start(t); }
  function kick(t) { var o = ac.createOscillator(), g = ac.createGain(); o.frequency.setValueAtTime(140, t); o.frequency.exponentialRampToValueAtTime(40, t + 0.15); g.gain.setValueAtTime(0.9, t); g.gain.exponentialRampToValueAtTime(0.001, t + 0.3); o.connect(g).connect(ac.destination); o.start(t); o.stop(t + 0.3); }
  function midi(m) { return 440 * Math.pow(2, (m - 69) / 12); }
  function tick() {
    var r = RIDDIMS[state.i], sp = 60 / r.bpm / 4;
    while (nextT < ac.currentTime + 0.12) {
      var s = step % 16;
      if (r.k[s] === 'x') kick(nextT);
      if (r.s[s] === 'x') noise(nextT, 0.15, 0.35, 1500);
      if (r.h[s] === 'x') noise(nextT, 0.04, 0.12, 7000);
      if (r.b[s]) tone(nextT, midi(r.b[s]), sp * 1.8, 'triangle', 0.35);
      nextT += sp; step++;
    }
  }
  function audio() {
    try {
      if (!ac) ac = new (window.AudioContext || window.webkitAudioContext)();
      if (ac.state === 'suspended') ac.resume();
      clearInterval(timer); timer = null;
      if (state.playing) { step = 0; nextT = ac.currentTime + 0.05; timer = setInterval(tick, 25); }
    } catch (e) { /* geen geluid in deze browser */ }
  }

  // --- nep-Core ---
  function send(o) { if (hmi && hmi.onmessage) hmi.onmessage({ data: JSON.stringify(o) }); }
  function sendSeq(list, gap) { list.forEach(function (m, k) { setTimeout(function () { var c = JSON.parse(JSON.stringify(m)); if (c.id !== undefined) c.id = nextId++; send(c); }, gap * k); }); }
  function show() {
    var r = RIDDIMS[state.i];
    send({ id: nextId++, jsonrpc: '2.0', method: 'UI.Show', params: { appID: appID, showStrings: [
      { fieldName: 'mainField1', fieldText: r.n },
      { fieldName: 'mainField2', fieldText: 'RIDDIM ' + (state.i + 1) + '/' + RIDDIMS.length + '  ' + (state.playing ? '> spelen' : '|| stil') },
      { fieldName: 'mainField3', fieldText: 'Team Dushi x PocketOS' },
      { fieldName: 'mainField4', fieldText: r.bpm + ' BPM' },
      { fieldName: 'templateTitle', fieldText: 'PocketOS' }] } });
  }
  function reply(req) {
    var q = REC.resp[req.method];
    var r = q && q.length ? JSON.parse(JSON.stringify(q.length > 1 ? q.shift() : q[0])) : { jsonrpc: '2.0', result: { code: 0, method: req.method } };
    r.id = req.id; send(r);
  }
  function onHmi(msg) {
    var m = JSON.parse(msg);
    if (m.method && m.id !== undefined) {
      reply(m);
      if (m.method === 'SDL.ActivateApp') { sendSeq(REC.seg.click, 40); setTimeout(show, 40 * REC.seg.click.length + 100); }
      return;
    }
    if (m.method === 'BasicCommunication.OnReady') {
      setTimeout(function () { sendSeq(REC.seg.boot, 30); }, 300);
      setTimeout(function () { sendSeq(REC.seg.reg, 60); }, 1800);
    }
    if (m.method === 'Buttons.OnButtonPress' && m.params && m.params.name === 'CUSTOM_BUTTON') {
      var b = m.params.customButtonID;
      if (b === 1) state.i = (state.i + RIDDIMS.length - 1) % RIDDIMS.length;
      if (b === 2) state.playing = !state.playing;
      if (b === 3) state.i = (state.i + 1) % RIDDIMS.length;
      audio(); show();
    }
    if (m.method === 'UI.OnCommand' && m.params) { state.i = (m.params.cmdID - 1) % RIDDIMS.length; state.playing = true; audio(); show(); }
  }

  var Real = window.WebSocket;
  function Fake(url) {
    var self = this; this.url = url; this.readyState = 0;
    if (/:8087/.test(url)) { hmi = this; setTimeout(function () { self.readyState = 1; if (self.onopen) self.onopen({}); }, 50); }
  }
  Fake.prototype.send = function (d) { if (this === hmi) onHmi(d); };
  Fake.prototype.close = function () { this.readyState = 3; };
  Fake.prototype.addEventListener = function (t, f) { this['on' + t] = f; };
  Fake.CONNECTING = 0; Fake.OPEN = 1; Fake.CLOSING = 2; Fake.CLOSED = 3;
  window.WebSocket = Fake;
  window.__RealWebSocket = Real;
})();
