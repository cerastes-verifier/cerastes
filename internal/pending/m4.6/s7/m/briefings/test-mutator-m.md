# test-mutator-m (M4.6 session 7): Part M's tests (record 0075 item 17), writing phase

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s7`). Role `test-mutator-m`: report
`$S/test-mutator-m-report-<k>.md`, state `$S/test-mutator-m-state.md`, scratch `$S/test-mutator-m/`. **Machine share
now: 1 (native compiles and no-Silicon probes on `$S/frozen/base/` only); no `run_tests.py` until the orchestrator says
Part M is frozen.** Your files: `tests/` (new files only in this phase; `tests/viper-smoke/memory/s61_e_*` included),
the harness tables if a new test needs a line there. Never edit an existing test's `expect:` line.

**Why.** C23 5.1.2.3.2 (2): when `main` is defined with `int argc, char *argv[]`, `argc` is nonnegative, `argv[argc]`
is a null pointer and `argv[0 .. argc)` point to strings that live for the whole program. Record 0075 item 17 (read it
all: `internal/decisions/0075-chars-and-strings.md`, about lines 715 to 747, with "The load of `argv[i]`") makes
`main(int argc, char **argv)` (and `char *argv[]`) the entry: `program_start` gives `0 <= argc`, a read share of
`argv[0 .. argc]` (not a write share), `argv[argc] == NULL`, each `argv[i]` below `argc` non-null and well formed, and
that its block lives (`ARGV_LIVE`), and nothing about what `argv[i]` points to: `argv[i][j]` fails `permission` ("the
argument strings are not modelled"). Any other parameter list of `main` is refused (`unsupported_declaration`); a
`requires` on `main` and a call of `main` stay refused. Encoder and VIR designs are being written now
(`$S/design-m-encoder.md`, `$S/design-m-vir.md`): read them when they appear and align your expectations.

**Write** (about 20 files plus the pins below; the plan's §6: `tests/memory/main_args_*.c`, twins and pins in
`tests/memory/negative/`; both modes, C23 and C++20, where the harness runs both, a `.cpp` spelling where C++ differs),
each file's header in `tests/README.md`'s grammar with its `// Pins:` line naming record 0075 item 17:
- positives: the entry with globals (and a global read after `program_start`); a loop counting the non-null `argv[i]`
  below `argc` with its invariant; `check(argv[argc] == NULL)`; `char *argv[]`; `argv[i]` loaded into a local and
  compared with `NULL`; `argc` as a loop bound with the result returned; unnamed parameters if edg-backend-m's design
  accepts them;
- twins (one error, one line, one cause each): `argv[argc + 1]` read; a store to `argv[0]` (`permission`: a read
  share); `argv[0][0]` read (`permission`); `check(argc > 0)` (not given: fails); a loop invariant that overstates;
  vacuity (`check(0)` after a well-formed start: must fail, so `program_start` is not vacuous);
- pins: `main(int argc, char **argv, char **envp)` (`unsupported_declaration`, M8), `main(int argc)`,
  `main(long, char **)`, and whatever else edg-backend-m's design refuses; a `requires` on the new `main`;
- the advisor's pins, whichever way they fall (verify, fail at a row, refused): `argv` passed to a helper that loads
  `argv[i]`; `argv[i]` stored in a global (or a structure member) and reloaded in another function; `argv++` then
  `argv[0]`; `argv` passed to a `reads_range(argv, argc + 1)` callee; each with home M8 in its header if it stays
  refused or fails;
- `tests/viper-smoke/memory/s61_e_*.vpr`: S61 (e)'s five fixtures (`internal/pending/m4.6/s1/s61/fixtures/`) enter as
  the encoder's own Viper of the matching tests (as Part B's `s61_a_*` did: see their headers), regenerated after the
  freeze with `scripts/regen_vpr.py`; write the list now (fixture -> test), enter them after the freeze.
Pre-register each `expect:` line before any run; after the first run a correction is allowed only with its reason in
the header (question 160). Report 1 when written (the list with each expectation, `run_tests.py --check-headers` on the
new files, native `gcc`/`clang` compiles clean), and hand back; the orchestrator resumes you for the run on the frozen
Part M build and the `viper_mutate.py` lane.
