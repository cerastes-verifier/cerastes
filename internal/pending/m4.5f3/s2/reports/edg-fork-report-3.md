# edg-fork report 3 (session 2): recordings, suites, cerastes against the series, the IL dump, the merge

Times from `date -u`: finished about 02:25 UTC on 2026-12-11. [R] = output I produced this session (command or file named), [I] = inferred.
Nothing pushed, no rebase, no trailer, nothing under `third_party/`; the clone's own checkout is on `219` and clean [R: `git status`]. No process of mine is running; no container; 0 zombies on the box before and after [R].

## 1. Outcome

**Series `cerastes-ghost` = `a338c80771`** (12 commits on the pin `f0ed5525af`); **fork `cerastes` = `53fc340af0`** (the merge of the series into `92cf5497f3`). The two 64-bit suites ran once at the series' tip and once at the merge:
at the tip the only differences are the pin's own (the ten of `edg_x86_64`: `cwg1835`, `cwg2881`, and the eight `GH-postfunc*`/`GH-reg`/`GH-result-name*` `.rto` mismatches; the two of `_cp`), and at the merge exactly the known nine and six of that tip; every `GH-spec-only-*` test passes in both configurations (REQUIREMENTS NOT MET where the test needs the IL display in `_cp`, recorded). F4 holds: cerastes at `7deedf9e` against the series differs from the pin in nothing but the include path compiled into each binary.

## 2. The commits since report 2 [R: `git log`]

