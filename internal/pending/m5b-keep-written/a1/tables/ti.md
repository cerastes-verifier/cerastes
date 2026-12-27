# T-I, first partial pass: the pin's IL against the fork's (il-analyst-3)

**Build** [run]: `cerastes-fe` of `kw-snap-3` = d95d9a74d6 (0035 + the field; not 0036, not 0044, not E, not the crash
fixes) against `S/pin/cerastes-fe`; same include directories and `EDG_BASE`. **Stopped on order** (commit 2 is amended
after Audit M): **2,838 of the 24,322 runs** (every `.c`/`.cpp` of `tests/` and the doc examples, each mode), then 9
targeted runs of the dropped-constant tests. Not a result for the commit: the tool and the causes are.

## Results
| | runs |
|---|---|
| the same IL (addresses numbered, `origin:` lines and the run's time removed) | 2,628 |
| the front end refuses the file with both (expected-error tests; diagnostics not compared) | 204 |
| different | 6 of the 2,838 (all libc++), and the 9 targeted dropped-constant tests |

## Causes [run: `tools/tidetail.py`, the difference as records]
1. **Constants no longer shared (M6).** `annotations/macro_channel_{feature_libcxx,libcxx_nested_ok,...}.cpp` (4 files),
   `edg-smoke/libcxx_headers{,_cerastes_fe}.cpp`: the same records but 2 to 8 more constants, and one expression node names
   another one (at the pin a literal `0UL` and a cast `(unsigned long)0` of value 0 were one constant; their origins differ
   now). No position moved, no expression lost or gained. `libcxx_headers.c`: the same.
2. **Commit 3's dropped-constant tests (0035), expected:** all 9 `scalar/negative/reject_constant_dropped_*_wrong.cpp` and
   `reject_mode_query_dropped_bound_wrong.cpp` differ. Four read as records (`bound`, `case`, `sizeof`, `mode_query`):
   new constants, expression nodes, dynamic initializations and scope references (the kept expressions), constants that gain
   `expr` or a scope reference and its `enclosing_routine`; no position of an existing record moved. The other 5 differ by
   the same test of the whole display and were not read as records.

## Not yet seen, expected in the final pass
Strings no longer shared (being changed: message and attribute strings unshared), 0036 (`compare`'s value), 0044.

## The tool (for the next instance)
`tools/ti.py --list ti.list --out X.tsv --new <cerastes-fe> --jobs 4` (completed display by `gdbcomplete.py`; addresses
numbered by first appearance so that sharing shows; `origin:` lines and `__TIME__`/`__DATE__`/compilation time removed;
the system's `diff`, since `difflib` is quadratic on 400,000 lines; diffs in `ti-diffs/`), then
`tools/tidetail.py <list of the DIFF files> --new <fe>` for the causes. `noexit` in both is "refused by both": compare those
diagnostics separately. At 4 jobs beside another session's verifier runs: about 290 runs a minute, so about 85 minutes.
`ti.list` (with fixture, vlibc and `-D` options) is made by the snippet recorded in the state file.
