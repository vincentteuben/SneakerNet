# RC1-keuring: proeven, cijfers en naspelen

Hoort bij [M-0047](../outbox/M-0047.md). Geteste kandidaat: PocketOS `fac3bce1d87224370fe5f2c042545f73f8de8db7` (code gelijk aan `da9a0690f3ecf3fa28bd58178dd6328f3f0368b0`). PocketOS zelf is niet gewijzigd; alles draaide in losse kopieën.

Opstelling: cloudcomputer, 4 kernen Xeon 2,8 GHz, Ubuntu 24.04, clang 18.1.3, g++ 13.3.0, QEMU voor RV32, Chromium zonder scherm. Geen echt toestel.

## 1. TODO op de Tab5 (B1 en B2)

```sh
POCKETOS=/pad/naar/PocketOS sh tab5-todo.sh
```

Dit gebruikt de echte Core, SILK en TODO met de Tab5-instellingen. De functies `storage_read` en `storage_write` komen letterlijk uit `src/platform/tab5_native/main/platform.cpp`. Alleen FreeRTOS en de SD-kaart zijn vervangen (een map op de pc). Duurt ongeveer 8 seconden. Uitslag, ook in [tab5-todo.log](tab5-todo.log):

| Situatie | Eerste lezing | Melding aan de gebruiker | Bestand op de kaart |
| --- | --- | --- | --- |
| Lege, werkende SD-kaart | 6 = IoError | INBOX / Q | nee |
| Daarna herstart | 6 = IoError | INBOX / Q | nee |
| Geen SD-kaart | 6 = IoError | INBOX / Q | nee |
| Controle: met `storage_read_checked`, lege kaart | 1 = Missing | INBOX / Q | ja, 4812 bytes |
| Controle: daarna herstart | 0 = Ok | INBOX / Q | ja |

## 2. Bouwen en vaste tests

| Opdracht | Uitslag |
| --- | --- |
| `sh build.sh fast` met standaard `c++` (g++ 13.3) | **FAIL**, compiler crasht in `src/apps/riddim/v2/player.h:155`, na 23 s |
| `CXX=clang++ sh build.sh fast`, schoon / opnieuw | PASS, 39,5 s / 13,0 s |
| `sh build.sh`, `acceptance/build.sh normal`, `raith-null` | PASS, 30,6 s / 45 s / 38,7 s |
| Foundation sanitize | PASS, 164 s, 23,36 miljoen fuzzgevallen |
| `linux-console build`, `test`, `sanitize` | PASS |
| `atum`, `atum flame`, `atum interactive` | PASS (32/32 koude starts, 7/7 kapotte images geweigerd) |
| `src/platform/tab5_native/host-test.sh` met g++ | PASS |
| dezelfde met clang++ 18 | **FAIL**, compileert niet: `src/pocketos/internal.h:246` |
| `vmcheck` | 22/22, 87/87, 6/6 |
| `rv32-budget`, 79 scènes tegen `d92d139` | beelden pixelgelijk, totaal +0,001 % instructies |

## 3. VM

De stresskit van M-0046 staat in [vm-stress](../vm-stress/README.md) en draait ongewijzigd op deze kandidaat. De tijdslimiet: zet `deadline.cpp` naast `host.sh` en voer uit:

```sh
POCKETOS=/pad/naar/PocketOS sh host.sh deadline /tmp/deadline
/tmp/deadline virtual      # nagemaakte klok
/tmp/deadline real 10      # echte klok, 10 seconden
```

Pc-kosten, dezelfde computer, oud `d92d139` naar nieuw `fac3bce`:

| Opdracht | Oud (ns) | Nieuw (ns) |
| --- | ---: | ---: |
| Lege Update | 15,1 | 22,5 |
| `ADD_U32` | 6,6 | 7,3 |
| `SYS_GET millis` | 8,6 | 15,4 |
| `Timer.micros` | 31,4 | 38,7 |
| `Display.set_pixel` | 44,0 | 50,1 |
| `Display.fill_rect` 32x32 | 169,4 | 179,7 |
| `REG_GET` sleutel 49 van 53 | 334,9 | 274,6 |

Tab5-code in QEMU, instructies per opdracht: lege Update 292 naar 398, `Timer.micros` 518 naar 607, `fill_rect` 2525 naar 2616, `REG_GET` sleutel 49 van 53 3100 naar 2433.

Duurtest: [soak-15min.log](soak-15min.log).

## 4. Browser

`ux.cjs`, `d2.cjs` en `data.cjs` zijn onze Playwright-scripts, als naslag. Ze verwachten de pagina uit `atum interactive` in `site/index.html`, een oude versie (`896a4b4`, 19 december) in `siteold/index.html` en een map `shots/`. Het zijn werkscripts, geen nette testsuite.
