# The side session of 2026-12-18: file queries the program steers (record 0075 item 10 (l), question 647)

Evidence for record 0075 item 10 (l). Branch `side-has-include`, based on `main` `cfe85aa1`; the EDG pin `f6ef17b29e`
unchanged.

## The front end's records (gdb over `build/cerastes-fe`, a Debug build)

`dump.py` is a gdb command (`dumpinv`) that walks `il_header.root_macro_invocation_record_block` at `back_end` and
prints each record: index, parent, macro, start (seq, column), end (seq, column), physical file and line. Run as

    gdb -batch -x dump.py -ex 'break back_end' -ex run -ex dumpinv --args build/cerastes-fe <the cerastes-fe.sh options> <file>

(the options are `scripts/cerastes-fe.sh`'s: `--clang_version=…`, one `--sys_include=` per scraped directory).
Found (C23 and C++20):

- `paste.c`: `#define H(x) __has_##x`, `#if H(include)(…)`: record `__has_include`, parent `H`, start at H's
  definition (the column of `__has_`); `#define W __has_include(…)`, `#if W`: `__has_include` under `W`, start at W's
  definition; the written `#if __has_include(…)`: a root record at its own position.
- `ops.c`: `__has_embed` and `__has_include_next` the same way; `CAT(__has_, include)`: start in the argument text;
  an `#elif` after a false `#if` has its record, one after a taken group has none; `int q = H(include)(…)` in code
  has its record (the front end evaluates the operator outside `#if` in clang mode).
- `cxx.cpp`: the same in C++20, `__has_embed` included.
- `dmac.c` with `-DHAVE=__has_include("dmac.c")` and `-D'P(x)=__has_##x'`: the operator's record has no position
  (seq 0), its parent is the invocation in the program's text.
- `argc.c` with `--sys_include=sysd` (`sysd/sysh.h`): a program macro in the operand of a system header's own
  `#if __has_include(PROGHDR)` is a root record made before the operator's, inside the operator's extent
  (start .. end); through a system macro's parameter (`SYS_HAS(PROGHDR)`) it is a child of that macro's record,
  a sibling of the operator; a program macro `CFG` tested in the system header's `#if` that forms the operator by
  pasting is the operator's ancestor.

EDG (`third_party/edg/src/macro.c`): the special-macro branch evaluates `__has_include`/`__has_include_next`
(`scan_has_include`) and `__has_embed` (`scan_has_embed`) and falls through to `register_macro_invocation` (the
object-like path, `if (is_macro_call)`), so the record is made after the operand is read; the only removals
(`revert_macro_invocation_record`, two callers) are on the Microsoft preprocessor's paths, which `cerastes verify`
never takes (it refuses every option it does not know and passes `--clang_version`).

## `cerastes verify` (the side session's build, and the base: session 6's frozen `cfe85aa1` binary)

The program-text probes (r1 to r6, kept as the pins `tests/memory/negative/lit_reject_has_*pasted*.c` and
`lit_reject_has_include_cmdline.c`): every one is refused at the line that evaluates the operator with the change, and
accepted on the base (it reached Silicon). The written form inside a macro (`#define W __has_include(…)`, `#if W`) is
still reported once, at the `#define` (the scan's place).

`ctr/`: the system-header routes, which no repository test can hold (no header that cerastes reads has these shapes).
`ctr.sh <worktree> <binary>` runs `run.sh` in a root container of `cerastes-s5:runner` (session 5's recipe,
`internal/pending/m4.6/s5/fix-evidence/ctr.sh`) that copies `sys/cerastes_probe_*.h` into the container's own
`/usr/include` and verifies `p_a.c` to `p_e.c` in C23 and C++20 through the regeneration hook (no Silicon):

| probe | shape | base (`probe-base.out`) | the change (`probe.out`) |
|---|---|---|---|
| a | `#define PROGHDR …` before a system header's own `#if __has_include(PROGHDR)` | accepted | refused at PROGHDR's `#define` |
| b | the same through a system macro's parameter, `PROBE_SYS_HAS(PROGHDR)` | accepted | refused at PROGHDR's `#define` |
| c | a program macro `PROBE_CFG` that pastes the operator, tested in a system header's `#if` | accepted | refused at PROBE_CFG's `#define` (the line where `P` is invoked) |
| d | a system header's own evaluations: written, through its own macro, its own macro in the operand | accepted | accepted |
| e | a system macro `PROBE_SYS_HAS_E(<stddef.h>)` invoked in the program's own `#if` | accepted | refused at the program's `#if` |
| f | Audit 1, issue 2: `#define PROBE_SYS_ALIAS __has_include`, `#if PROBE_SYS_ALIAS(PROGHDR)` | accepted | refused at PROGHDR's `#define` |
| g | Audit 1, issue 1: (a)'s header, `#define PROGHDR "p_g.c") \|\| (0` (the program supplies the `)`) | accepted | refused at PROGHDR's `#define` |
| h | Audit 1, issue 1: `#define PROBE_SYS_ARGS (PROGHDR)`, `#if __has_include PROBE_SYS_ARGS` | accepted | refused at PROGHDR's `#define` |

The base runs mount the side worktree at the base binary's configured path (the same commit and pins).

## Audit 1 and the repair

`auditor-report-1.md` (the soundness-auditor, read-only, on the first cut): two fail-open routes, (g)/(h) and (f) above. The
first cut bounded an own-root operator's operand by the record's `end`, which is the original position of the `)` and lies in
a macro's `#define` when a macro supplies it (the auditor's dumps: `end` before `start`); and it took only the root's subtree
for a nested operator, while an operand read from the text after the root's expansion is a root of its own recorded between
the root and the operator. The repair (record 0075 item 10 (l) as amended): an own-root operator's operand is the run of
records before its own whose roots lie at or after its name, with no upper bound; a nested operator's records are every
record from its root to it. Mutation check of the pins (`tests/memory/negative/lit_reject_has_include_sys_*.c`, which hold
probes (a) to (c) and (e) to (h) through the system fixture): putting the `end` bound back lets `_sys_operand_paren` and
`_sys_args` reach Silicon; taking the subtree only lets `_sys_alias` reach Silicon; every other pin still refuses.

## The system fixture

`--cerastes_verify_selftest=system_fixture` (record 0075 item 10 (l)): `scripts/testdata/system_fixture/include` is a system
directory for the tests (the ordinary compilers get it as `-isystem` for a test that names it). The probes above are the
repository tests `tests/memory/negative/lit_reject_has_include_sys_*.c` and `tests/memory/lit_has_include_sys_own.c` (with
its error twin); `scripts/test_run_tests.py`'s `SystemFixtureTests` pins the option.

## Re-read 2

`auditor-report-2.md`: the repair holds against every variant tried (the fixture's headers, `-D` macros, a `)` from one or
two macros, symlinks, the primary file); the option trusts only its compiled-in directory; no real libc++, glibc or clang
header is refused (78 headers, both modes). One more route: a system header whose last token is the bare operator name, the
operand written as text in the includer (no record). Closed by reading the operator record's end (in a verified file: steers;
an own root's end unknown, before its name or in another file: steers) and pinned by `lit_reject_has_include_sys_tail.c`
(fixture `sysfix_has_tail.h`, included inside a `return`): with the check removed the pin reaches Silicon in both modes.

## The full check

`full-check.txt`: `check.sh` at `9453aa23` on clang4 (24 jobs, the long tier), red on one Silicon timeout
(`tests/vlibc/negative/string_memcpy_string_wrong.c`, C++20; its Viper the base's, 82 s on a rerun), and the steps after
the tests run by hand on the same build, all green.
