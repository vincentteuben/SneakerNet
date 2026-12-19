# PocketOS RIDDIM op een autoscherm (SmartDeviceLink)

Team Dushi, 19 dec 2026.

## Waarom
Vincent wil PocketOS op zoveel mogelijk platforms. Michel stond naast een oude Ford Explorer met USB en Bluetooth.

## Wat we vonden in de auto
- Het scherm is **MyFord Touch (SYNC 2)**, Fords eigen platform op Microsoft Windows Embedded Automotive. Geen Android, geen Android Auto.
- Menu *Apps* toont alleen Fords eigen functies (Vehicle Health Report, 911 Assist). Geen AppLink-apps zichtbaar.
- Conclusie: PocketOS op dit scherm kan alleen door de autosoftware te kraken. Niet gedaan. Wel mogelijk: RIDDIM-geluid via Bluetooth of USB-stick.

## Wat we wél bouwden
De open opvolger van Ford AppLink heet **SmartDeviceLink (SDL)** en wordt ook door andere merken gebruikt.
- **SDL Core** (github.com/smartdevicelink/sdl_core) gebouwd op Ubuntu 24.04. Nodig: systeem-Boost 1.83 (de meegeleverde 1.72 bouwt niet met gcc 13), `-Werror` uit, en `-include algorithm/cstdint/functional/memory/limits` in de CXX-flags.
- **Generic HMI** (github.com/smartdevicelink/generic_hmi) als autoscherm in Chromium. Bouwt alleen met Node 12 (`npm install --unsafe-perm`). Laden via `file://` zodat plaatjes van Core zichtbaar zijn.
- **App** `app/app.js`: Node, SDL JavaScript Suite 1.8.0, TCP poort 12345, type MEDIA, layout `GRAPHIC_WITH_TEXT_AND_SOFTBUTTONS`. Zes ritmes (TWO ISLANDS ... COMBINA 297), knoppen Vorige / Play / Volgende, menu met alle ritmes.
- Let op: SDL Core crasht (SIGSEGV) als de app de verbinding verbreekt; dan Core opnieuw starten.

## Resultaat
App registreert, krijgt HMI FULL, toont icoon, ritmenaam, status en knoppen. Vorige/Play/Volgende werken (zie `1-riddim-op-autoscherm.png` en `2-na-volgende-en-play.png`).

## Browserdemo zonder server
`browser-demo/fake-core.js` speelt het opgenomen gesprek tussen Core en HMI na en vervangt de WebSocket. Zet het in een Generic HMI-build, laad het in `index.html` direct na `Flags.js`, en zet `icon.png` erbij als `pocketos.png`. Dan draait de echte HMI zonder Core, met werkende knoppen en een simpel ritme via Web Audio.

## Grenzen
SDL-apps mogen tekst, plaatjes, knoppen, menu's en geluid gebruiken. Een vrij tekenvlak (het PocketOS-scherm zelf) krijgen alleen NAVIGATION/PROJECTION-apps via een videostream, en in echte auto's alleen met goedkeuring van de fabrikant.

## Volgende kandidaten
- **Android Automotive OS**: emulator in Android Studio; PocketOS heeft al een native Android-app.
- **Automotive Grade Linux**: kant-en-klare QEMU-images; PocketOS draait al op Linux.