| SHA | What |
|---|---|
| `4e922fe558` | Tests as the harness runs them (types and options; the harness runs `edgy`'s default mode and checks the return code of the type) |
| `0850010ef5` | `has_associated_pragma` optional in `block-ok(-c)`; `empty-decl-c` line numbers |
| `6362a02403` | `empty-decl-c` in the configuration that regenerates the code |
| `a338c80771` | The `.rto` recordings (26 tests) and the 8 REQUIREMENTS NOT MET lines of `edg_x86_64_cp` |
| `53fc340af0` (on `cerastes`) | The merge |

**An honest correction to the series (commits 1 to 6):** their tests had been checked with a minimal runner of the front end in the clang mode, not by the harness. In the real harness (`edgy -W` in the container) 36 cases did not pass: the positive tests were type `fn` (negative: needs a non-zero return code; 14 files), six `fn` cases had diagnostics that differ in the default mode (`using namespace std` with no `std`, a second error for a class member and for `struct [[attr]] S {}` in C), the two `il_display` tests had `has_associated_pragma:` where the configuration prints none, and `names-ok` case 3 regenerates a registered attribute's argument that names an omitted spec-only entity (its output does not compile: `DO_IL_LOWERING` is required, the cp configuration is skipped). Fixed in the three test-only commits above (series logic untouched; none of these changes an expectation of cerastes). I emulated the harness for the future with `build/m4.5f3/s2/edg-fork/sftrun_gcc.py` (gcc base, return-code check).

## 3. The `.rto` recordings (step 2) [R]

`edgy -W changes/GH-spec-only` in the container, both 64-bit configurations (`rec1` to `rec4`; the last at `6362a02403`, 96 jobs, about 2.5 minutes each, build included): 26 `.rto` directories (all `GH-spec-only-*` tests, `fn` ones included: the harness records every case), and `tests/expectations/edg_x86_64_cp/changes.log` gains the 8 lines `fp ... REQUIREMENTS NOT MET`; `edg_x86_64/changes.log` gains nothing: after the test fixes nothing fails there (`rec4`: `git diff` of the expectation files is only those 8 lines). Committed as `a338c80771`.
The box's `~/cerastes-edg-suites/` no longer existed; I recreated it from the saved side-session scripts and a bundle (`tree`, `runs`, `shim`, `run.sh`, `cmp_run.py`, 11 GB, left in place for the pin move).

## 4. The two 64-bit suites (step 3) [R: `cmp_run.py` against the expectation files of each run's own commit]

`changes,regressions,imported,edg,cwg,stdlib`, both configurations, `edgy` exit 0, once per tip (96 jobs; started 01:59 and 02:11 UTC, the box was uncapped).
- **Series tip `a338c80771`:** `edg_x86_64` 10 differences: `changes` NEW 8 (`GH-postfunc-c`, `-cls`, `-inherit`, `-inst`, `GH-postfunc`, `GH-reg`, `GH-result-name-unnamed`, `GH-result-name`: PASS--OUTPUT MISMATCH, the `(0xXX)` `.rto` suffix of GH #340 that `cerastes` already fixes), `cwg` `cwg1835` NEW and `cwg2881` ABORT -> ABORT--OUTPUT MISMATCH; `edg_x86_64_cp` 2 (`cwg1835`, `cwg2881`). That is exactly the pin's own set (the side-session note) [R].
- **Merge `53fc340af0`:** `edg_x86_64` 9: `GH-postfunc-subst-error` cases 10, 11, 14; the three coroutine tests (`pr106188`, `torture/lambda-04-templ-parm`, `torture/pr115905`); `edg/gnats/21769`; `cwg1835`; `cwg2881`. `edg_x86_64_cp` 6: the three coroutine tests, `gnats/21769`, `cwg1835`, `cwg2881`. **Exactly the known nine and six of that tip; none of them a `GH-spec-only` test; no new difference** [R]. (The per-suite file counts are not printed by `cmp_run.py`; the logs are in the box's `~/cerastes-edg-suites/runs/{suites64,merge64}/`.)
The merge took well under the three hours (an hour including both suites). Pin guard: `git merge-base --is-ancestor cerastes-ghost cerastes` is true [R].

## 5. cerastes against the series (F4, step 4) [R]

`m4.5f3-edg` (detached at `7deedf9e`, clean; the two probe edits saved as `build/m4.5f3/s2/edg-fork/probe-edits.patch` and discarded, the register-row edit applied once more for the IL dump and reverted), `build/cmake` against the fork worktree at the tip (the generated headers from my stock build), 56 s; the pin side is the same cerastes tree built against a fresh fork worktree at `f0ed5525af` (`build/cmake-pin`, removed afterwards).
- **Regeneration:** `scripts/regen_vpr.py ... -j 1` with the series' `cerastes` over the tests of `7deedf9e`: 10174 expected, written, 0 missing (368 s); `scripts/vprdiff.py` against the edg-backend's base `build/m4.5f3/s2/base/vpr`: **10174 identical, 0 differences**.
- **Rejection corpus:** `scripts/rejections.py ... -j 2`: 3491 runs, 5489 lines, **`diff` against `base/rejections.txt` empty**. `rejtexts.py`: 3491 files, **0 differences after the first line (the command) and the include path** (12 texts differ only in the `(declared at .../include/cerastes.h:N)` path: `m4.5f3-edg/include` against `m4.5f3/include`: the include path compiled into each binary).
- **Walker listings:** `build/m4.5f3/s2/edg-fork/cmpfe3.py` (pin build and series build of `cerastes-fe` of the same tree) over all 7130 `.c`/`.cpp` files of `tests/`: **0 differ** (listing and diagnostics, return code included; `series/cmpfe3-full.out`).
- Not run: `run_tests.py` (the walker goldens): needs the orchestrator's go; and `cerastes-vir-selftest`, which does not touch EDG.

## 6. The IL dump (item 5 of your message) [R]

Through `cerastes-fe` of `m4.5f3-edg` built against the tip with the probe row `{"ghost", "(D)", "r|v|s", RAF_NO_FLAGS}` (never committed, reverted), `build/m4.5f3/s2/edg-fork/il/g.cpp` (a model of the sequence class, constructors declared only, a lemma `lem(seq<int>, int)`, a ghost local `seq<int> a = seq<int>(1, 2)`, `lem(a, x)`, `lem(seq<int>(3), x)`):
`--cerastes_walk`: `attr [[cerastes::ghost]] on routine lem`, `on variable a`, and two `stmt stmk_expr ... attr [[cerastes::ghost]]` (the two lemma calls). `--il_display`: the variable `a` has `attributes:` (the mark), `storage_class: sc_auto`, `init_kind: initk_dynamic`, `dynamic:` an entry of kind **`dik_constructor`** with `routine: seq` (the explicit constructor) whose `variable:` is `a`; the `stmk_decl` statement is unmarked (`attributes: NULL`, `entities: a`) and the following `stmk_init` statement is unmarked and points to the same `dynamic_init`; both lemma-call statements carry the mark; the by-value argument has an `enk_temp_init`. So **the mark sits on the variable and the constructor initialization is reachable from it** (and from the unmarked `stmk_init`), as record 0074 item 14 (iii) and item 18's sweep need: a reader keys on `variable_is_spec_only` of the declared entity [R: `il/g.il`, 17687 lines].

## 7. Audit F: attack list as it stands

Predecessor's §7 item 3 (`internal/pending/m4.5f3/s1/reports/edg-fork-report-2.md`), plus report 1 §5 and report 2 §4, plus: (a) the C++ generator writes the arguments of a registered attribute, and an omitted spec-only entity named there is undefined in the output (a limitation of the generated code only; `names-ok` requires `DO_IL_LOWERING`); (b) the two kinds of test I got wrong (see §2): the auditor may run `edgy` over `changes/GH-spec-only` himself (`~/cerastes-edg-suites/run.sh <label> <commit> 64 96 changes/GH-spec-only`); (c) file-scope static/extern/thread_local ghost variables are accepted (clean under the freed-memory detector); (d) the reference or lemma-argument temporary with a non-trivial destructor (your ruling).

## 8. For the orchestrator

1. `cerastes` (fork) is at `53fc340af0`, unpushed: the owner pushes `git -C ~/Documents/compiler push cerastes-verifier cerastes` (and `cerastes-ghost` if wanted); the pin move (Part E) is `third_party/edg` -> `53fc340af0`, which needs the pin guard to find the commit (`fork-local` remote).
2. I changed `internal/upstream/attribute-registration.md` (§5.15: rows S7 to S12 and the merge, the type/storage rules, the test paragraph): uncommitted in the main worktree.
3. `run_tests.py` against the series needs your go (one runner).
4. Left in place (remove at the session end if you want): `~/cerastes-edg-suites/` on clang4 (11 GB); `build/m4.5f3/s2/edg-fork/` (bundles 200 MB, detector binaries, series outputs); `m4.5f3-edg/build/override*/`.
Removed: the temporary worktrees `merge-wt` and `wt-c0`, the pin stock build, the scratch dirs.
