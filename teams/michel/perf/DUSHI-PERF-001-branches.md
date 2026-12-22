# DUSHI-PERF-001: the branches, one by one

Team Dushi, 22 December 2026. Goes with M-0041. Every branch is on `mvdlinde74/PocketOS`.

- Measured with `sh build.sh rv32-budget compare`: Tab5 compiler (`riscv32-esp-elf` esp-14.2.0_20251107) and options, 720x1280, million RV32 instructions per frame. Instructions in QEMU, not time.
- Baseline: main `2aac6da` with the meter of `dushi/meter-fenix-scenes`, 74 scenarios: `DUSHI-PERF-001-baseline-main-2aac6da.tsv`. Each branch has its own TSV next to this file.
- Main moved to `0ff666b` when TIME was merged (#75). The tree of `0ff666b` is the tree of `dushi/time-edge-index` `b31e88c`, so `DUSHI-PERF-001-time-edge-index-b31e88c.tsv` is the baseline for main as it is now.
- Everything together: `dushi/perf-sprint` `48e573b` (tree `8a8845e`), `DUSHI-PERF-001-perf-sprint-48e573b.tsv`, and where its instructions go: `DUSHI-PERF-001-perf-sprint-48e573b-profile.txt`.
- `DUSHI-PERF-001-faults/` holds the lists of deliberate faults and the script that runs them.

## 1. `dushi/meter-fenix-scenes` (`d4d35c2`)

**Budget: the crown cube and the 2D scene of FENIX get their own rows**

DUSHI-PERF-001, the meter first. One commit and a merge with main, two files in `src/platform/rv32_budget`.

**Why.** FENIX opens on the island where the target has it (the Tab5), a tap brings the crown cube and the next tap the 2D scene. The meter still tapped once, so its "FENIX 2D" row held the cube and the 2D scene was not measured.

**Change.** With the island the meter taps twice. "FENIX to cube" and "FENIX cube" are new rows; "FENIX tap" and "FENIX 2D" are the 2D scene again. Without the island nothing changes. The README names the rows.

**Main `2aac6da` with this meter** (Tab5 compiler and options, 720x1280, million RV32 instructions per frame):

| Scenario | main `2aac6da` |
| --- | --- |
| FENIX (the island) | 20.30 |
| FENIX to cube | 18.30 |
| FENIX cube | 13.46 |
| FENIX tap | 9.97 |
| FENIX 2D | 4.03 |
| FENIX open | 39.30 |
| 40 running scenarios together | 207.53 |
| 33 app launches together | 333.62 |
| boot (mean; costliest frame 79.65) | 3.98 |

This is the baseline of the other changes of the sprint: 74 scenarios instead of 72.

**What else moves.** Measured on main `41450af`, old meter against new: the rows that run after FENIX (TODO, EVENTTX, EVENTRX, SYSTEM and their launches) move by at most 0.18% with the same frame hashes, because the meter has sent one more tap by then. Every other row is identical.

**FAST.** `CXX=clang++ sh build.sh fast` passes (133 tests). No source of PocketOS itself changes.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5.

## 2. `dushi/time-edge-index` (`b31e88c`)

**TIME: index the outline edges by row**

Merged into main as #75 (`0ff666b`). TIME 33.60 to 7.49 million instructions per frame, TIME open 37.92 to 11.81; the 40 running scenarios together 207.53 to 181.42. TIME's stack high-water 3168 to 4224 bytes (the index).

## 3. `dushi/fade-runs` (`0f0e96b`)

**fade_to: pairs of pixels, and a run that stays as it is is only read**

DUSHI-PERF-001. Three commits and two merges with main. Independent of the other branches.

**Hot path.** `Graphics::fade_to()`. SILK fades the whole frame in the frames of an app launch, and on main that is the largest part of every launch.

**Root cause.**
- Main blends once per run of one colour, but writes every pixel: a store, a load, a compare and two branches each, also where the blend leaves the pixel as it is. Most of a frame is its background and a launch fades towards the background colour, so most pixels become themselves.
- A dithered frame has no runs: the sky of the island alternates two colours, so every pixel there was blended on its own.

**Fix.**
- The frame is taken two pixels at a time, as one word on a four-byte boundary. A pair that repeats is blended once and serves the whole run, flat or dithered.
- A run that the blend leaves as it is, is only read, four pairs per step.
- A run that does change is written by `span_fill` when both pixels get the same colour, and pair by pair otherwise.
- The pair is copied out with `memcpy`: nothing is read through a `uint32_t` pointer. `preserve()` and the damage are as on main.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| 33 app launches together | 333.62 | 242.85 |
| FENIX open | 39.30 | 23.97 |
| HELLO open | 6.16 | 3.51 |
| LAUNCHER open | 6.81 | 5.01 |
| APPSTORE open | 15.05 | 12.74 |
| APPMGR open | 13.79 | 12.71 |
| boot | 3.98 | 3.77 |
| 40 running scenarios together | 207.53 | 207.43 |

No scenario costs more.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Two unit tests in `tests/foundation/unit.cpp`. A literal 12x2 frame whose background fades to itself and then to black. And one run of every length from 0 to 26 at every offset, flat and dithered, in a frame on a four-byte boundary and in one two bytes after it: a fade towards the colour next to the run, one that changes no pixel and one that turns both colours of a dither into the same, against the scalar blend, with guard words, and with a copy of the last pair behind the frame, where a run must not go on.
- 28 deliberate faults in the new code: 20 fail these tests, 5 crash them, 2 only cost speed and 1 shows only under UBSan.

**FAST.** `CXX=clang++ sh build.sh fast` passes (135 tests, 17,204 assertions).

**The line in `tests/foundation/test.h`.** Main holds 256 test cases now. When the table is full, this line names the test that did not fit instead of aborting without a word. The same line is in the `fade_to`, `span_fill`, text, list and crown branches, so they merge in any order.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. On hardware the gain may be larger than the count says, because the frame in external RAM is no longer written where nothing changes; that is a guess until it is measured. What is left of `fade_to` in a launch is 2.2 to 4.4 million per frame: the read of the frame, and the pixels of text and boxes that really change.

## 4. `dushi/span-fill` (`e3645c6`)

**span_fill: four stores per step, no store through a uint32_t pointer**

DUSHI-PERF-001. Two commits and two merges with main. Independent of the other branches.

**Hot path.** `span_fill()` in `src/core/graphics.cpp`, the loop under every flat fill: `fill_rect`, the rows of `round_rect`, the lines, and `clear()` for a colour with two different bytes.

**Root cause.** The loop was four instructions per store of two pixels: the store, an index, a pointer and the branch.

**Fix.** Four stores per step, counted with the pointer: six instructions per eight pixels instead of sixteen.

**Aliasing.** The stores went through a `uint32_t` pointer into `uint16_t` pixels. That is undefined where strict aliasing is on: the `-O2` builds for desktop and web. On the Tab5, `graphics.cpp` is one of the three sources that get `-fno-strict-aliasing`. The word is now copied in with `memcpy`, as `fill_rgb565_pattern` in main does; GCC still emits one `sw` per pair. No compiler flag is changed here.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| 40 running scenarios together | 207.53 | 193.03 |
| 33 app launches together | 333.62 | 319.78 |
| PERF | 10.24 | 8.28 |
| REGISTRY | 6.15 | 4.41 |
| APPMGR | 7.87 | 6.15 |
| LOG | 6.02 | 4.32 |
| FLAPPY | 2.89 | 1.57 |
| FULLSCREEN | 3.02 | 1.72 |

One scenario costs more: TIME, 12,444 instructions per frame. TIME draws its runs through `fill_rect`, and a short run pays for the set-up of the larger loop. That was +0.04% on main `2aac6da`; on main `0ff666b`, where TIME is 7.49 million, it is +0.17%. Both are inside the 0.5% budget.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- New unit test: every span from 0 to 27 pixels at every offset, in a row on a four-byte boundary and in one two bytes after it, through `fill_rect` and through `clear()`, with guard words on both sides.
- Five deliberate faults in the new loop each fail the test or crash it. A sixth, leaving out the alignment step, cannot show on an x86 host.

**FAST.** `CXX=clang++ sh build.sh fast` passes (134 tests).

**The line in `tests/foundation/test.h`.** Main holds 256 test cases now. When the table is full, this line names the test that did not fit instead of aborting without a word. The same line is in the `fade_to`, `span_fill`, text, list and crown branches, so they merge in any order.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5.

## 5. `dushi/big-text` (`6f73a05`)

**Text: an enlarged glyph by rows, only where its cell holds ink**

DUSHI-PERF-001. Three commits and two merges with main. Independent of the other branches; `dushi/cached-text` and `dushi/text-blends` are on top of it.

**Hot path.** `Graphics::text_at_height()` for a glyph that is taller than its atlas cell and too large for a glyph cache slot. On the Tab5 that is the large time of ALARM: 116 pixels high, where a slot holds 48. It is most of ALARM's 11.86 million RV32 instructions per 720x1280 frame. TODO draws one such text as well.

**Root cause.** Every pixel of the glyph box cost four divisions, five atlas reads (one of them thrown away) and a clip test: about 160 instructions, also where the cell is empty.

**Fix.**
- A row blends the two cell rows around it once per cell column; a pixel then blends the two columns beside it. That is the same bilinear blend in the same integer arithmetic, in another order, so no pixel changes.
- The position in the cell advances by additions, quotient and remainder, instead of a division per pixel.
- The glyph box is clipped once, and only the part of the glyph that can hold ink is visited. The cell is scanned once per glyph for its inked columns and rows.
- This lives in `struct EnlargedGlyph`, about 70 lines next to `mask_alpha`. `text_at_height` loses its bilinear block, and the glyph cache fills its enlarged entries through the same rows.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| ALARM | 11.86 | 2.41 |
| ALARM open | 16.61 | 7.14 |
| TODO | 5.23 | 4.57 |
| TODO open | 10.65 | 9.66 |
| 40 running scenarios together | 207.53 | 197.47 |
| 33 app launches together | 333.62 | 322.35 |

40 scenarios cost between 16 and 10,066 instructions per frame more, at most 0.24% (APPSTORE 3.95 to 3.96): GCC lays out the loop for cached glyphs differently now that the function around it changed. That is inside the 0.5% budget, and with `dushi/cached-text` on top no scenario costs more than on main.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Old and new `text_at_height` drew 142,800 calls alike: five frame sizes, three text sizes, 85 heights from 1 to 420, seven strings and eight positions in and outside the frame, with and without a glyph cache, with clang and with gcc. Compared: the complete frame, the guard words around it and the damage. This was run on the commit as written; after the merges with main the proof is the hashes and the tests.
- Two new unit tests in `tests/foundation/unit.cpp`, which main's code passes too. At twice the cell height a glyph can be worked out by hand: every other pixel is a cell pixel, and a pixel between is the rounded mean of the two or four around it; small font and big font, twelve positions that clip every edge, each drawn twice, with guard rows and damage. And nine glyphs at heights that are no multiple of the cell, against a bilinear reference per pixel.
- 25 deliberate faults in the new code: 21 fail these tests, 3 that ignore the frame crash them, and 1 is no fault.

**FAST.** `CXX=clang++ sh build.sh fast` passes (135 tests, 17,642 assertions).

**The line in `tests/foundation/test.h`.** Main holds 256 test cases now. When the table is full, this line names the test that did not fit instead of aborting without a word. The same line is in the `fade_to`, `span_fill`, text, list and crown branches, so they merge in any order.

**The third commit** puts guard rows above and below the frame of the two new tests. One guard word before a frame does not see a write in a row above it.

**Memory.** No change: stack and heap per scenario as on main, no new static data.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. An instruction count under-weights divisions, so the gain on hardware may be larger; that is a guess until it is measured. Glyphs at or below their cell height (the area filter) are not touched.

## 6. `dushi/cached-text` (`ccc1a3e`)

**Text: a cached glyph is drawn only where it holds ink**

DUSHI-PERF-001. One commit on top of `dushi/big-text`, so this compare shows that branch too: please merge that one first.

**Hot path.** The loop in `Graphics::text_at_height()` that draws a glyph from the filtered glyph cache: every text at the usual sizes on the Tab5.

**Root cause.** A glyph was drawn by testing the coverage of every pixel of its cache slot, and most of a slot is empty. APPMGR tested about 285,000 pixels per 720x1280 frame; about 75,000 of those were partly covered.

**Fix.** When a slot is filled it notes which of its columns and rows hold ink: four bytes, and the key stays 16 bytes on the Tab5. Drawing visits only that part, clipped to the frame. An empty glyph draws nothing.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, with the meter of `dushi/meter-fenix-scenes`, against the branch below it (both on main `2aac6da`):

| Scenario | `dushi/big-text` | this branch |
| --- | --- | --- |
| APPMGR | 7.88 | 6.74 |
| PERF | 10.25 | 9.19 |
| LOG | 6.02 | 5.30 |
| REGISTRY | 6.16 | 5.52 |
| HARDWARE | 3.37 | 2.97 |
| 40 running scenarios together | 197.47 | 188.84 |
| 33 app launches together | 322.35 | 314.83 |

No scenario costs more, also not against main `2aac6da`: the two branches together 207.53 to 188.84 and 333.62 to 314.83.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Old and new `text_at_height` drew 142,800 calls alike (frame sizes, text sizes, heights 1 to 420, strings, positions in and outside the frame), with and without a glyph cache, with clang and with gcc: frame, guard words and damage. Run on the commit as written.
- New unit test: a glyph takes over the cache slot of a glyph with less ink, and back; every draw is held to the packed atlas samples. Main's code passes it too.
- 14 deliberate faults in the new code: 11 fail the tests, 3 crash them. One of them keeps the ink box of the glyph that had the slot before: the new test fails for it.

**FAST.** `CXX=clang++ sh build.sh fast` passes (136 tests, 17,683 assertions). The sanitize build has no glyph cache, so the unit tests also ran once under ASan and UBSan with the cache switched on (64 slots of 48): clean.

**Memory.** Four bytes per cache slot inside the existing key padding; stack and heap as on main.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5.

## 7. `dushi/text-blends` (`c0b00a7`)

**Text: the blend of an ink on a background is worked out once**

DUSHI-PERF-001. One commit on top of `dushi/cached-text`, which is on top of `dushi/big-text`: this compare shows all three, please merge in that order.

**Hot path.** A partly covered pixel of a cached glyph in `Graphics::text_at_height()`: the edge of every letter.

**Root cause.** Each such pixel is blended with `mix565`, three divisions. Text mostly lies on one background colour, so the same ink, the same colour under it and one of at most 254 coverage values come back over and over.

**Fix.** For an ink on a background, the blend for a coverage value is kept once it has been worked out. The first partly covered pixel of a call names the background of that call; a pixel on any other colour is blended as before. Four pairs of ink and background are kept, and a fifth takes the place of the one that came first.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, with the meter of `dushi/meter-fenix-scenes`, against the branch below it (both on main `2aac6da`):

| Scenario | `dushi/cached-text` | this branch |
| --- | --- | --- |
| APPMGR | 6.74 | 5.64 |
| PERF | 9.19 | 8.33 |
| LOG | 5.30 | 4.79 |
| REGISTRY | 5.52 | 5.03 |
| HARDWARE | 2.97 | 2.52 |
| 40 running scenarios together | 188.84 | 181.63 |
| 33 app launches together | 314.83 | 308.37 |

No scenario costs more. Against main `2aac6da` the three text branches together: 207.53 to 181.63 and 333.62 to 308.37, ALARM 11.86 to 1.83.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Old and new `text_at_height` drew alike: the 142,800 calls of the earlier harness, and 195,840 calls on stripes, noise, a frame of two halves and text over text, in seven inks. With and without a glyph cache, with clang and with gcc. Run on the commit as written.
- New unit test: text over a frame of two colours; the ink changes, the colours swap, earlier pairs return and more pairs are used than are kept. Every pixel is held to the blend with the colour under it. Main's code passes it too.
- 13 deliberate faults: 11 fail the tests. 2 change no pixel, they only cost speed.

**FAST.** `CXX=clang++ sh build.sh fast` passes (137 tests, 17,780 assertions); the unit tests also ran under ASan and UBSan with the glyph cache switched on: clean.

**Memory.** 4,116 bytes of static RAM in a build with a glyph cache, none in other builds. The table is not in external RAM, as it is read per pixel. Stack and heap as on main. If that RAM is not there on a small target, two pairs (2,060 bytes) keep most of the gain.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. A division costs more than one instruction's time on hardware, so the gain there may be larger; that is a guess until it is measured.

## 8. `dushi/list-shadow` (`9d0612d`)

**Lists: the shadow of an item is drawn where it can show**

DUSHI-PERF-001. Two commits and two merges with main. Independent of the other branches.

**Hot path.** `gui_list_item()` in `src/core/gui.cpp`: the rounded boxes of APPMGR, LOG, REGISTRY and PERF.

**Root cause.** A list item is a rounded box on a shadow of the same size, three pixels to the right and down. Both were filled whole, so the item painted over all of its shadow but a rim. APPMGR on a Tab5 shows fifteen items: about 700,000 shadow pixels a frame, of which some 35,000 stay in view.

**Fix.** Where there is room, only the lowest rows and the right columns of the shadow are drawn, each as a rounded box that lies within the shadow and has the two corners of it that show: about 400,000 pixels in that frame. It uses `round_rect` as it is; there is no new primitive. Pixels and damage do not change.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| LOG | 6.02 | 5.29 |
| APPMGR | 7.87 | 7.28 |
| REGISTRY | 6.15 | 5.56 |
| PERF | 10.24 | 9.70 |
| 40 running scenarios together | 207.53 | 205.08 |
| 33 app launches together | 333.62 | 331.49 |

No scenario costs more.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- New unit test: every pixel of the frame is held to the item on its shadow, by the rule of the rounded box, for an item with room for the rim, one that just has it, one too low for it, a tall one and one in a narrow frame; the damage is checked too. Main's code passes it too.
- 17 deliberate faults: 15 fail the test, 2 are no fault (the two boxes overlap by more than they need to).

**FAST.** `CXX=clang++ sh build.sh fast` passes (134 tests, 17,219 assertions).

**The line in `tests/foundation/test.h`.** Main holds 256 test cases now. When the table is full, this line names the test that did not fit instead of aborting without a word. The same line is in the `fade_to`, `span_fill`, text, list and crown branches, so they merge in any order.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. An exact rim, drawn row by row, would save about as much again but needs a new primitive; we left that out.

## 9. `dushi/crown-rows` (`24d3afc`)

**Crown: the outline is walked once for a row of samples**

DUSHI-PERF-001. Two commits and two merges with main. Independent of the other branches.

**Hot path.** The crown of the title bar and of the App Store: a vector drawing with an outline of 225 points and three jewels (`src/resources/images/crown_vector.h`). The frame that first shows either one stands still: 79.65 million RV32 instructions in the costliest frame of boot and 77.81 million in the first frame of the App Store, against 7.2 million for one frame at 50 a second.

**Root cause.** The masks are made from samples, and every sample walked the whole outline. On a Tab5 the title crown takes 16 samples a pixel and the App Store 16,384 samples.

**Fix.** All samples of a row share their height. A `Row` finds where the outline crosses that height, once, and a sample counts the crossings to its right: the same comparisons with the same numbers as `sample()`, which stays as it is and stays the definition. The outline crosses a height four times at most; a `Row` has room for eight and leaves its samples to `sample()` if a later outline needs more.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| boot, costliest frame | 79.65 | 23.83 |
| boot, mean of 186 frames | 3.98 | 3.68 |
| APPSTORE open, first frame | 77.81 | 22.78 |
| APPSTORE open, mean of 11 frames | 15.05 | 10.04 |
| 33 app launches together | 333.62 | 328.62 |
| 40 running scenarios together | 207.53 | 207.53 |

72 scenarios cost 7 to 25 instructions per frame more, at most 0.0014%. What is left in those two frames is text that is drawn for the first time, and the launcher icons.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Two new unit tests. A `Row` answers as `sample()` does at every height where the outline turns, one float above and below it, on the corner itself and one float to either side, and at the samples the App Store takes; a row without room says so and still answers; the rim of a jewel is jewel. And the masks of the title crown are stated from `sample()` for nine sizes and compared to the last byte of the cache.
- 34 deliberate faults: 26 fail the unit tests, 1 crashes them, 4 are caught only by the frame hashes of the meter (they sit in the App Store's own loop), and 3 are no fault.

**FAST.** `CXX=clang++ sh build.sh fast` passes (135 tests, 18,031 assertions).

**The line in `tests/foundation/test.h`.** Main holds 256 test cases now. When the table is full, this line names the test that did not fit instead of aborting without a word. The same line is in the `fade_to`, `span_fill`, text, list and crown branches, so they merge in any order.

**Memory.** No change in the meter: a `Row` is about 40 bytes on the stack, and the stack high-water of no scenario moves.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5.

## 10. `dushi/depth-clear` (`650f312`)

**FENIX: the depth is cleared eight floats a step**

DUSHI-PERF-001. One commit on main `2aac6da`, two files. Independent of the other branches.

**Hot path.** `prepare_surface()` in `src/graphics/fenix/fenix3d.cpp`. The island is drawn in bands and every band clears its depth: 921,600 floats per 720x1280 frame.

**Root cause.** One float per loop step: the store, the index and the branch came to about five instructions per float.

**Fix.** `clear_far()` stores eight floats per step and the rest one by one.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| FENIX (the island) | 20.30 | 16.96 |
| FENIX open | 39.30 | 35.96 |
| FENIX to cube | 18.30 | 16.07 |
| 40 running scenarios together | 207.53 | 201.96 |
| 33 app launches together | 333.62 | 330.28 |

FENIX cube and FENIX tap cost 10 and 4 instructions per frame more; no other row moves.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- New fixture `fenix_depth_clear_fixture` in `tests/native_graphics.cpp`. The depth starts at 0, nearer than anything, so a white wall shows only where the depth was cleared. Every view from 1x1 to 9x3, in a depth buffer of 28 floats: the wall must fill the view, the float just behind the view must keep its value, and the guards must stand.
- 16 deliberate faults in the new loop: 14 fail the fixture, 2 only cost speed.
- The native graphics tests ran under ASan and UBSan: clean.

**FAST.** `CXX=clang++ sh build.sh fast` passes.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. The stores to memory are as many as before, so on hardware expect less than the count says.

## 11. `dushi/pattern-fill` (`d51f7cd`)

**RGB565 pattern: four pairs in one step**

DUSHI-PERF-001. One commit on main `2aac6da`, two files. Independent of the other branches.

**Hot path.** `pocketos_graphics::fill_rgb565_pattern()` in `src/graphics/rgb565_span.h`, new in main with #74: the sky of the island, `RGB565Display::draw_scanline` and the solid spans of FENIX without depth all end in it.

**Root cause.** One pair of pixels per loop step: the store, two counters and the branch.

**Fix.** Four pairs per step before the loop that was there, which now takes what is left. The stores are the same `memcpy` of the same word.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| FENIX 2D | 4.03 | 2.94 |
| FENIX tap | 9.97 | 8.92 |
| FENIX cube | 13.46 | 12.42 |
| FENIX to cube | 18.30 | 17.30 |
| FENIX (the island) | 20.30 | 19.31 |
| FENIX open | 39.30 | 38.31 |
| 40 running scenarios together | 207.53 | 202.37 |
| 33 app launches together | 333.62 | 332.64 |

No scenario costs more.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- `packed_rgb565_pattern_fixture` in `tests/native_graphics.cpp` held one case: seven pixels from an odd address. It now also holds every count from 0 to 40, from two neighbouring pixels (so from an address on a four-byte boundary and from one that is not), in a row of 46 pixels: inside the span the two colours take turns from the first pixel on, outside it every guard pixel stands.
- 20 deliberate faults: 15 fail the fixture, 3 crash it, 1 only costs speed. The last one, not noticing an odd address, changes no pixel on an x86 host; it is in the lines that were there.
- The native graphics tests ran under ASan and UBSan: clean.

**FAST.** `CXX=clang++ sh build.sh fast` passes.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5.

## 12. `dushi/fenix-clamp` (`9b90abe`)

**FENIX: the clamp takes two instructions and no branch**

DUSHI-PERF-001. One commit on main `2aac6da`: one line in `src/graphics/fenix/fenix3d.cpp` and four fixtures. Independent of the other branches.

**Hot path.** `clamp()` in the pixel loops of FENIX: the depth of every pixel, and the two coordinates of every texel that is looked up.

**Root cause.** `x>low?(x<high?x:high):low` is two compares and two branches per call.

**Fix.** `fminf(fmaxf(x,low),high)`. The P4 has `fmax.s` and `fmin.s`, one instruction each, and GCC emits them in place (checked in the ELF of the meter). Both leave a NaN out, so NaN still becomes `low`, as the comment above the function asks.

Numbers: `sh build.sh rv32-budget compare`, Tab5 compiler and options, 720x1280, million RV32 instructions per frame, against main `2aac6da`, with the meter of `dushi/meter-fenix-scenes` (74 scenarios). Main is at `0ff666b` since TIME was merged (#75); this branch does not touch TIME.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| FENIX cube | 13.46 | 11.12 |
| FENIX tap | 9.97 | 8.48 |
| FENIX to cube | 18.30 | 16.30 |
| FENIX (the island) | 20.30 | 18.57 |
| FENIX open | 39.30 | 37.57 |
| 40 running scenarios together | 207.53 | 199.97 |
| 33 app launches together | 333.62 | 331.89 |

No scenario costs more.

**Pixel proof.**
- Every frame of all 74 scenarios has the same hash as on main.
- Main's engine and this one drew 300,000 random scenes alike (920,618 faces): every pixel and every depth, with clang++ and with g++, each with `-ffp-contract=off`, with the default and with `-mfma -ffp-contract=fast`.
- Four fixtures in `tests/native_graphics.cpp`, which main's code passes too: a run of texels in half light, held to a literal line; a texture whose coordinates run from -0.5 to 1.5, held to the columns and rows of its edge; a face whose texture coordinate is NaN at every pixel, at perspective steps 1 and 4, which must show the first texel; and 2,000 faces whose depth must lie between the depths of their corners.
- 6 deliberate faults in the clamp: 3 fail the fixtures, 3 crash them.
- The run of texels also guards the lit-texel cache of #74: of six deliberate faults in that cache, main's tests fail for two and this fixture for all six.
- `sh build.sh atum interactive` builds with it (checked on the combined tree): the freestanding web build has what the two calls need.

**FAST.** `CXX=clang++ sh build.sh fast` passes.

**Memory.** No change.

**Limits.** Instructions in QEMU, not time; nothing was measured on a Tab5. We also tried to skip the clamp for a span whose depth is in range at both ends. Together with reading the texture fields once it counted 0.9 million less for the cube, but under clang with `-mfma -ffp-contract=fast` it did not draw all random scenes as main's engine does, so it is not in here.

## Not part of the sprint: `dushi/tab5-fp-contract` (`ccaf916`)

**Tab5: the three -O3 sources are compiled without contraction as well**

One line in `src/platform/tab5_native/main/CMakeLists.txt`. It changes pixels on the Tab5 on purpose, so it is a choice for the PocketOS team and it is not in `dushi/perf-sprint`.

The shared sources get `-O2;-ffp-contract=off`. `graphics.cpp`, `launcher.cpp` and `silk.cpp` then get `-O3;-fno-strict-aliasing`, and that property replaces the one before it: these three are compiled with the default of GCC, which fuses a multiply and an add into one instruction on the P4. Such a pair is rounded once instead of twice.

`launcher.cpp` holds the vector icons (`vector_icons.h`): the distance of a sample to a stroke decides whether the sample is ink. With the fused instruction a few samples on the edge of a stroke fall on the other side. An x86 build of the icon raster with clang and `-mfma -ffp-contract=fast` differs from the plain build in 20 pixels of 6 of the 3,589 masks (37 icons, sizes 24 to 120), each by one of the four samples of a pixel.

With `-ffp-contract=off` on the three sources as well, 61 of the 74 budget scenarios get another frame hash: every screen with an icon in it. FENIX, TIME, FLAPPY, FULLSCREEN and boot keep theirs. `graphics.cpp` alone and `silk.cpp` alone change no hash, so it is `launcher.cpp`.

| Scenario | main `2aac6da` | this branch |
| --- | --- | --- |
| LAUNCHER swipe | 2.72 | 2.75 (+1.1%) |
| LAUNCHER swipe back | 2.65 | 2.68 (+1.2%) |
| FLAPPY | 2.89 | 2.91 (+0.9%) |
| 40 running scenarios together | 207.53 | 207.62 |
| 33 app launches together | 333.62 | 333.68 |

Three rows are over the 0.5% budget. So this is a choice between the same icon pixels on the Tab5 as on the hosts that run the tests, and those instructions. `CXX=clang++ sh build.sh fast` passes; it does not build this file. TSV: `DUSHI-PERF-001-tab5-fp-contract-ccaf916.tsv`.
