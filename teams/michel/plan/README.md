# DUSHI-RENDER-001: metingen bij het plan in M-0042

Basis: `mvdlinde74/PocketOS`, `dushi/perf-sprint` `48e573b` (main `0ff666b` plus de elf takken uit M-0041).
`sh build.sh rv32-budget`, Tab5-opties, 720x1280. Instructies in QEMU, geen tijd op een Tab5.

`DUSHI-RENDER-001-measurement-only.patch` is een proefopstelling om kosten te meten. Het is geen voorstel voor code en is niet getest als product.

| bestand | wat |
|---|---|
| `fade-now.tsv` | zoals het nu is, met PULSE als extra scenario |
| `reveal.tsv` | overgang: het oude scherm wordt van onder naar boven weggehaald |
| `push.tsv` | overgang: het nieuwe scherm duwt het oude omhoog |
| `push-sideways.tsv` | overgang: opzij duwen |
| `crossfade-cpu.tsv` | overgang: beide beelden mengen, met de processor |
| `wipe-colour.tsv` | overgang zonder bewaard beeld: weghalen vanuit de achtergrondkleur |
| `soft-edges.tsv` | `fill_rect` met een straal en `fill_circle` van de app-context via `ui_round_rect` en `ui_fill_circle` |
| `still-frames.tsv` | per scenario hoeveel beelden gelijk zijn aan het vorige (regels `same`) |
| `transitions.png` | dezelfde overgang (launcher naar POWER) in drie vormen, beeld 1, 3, 5, 7 en 11 |

Bestandsnamen beginnen met `DUSHI-RENDER-001-`.
De proefopstelling meet elk scenario van de tabel, plus PULSE op TIME en op HELLO.
