# edg-box, report 1: cerastes 5fc98301 built at the pin 76cfd06573 and against the fork's tip 088182e8b1 (tip1)

Marks: [R] run or read this session, [I] inferred. Machine: the old computer (mborland@192.168.1.167), native toolchain
(clang 21, GCC 16), not clang4 (the orchestrator's change of 18:12Z).

## Outcome
- **No must-fail test whose Viper would now verify.** All 13,122 `.vpr` entries (and their maps) are byte-identical;
  none gone, none new [R: `vprdiff.py --strict-new`, `compare.py`].
- **No rejection vanished without a named commit.** 8 rejection runs change; all are on session 1's list [R].
- **No build failure** of cerastes against the tip; no patch [R].
- **No new difference against session 1's table** (`internal/notes/m5b.md`, "What the pin move changes").
- **744 and 745 change nothing in cerastes at this tree** [R]: no test, Viper, listing or probe differs for them. The two
  `fnptr_*` tests and `fn_type_contract_owns_incomplete.c` do not exist in this tree (`find`/`ls`; they are M4.7's [I]).
  A contract on a typedef or alias is refused `#1835 does not apply here` with both binaries (7 new probes,
  `box/probes744/`, outputs `box/out/p744/`), so #3607 (744) cannot be reached; `cerastes_owns(*p)` on an incomplete
  struct in C stays `#70` with both (745's flag is not set).

## Comparisons, pin against tip1 [R]
| What | Result | Against session 1 (old pin, old tip) |
|---|---|---|
| Viper | 13,122 entries, 0 differ | same (0) |
| Rejections (`rejections.py`, 5,087 runs) | 7,252 lines at the pin, 7,248 at tip1; 8 runs changed; no header mismatch at the pin, 8 at tip1 | the same 8 |
| Raw rejection texts (`rejtexts.py`) | 48 of 5,087 differ: 38 only in error numbers (+22), 10 otherwise | same |
| Rejected and front-end tests outside those directories (128 runs) | 2 differ (`forall_decltype_parameter.cpp`, `p3d_diag_pragmas.cpp`) | same |
| Walker listing and diagnostics (10,092 files of `tests/` and `doc/`) | 11 differ | same (all among the tests below) |
| Probes (373 programs) | 9 differ: `fd/b4`, `b5` (lose warning #111), `fd/c2` (`int [2]` to `int [1]`), `tt` (below) | same |
| Walker oracle | 136 goldens, 1,924 facts, 0 failed, both binaries | same |
| `--dump_configuration` (1,562 lines) | `BUILD_IDENTIFIER`/`DEMO_VERSION_ID` "not defined" lines, `CPPCLI_PORTABLE_ASSEMBLY_PATH` (the tree's path), the date | same |
| Golden and front-end `run_tests.py` | **not run** (as briefed: once, at this session's tip) | - |

## The differences (all named before; each test, and whether `expect:` would change)
- `reject_pragma_gcc_diagnostic.c` (c23, c++20): verified at tip1 (`d2a3c083a1`); `expect:` changes.
- `il/m3/p3d_diag_pragmas.cpp`: warning at L17 gone (`d2a3c083a1`); changes.
- `reject_qualified_pointer_init.c` L13, `_arg.c` L18 (c23): EDG's #144 / #167 for `cerastes-unsupported_expression`
  (`b342742109`); changes.
- `reject_const_laundering_{arg,init}.cpp`: `#167-D`/`#144-D` to errors of EDG's own (`286277e217`); no change.
- `generic_lambda_pack_in_template_contract.cpp`: #1920 at L12 gone, three errors stay (`182106dd22` [I]); changes.
- `forall_function_template_decltype{,_plain_param,_unused}.cpp` and the page example: EDG's #1867 at the same line
  (commit R); changes.
- 38 raw texts of `ghost_*`/`lemma_*`: numbers +22; no `expect:` change, `annotations.adoc`'s numbers do [I].
- `tt`: `__remove_pointer(int*)` as statement, first parameter, functional cast and under `sizeof` is accepted at tip1
  (reaches Silicon; **not verified this session**, session 1 verified the four); `__remove_extent(int[n++])` is refused
  as a VLA where the pin gave EDG's errors (`06d634f299`).
- `lead-hole2/h1.c`, `h1.cpp`: **no difference any more**: refused `contract_not_after_parameters` with both (the pin has
  the fix). The row of the notes' table for them is closed.

The pin move's list is therefore session 1's, less the `lead-hole2` row.

## What to know about the run [R]
- **Silicon ran on 4 runs:** `rejections.py` and `rejtexts.py` run `cerastes verify`, and `reject_pragma_gcc_diagnostic.c`
  is accepted at tip1 (c23 and c++20, once in each script). Everything else used the `silicon_timeout` hook
  (`regen_vpr.py`; the probes, a change to session 1's `probes.py`) or is refused before Silicon.
- My `step.sh` first lacked `build/override/cerastes-fe.sh`: tip1's `rejections` and `rejtexts` failed with a usage
  error (rc 2, rc 1). Wrapper added, partial `tip1-rej-out` removed, both rerun; the numbers above are the rerun's.
- Load: `edg-fork-m`'s container was up from about 18:19Z (before 19:00Z); the pin's `regen` ran at `-j 16` beside it
  for about 9 minutes, then I set `CPUQuota=800%` and 8 jobs for everything after. All 13,122 files were written.
- No reset: one boot ID (`2231c0ea...`) before and after.
- Extra probe groups beyond session 1's: `x744*`, `x745*` (session 1b's, 300 programs): all identical. The audit ones use
  `[[edg::r_*]]` attributes, which cerastes refuses, so they say little.

## State left
- **clang4:** nothing of mine runs; no container was made. The lane was moved and put back: `base` at `e2ef3ab2`,
  `compiler` at `e5e358c3a9`, both clean; my bundle directory removed (fetched git objects remain in the two repos).
- **Old computer:** `~/cerastes-lanes/m5b/` (22 GB: `base` at 5fc98301 with EDG 76cfd06573, `build/` at the pin,
  `build/override/` at tip1; `compiler` detached at 088182e8b1; `bundles/`), outputs under
  `base/build/m5b/s2/` (`pin-*`, `tip1-*`, `scripts/`, `probes/`, `jobs`). Both trees `git status` clean. No process,
  unit or container of mine; 0 zombies; 384 GB free. `~/cerastes-lanes/base` only read.
- **For the third build:** bundle the tip into `compiler`, check it out, then
  `WANT=<full sha> bash build/m5b/s2/scripts/step.sh tip2` under `systemd-run --user --unit=... -p MemoryMax=20G`
  (about 25 minutes at 8 jobs), then `compare.py . pin tip2; diffs.py . pin tip2` in `build/m5b/s2`.

## Files (this workstation)
`build/m5b/s2/box/`: `lists/` (names and unified diffs), `out/` (logs, steps, rejections, stamps, `p744/`), `config/`,
`scripts/`, `probes/`, `probes744/`, `bundles/`.
