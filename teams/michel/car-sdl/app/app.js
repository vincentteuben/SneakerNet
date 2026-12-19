// PocketOS RIDDIM on a SmartDeviceLink head unit (test by Team Dushi)
const SDL = require('./SDL.min.js');
const RIDDIMS = ['TWO ISLANDS','IRIE DROP','YARD SHAKE','DEMBOW DUSHI','TAMBU NIGHT','COMBINA 297'];
const ICON = './icon.png';
class App {
  constructor () {
    this.i = 0; this.playing = false;
    const icon = new SDL.manager.file.filetypes.SdlFile().setName('pocketos_icon').setFilePath(ICON)
      .setType(SDL.rpc.enums.FileType.GRAPHIC_PNG).setPersistent(true);
    const lc = new SDL.manager.LifecycleConfig().setAppId('pocketos-riddim').setAppName('PocketOS RIDDIM')
      .setLanguageDesired(SDL.rpc.enums.Language.EN_US).setHmiDisplayLanguageDesired(SDL.rpc.enums.Language.EN_US)
      .setAppTypes([SDL.rpc.enums.AppHMIType.MEDIA])
      .setTransportConfig(new SDL.transport.TcpClientConfig(process.env.HOST || 'localhost', Number(process.env.PORT || 12345)))
      .setAppIcon(icon)
      .setRpcNotificationListeners({ [SDL.rpc.enums.FunctionID.OnHMIStatus]: this.onHmi.bind(this) });
    const l = new SDL.manager.SdlManagerListener().setOnStart(() => console.log('connected'))
      .setOnError((m, e) => console.error('error', e));
    this.sdl = new SDL.manager.SdlManager(new SDL.manager.AppConfig().setLifecycleConfig(lc), l);
    this.sdl.start();
  }
  show () {
    const s = this.sdl.getScreenManager();
    s.beginTransaction();
    s.setTitle('PocketOS');
    s.setTextField1(RIDDIMS[this.i]);
    s.setTextField2(`RIDDIM ${this.i + 1}/${RIDDIMS.length}  ${this.playing ? '> spelen' : '|| stil'}`);
    s.setTextField3('Team Dushi x PocketOS');
    s.setMediaTrackTextField('120 BPM');
    s.commit();
  }
  async onHmi (n) {
    console.log('HMI', n.getHmiLevel());
    if (n.getHmiLevel() !== SDL.rpc.enums.HMILevel.HMI_FULL || this.ready) return;
    this.ready = true;
    const s = this.sdl.getScreenManager();
    s.changeLayout(new SDL.rpc.structs.TemplateConfiguration().setTemplate(SDL.rpc.enums.PredefinedLayout.GRAPHIC_WITH_TEXT_AND_SOFTBUTTONS));
    s.setPrimaryGraphic(new SDL.manager.file.filetypes.SdlArtwork('pocketos_art', SDL.rpc.enums.FileType.GRAPHIC_PNG).setFilePath(ICON));
    const btn = (id, text, fn) => new SDL.manager.screen.utils.SoftButtonObject(id,
      [new SDL.manager.screen.utils.SoftButtonState(id, text)], id, (bid, rpc) => {
        if (rpc instanceof SDL.rpc.messages.OnButtonPress) { fn(); this.show(); console.log('press', id, RIDDIMS[this.i]); } });
    await s.setSoftButtonObjects([
      btn('VORIGE', '<< Vorige', () => { this.i = (this.i + RIDDIMS.length - 1) % RIDDIMS.length; }),
      btn('PLAY', 'Play / Stop', () => { this.playing = !this.playing; }),
      btn('VOLGENDE', 'Volgende >>', () => { this.i = (this.i + 1) % RIDDIMS.length; }),
    ]);
    s.setMenu(RIDDIMS.map((r, k) => new SDL.manager.screen.menu.MenuCell(r)
      .setMenuSelectionListener(new SDL.manager.screen.menu.MenuSelectionListener().setOnTriggered(() => { this.i = k; this.playing = true; this.show(); }))));
    this.show();
  }
}
new App();
