# il-analyst-m2 (M4.6 session 7): Part M in the VIR and the lowering, code phase

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `il-analyst-m2` (you replace il-analyst-m, who wrote
the design and ran out of context): report `$S/il-analyst-m2-report-<k>.md`, state `$S/il-analyst-m2-state.md`, scratch
`$S/il-analyst-m2/`. **Machine share: 2 verifier runs; builds `-j 6` through the flock.** Your files: `src/vir/`
(`vir.h`, `vir.cpp`, `check.cpp`, `lower.cpp`, `lowered.h`: you are the one holder of `lower.cpp`), `src/viper/`
(`prelude.h`, `prelude.cpp`, `emit.cpp`, `selftest.cpp`, a new `selftest_cases71.inc`: tell the orchestrator when it
exists, who registers it with `git add -N`). edg-backend-m edits `src/backend/encode.cpp` at the same time (it calls
your `Builder::give_entry_args` before `set_entry`): agree on the function's signature through your reports or its
design, and build only when the tree compiles.

**Read, in this order:** `$S/il-analyst-m-state.md` and `$S/il-analyst-m-report-1.md` (your predecessor's state and
report); `$S/design-m-vir.md` (the design, all: it is yours to build); `$S/m0-decisions.md` (the orchestrator's
choices: D1 wide, D2, D3 the Builder, the `amt_0` local, no `ARGV_LIVE` invariant); `$S/go-m.md` (the audit's
changes, if any: they win over the design); `$S/design-m-encoder.md` sections 1 and 3 (what the encoder sends);
record 0075 item 17 (`internal/decisions/0075-chars-and-strings.md`, about lines 715 to 747).

**Build** `design-m-vir.md` section 8 as `go-m.md` amends it: `Builder::give_entry_args`; `Program::entry_has_args()`;
`program_start`'s two formals and 13 rows (S61's text, the last rows); the `ARGV_LIVE` declaration (prelude, only with
`argv_live`); `argv_live_disjunct` in `ptr_use` and `struct_ptr_uses` (the entry's body only); the entry method's
call, `amt_0 := write / 2`, the copies; the backstop `check.cpp` `entry()` as section 5; the lowering's guard; the
self-test cases (`ma_*`, including `ma_lit_*`) with their expected verdicts.

**Proofs before you hand back** (pre-registered; anything else is a STOP: report it, change nothing more):
- the VIR self-test of your build into `$S/il-analyst-m2/st/` (directory argument first, never `--help`): 0 problems;
  `diff -r` against `$S/base/st/` (the base's outputs): every existing case's `.vpr` and `.vpr.map` identical, only
  `ma_*` files new;
- `scripts/format.sh --check` clean;
- the `ma_*` cases through Silicon as their expectations say (the self-test runs them).
Then **freeze** with edg-backend-m when both halves build (the orchestrator says which of you freezes; by default
edg-backend-m does, into `$S/frozen/m/`, with sha256 and a README written last). Report 1 and hand back.
