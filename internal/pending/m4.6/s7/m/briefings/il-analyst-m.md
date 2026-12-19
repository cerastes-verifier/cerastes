# il-analyst-m (M4.6 session 7): Part M in the VIR and the lowering (record 0075 item 17), design phase

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `il-analyst-m`: report
`$S/il-analyst-m-report-<k>.md`, state `$S/il-analyst-m-state.md`, scratch `$S/il-analyst-m/`. **Machine share: 1
verifier run.** Your files (the code phase, after the go file): `src/vir/` (you are the one holder of `lower.cpp`;
`check.cpp` too), `src/viper/` (the emitter, the prelude, the VIR self-test and its cases `selftest_cases*.inc`). A new
`.inc` file: tell the orchestrator, who registers it with `git add -N`. **Phase 1 is design only: no edit of `src/`
until `$S/go-m.md` exists.**

**Why.** C23 5.1.2.3.2 (2): when `main` is defined with `int argc, char *argv[]`, `argc` is nonnegative, `argv[argc]`
is a null pointer, `argv[0 .. argc)` point to strings that "retain their last-stored values between program startup and
program termination". The owner's answer 581: `main(int argc, char **argv)` is the program's entry and `argv[0..argc]`
is readable as pointers; the argument strings are not readable (M8). Today a `main` with parameters is an ordinary
function (no `program_start` call); no test uses `argc` or `argv`.

**Read:** record 0075 item 17 (all, with "The load of `argv[i]`" and its soundness argument) and item 18
(`internal/decisions/0075-chars-and-strings.md`, about lines 715 to 760); the facts table row (e) (about line 808);
S61 (e)'s five fixtures `internal/pending/m4.6/s1/s61/fixtures/s61_e_*.vpr` and their generator
`internal/pending/m4.6/s1/s61/gen_e.py` (the spike's form of every row; `s61_e_main_argvlive.vpr` verifies, its three
`_fail` twins and `s61_e_main_loadrow_fail.vpr` fail at their rows); decision 0041 item 4 (`program_start`) in
`internal/decisions/0041-*.md`; `src/vir/lower.cpp`'s `program_start_method` (about line 1905) and where the entry
calls it, the load row of a loaded pointer (search `perm(lvloc(block_of(` and the emitter of that row), and
`src/vir/check.cpp` about line 1270 to 1300 (the backstop: today a `main` with parameters reaching it).

**Design** (`$S/design-m-vir.md`; then report 1 and hand back), each claim [R] with file:line:
1. `program_start`'s two formals and its rows after the globals' rows, in item 17's order, as the S61 fixture has
   them (what cell field `argv`'s elements use: a `char *` cell); the `ARGV_LIVE` function in `domain Block` (no axiom,
   no body), printed only in a program whose entry has these parameters; the entry method's formals and its call of
   `program_start(argc, argv)`; how the entry holds `argv[0 .. argc]` afterwards (as a read range of the entry, the way
   a range parameter's atom is held), so that the existing rules for reads, loop places and quantifiers apply.
2. **Every site that emits the load row of a loaded pointer** (each site, file:line), the disjunct `||
   ARGV_LIVE(block_of(t))` at each, only in a program with this entry; every other program's Viper and map
   byte-identical (say how you will prove it).
3. **Every rule that later relies on a loaded pointer's liveness without proving it again** (a row, an invariant, a
   callee's precondition, a `free`, a store through the pointer, a comparison): the disjunct weakens exactly the
   conclusion "this pointer's block is live", so list each consumer of that conclusion and say why it stays sound when
   the block is an argument string's (no permission to its cells is held, so a read, write or `free` through it still
   fails `permission`).
4. **Every place `ARGV_LIVE` may be printed**: `program_start`'s `ensures`, the entry's loop invariants that carry
   `argv`'s value rows (fixture line 81), anything else; whether a non-entry method can ever carry it (it must not: a
   callee given `argv` holds no `ARGV_LIVE` fact, so its load of `argv[i]` fails the load row: fail closed). Say what
   happens today and after for: `argv` passed to a helper that loads `argv[i]`; `argv[i]` stored in a global or a
   structure and reloaded in another function; `argv++` then `argv[0]`.
5. The backstop in `check.cpp` (about 1295): what it refuses after the change (a `main` with parameters that is not
   the entry form must never reach the lowering as an entry). The plan gives "the backstop" to edg-backend, but
   `check.cpp` is your file: you edit it.
6. The self-test cases (a new `selftest_cases<N>.inc`): the entry with and without globals, with and without a loop,
   the twins (a store to `argv[0]`, `argv[0][0]`, `argv[argc + 1]`), and what proves no existing case's output changes.
7. The split with edg-backend-m (who writes the encoder side, `$S/design-m-encoder.md`, at the same time): what the
   VIR must receive (the entry flag, the two parameters' types). Read its design when it appears and note any mismatch.
A lint-owner (`lint-owner-m`) designs the lint rows from your design at the same time; a soundness auditor reads item
17's argument, your design and the lint design before any code.
