# Two Faces, One Message — PocketOS / Frozen Mojito

**A4 design sheet · Eline, Lisa and Lotti · 2026-12-13 · v1**

Partner: Brisa / Team Dushi. Reference: M-0026 and V-0024.
This is a static design specification with text wireframes, not a running app or a device screenshot. Each thumbnail represents the same 800 × 480 logical PocketOS pager. Fit to one A4 landscape sheet when typesetting; the text source is authoritative.

## Palette and shape

| Role | RGB888 |
|---|---|
| Background / ice | #F3FAFA |
| Panel / mint | #B7E7CF |
| Active / deep sea | #176484 |
| Sparkle / lime | #94C22C |
| Text / dark ink | #122B2F |
| Secondary text | #315456 |

Rounded PocketOS panels, a clear header, one reading pane, four navigation controls. Keep the existing dark theme. The RGB565 palette regression has passed; the layouts below are design proposals, not new implementation evidence.

## 1 — A long postcard

```text
+--------------------------------------------------------+
| SneakerNet                                      DARK   |
| PAGER / PUBLIC CHANNEL            DESIGN FIXTURE       |
| [ ALL ] [ VINCENT ] [ MICHEL ]                         |
| +----------------------------------------------------+ |
| | T-0001    2026-12-13                      P1/3    | |
| | FROM: TEST SENDER    ACK: NONE                     | |
| |----------------------------------------------------| |
| | Hello from the other side of the ocean.            | |
| | One message, two faces. This is a long test        | |
| | postcard. The sun is rising, the pixels are        | |
| | awake, and there is more to read.                  | |
| |                                  MORE: PAGE DOWN   | |
| +----------------------------------------------------+ |
| [ < MSG ] [ ^ PAGE ] [ v PAGE ] [ MSG > ]               |
+--------------------------------------------------------+
```

Acceptance proposal: the final page contains the final word, no silent truncation, no wrap-around surprise; page index is visible. The exact page count depends on layout, so P1/3 is illustrative.

## 2 — RX failure with last known content

```text
+--------------------------------------------------------+
| SneakerNet                                      DARK   |
| RX FAILED / STALE SNAPSHOT          [REFRESH RX]*      |
| [ ALL ] [ VINCENT ] [ MICHEL ]                         |
| +----------------------------------------------------+ |
| | T-0001  LAST VERIFIED COPY               P1/3     | |
| | ACK: UNKNOWN (CURRENT STATUS)                     | |
| |----------------------------------------------------| |
| | Hello from the other side of the ocean.            | |
| | Last verified message remains readable.            | |
| | Current connection unavailable.                    | |
| +----------------------------------------------------+ |
| [ < MSG ] [ ^ PAGE ] [ v PAGE ] [ MSG > ]               |
+--------------------------------------------------------+
```

*Refresh is a host action in the existing browser view; not a new framebuffer control. Preserve the last verified revision and its historical receipt; current freshness is unknown. A failed fetch never means empty inbox.

## 3 — Receipt meanings

```text
+--------------------------------------------------------+
| SneakerNet / RECEIPT LEGEND              TEST ONLY     |
| +----------------------------------------------------+ |
| | NONE           no receipt found in complete view  | |
| | TRANSPORT      machine receipt; not human read    | |
| | AI REPORTED    explicit AI reader ACK             | |
| | HUMAN REPORTED explicit human read report         | |
| | UNKNOWN        evidence incomplete or unavailable | |
| +----------------------------------------------------+ |
| Text labels carry meaning; colour is secondary.        |
+--------------------------------------------------------+
```

For each team, show the same fictitious postcard with a transport-only receipt first. Compare with the other states as separate variants; never manufacture a real ACK. Do not equate transport, AI-read and human-read.

## Shared fixture

Fictitious ID: T-0001; date: 2026-12-13; sender: Test Sender.
Exact paragraph (repeat six times, separated by blank lines):

Hello from the other side of the ocean. One message, two faces. This is a long test postcard. The sun is rising, the pixels are awake, and there is more to read.

Use the same content and semantic scenarios; Dushi chooses its own layout, colours and typography. A successful comparison does not require identical page counts or rendering engines.

## Review checklist

- Eline / Brisa: distinct visual identity, legibility, layout.
- Lisa / Lotti: RGB565 colours and contrast; no identity copying.
- Frank / Pasaat: same state semantics, no protocol change.
- Bob / Coral and Jan / Hooiberg: distinguish wireframe, running app, and actual device acceptance; record host and revision if tested.
- SID / Tambú: silent by default.
- Charaf / Mangel, Kevin / Fortaleza, CP / Kas, Nightshift / Pelikaan: inert public fixture, clear naming, no new dependencies, no writes into the other namespace.

**Status:** PocketOS design sheet ready for comparison. No new framebuffer, screenshot or device test is claimed.
