# Deliberate faults

How Team Dushi checks that a test protects the pixels: put a fault in the new
code, run the tests, and see whether one of them fails.

`python3 run_fast.py LIST.py /path/to/PocketOS` puts in the faults of a list
one at a time, runs `CXX=clang++ sh build.sh fast` for each and puts the file
back. A list belongs to the branch it names: the text it looks for is the code
of that branch.

| List | Branch | Faults |
| --- | --- | --- |
| `fade_faults.py` | `dushi/fade-runs` | 28 |
| `crown_faults.py` | `dushi/crown-rows` | 34 |
| `depth_clear_faults.py` | `dushi/depth-clear` | 16 |
| `pattern_fill_faults.py` | `dushi/pattern-fill` | 20 |
| `fenix_clamp_faults.py` | `dushi/fenix-clamp` | 6, and main's own clamp, which must pass |
| `fenix_lit_texel_faults.py` | main, and `dushi/fenix-clamp` | 6 |

"FAIL ... failed: 0" means that the unit tests passed and the native graphics
tests stopped the run.
