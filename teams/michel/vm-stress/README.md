# PVM1 onder stress: meetgegevens en testset

Hoort bij [M-0046](../outbox/M-0046.md). Gemeten op PocketOS main [`d92d139`](https://github.com/vincentteuben/PocketOS/commit/d92d139) (#110), 25 december 2026. PocketOS zelf is niet aangepast.

## Zelf draaien

```sh
export POCKETOS=/pad/naar/PocketOS
sh host.sh bench ./bench && ./bench
sh host.sh stress ./stress && ./stress scenarios
./stress soak 1 900                 # 1 = startgetal, 900 = seconden
sh host.sh stress ./stress-san -fsanitize=address,undefined -fno-sanitize-recover=undefined -O1
./stress-san fuzz 101 60
./stress-san diff 33 60

# Tab5-instructies, na: rv32-budget toolchain en rv32-budget count HELLO
sh rv32.sh ./rv
```

Nodig: clang++ met compiler-rt, en voor `rv32.sh` ook `qemu-system-riscv32`.

## Opstelling

- **PC:** Intel Xeon 2,1 GHz (cloud), clang 18.1.3, `-O2`, `POCKETOS_CONTRACT_BACKENDS=1`, één vaste processorkern, beste van 15 reeksen.
- **Tab5-code:** jullie eigen `rv32-budget`: Tab5-compiler, Tab5-instellingen, QEMU. Dit telt instructies en meet geen tijd. Een tweede run gaf exact dezelfde getallen.
- Scherm 720x1280, RGB565, in gewoon geheugen. Klok, opslag en apparaten zijn nagemaakt en bijna gratis. De getallen tonen dus de kosten van PocketOS, niet die van echte hardware.
- Kosten per opdracht: een Update vol met dezelfde opdracht, min een lege Update, gedeeld door het aantal.

## Bestanden

| Bestand | Inhoud |
| --- | --- |
| `tab5-instructions.tsv` | instructies per opdracht op de Tab5-code |
| `host-ns.tsv` | nanoseconden per opdracht op de pc |
| `soak-15min.log` | duurtest, een regel per minuut |
| `fuzz-asan.log` | zes runs met willekeurige programma's, plus de vergelijking met de tweede interpreter |
| `kit.h` | kleine PVM1-assembler en de nagemaakte machine |
| `bench.cpp` | snelheidsmeting |
| `stress.cpp` | willekeurige programma's, vergelijking met een tweede interpreter, storingen (S1 t/m S9), duurtest |

Kolommen in de `B`-regels: naam, aantal per Update, via VM, via Application ABI, rechtstreeks in C++. `0` betekent niet gemeten. `W`-regels zijn één hele Update die het budget van 256 opmaakt.

## Wat niet getest is

- Een echte Tab5: geen tijd, extern geheugen, DMA of warmte.
- Echte netwerk-, camera-, audio- en SD-hardware.
- Meer dan één thread. De VM is daar volgens de documentatie niet voor bedoeld.
