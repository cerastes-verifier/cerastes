# Auditor report 1: record 0075 item 10 (l), file queries read from the macro invocation records

Worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/side-has-include`, branch `side-has-include` on `cfe85aa1`, EDG pin `f6ef17b29e`, uncommitted diff. Read-only audit; nothing in the repository was edited (this file is in the ignored `build/`).

## Verdict

Not ready. Two fail-open routes remain, both for a program macro in the operand of an operator that a system header evaluates, which the record says is refused. Every route that starts in the program's own text is closed: I found no way round those. No crash or silent skip found. The dedupe is sound.

Reach of the two routes: they need a system header that passes a macro the program can define to the operator. None of the libc, libc++ or clang headers on this machine does (grep of the driver's system directories); the only ones here are LLVM's `TargetPassRegistry.inc` (llvm-22 and llvm-23). The usual idiom (`#if __has_include(USER_CFG)` then `#include USER_CFG`) is the exposed case (derived, not run): when the file is absent the `#include` line is skipped, so record 0011 item 4 reports nothing, (l) is evaded, and the program is accepted with the "absent" branch; when the file is present it is refused. The verdict then depends on the file.

## Issues

### 1. BLOCKING: the operand scan trusts `end`, which the program can move

`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/side-has-include/src/backend/macro_channel.cpp:844-870`

- The operand of an own-root operator is taken as the records just before it whose root lies in `[op->start, op->end]`.
- EDG sets `end` to the *original* position of the token that is current when the operator returns (`third_party/edg/src/macro.c:6554-6556`), which is the `)` read with macro expansion on (`macro.c:5544`). `il_def.h` documents `end` as an "original location" (`third_party/edg/src/il_def.h:17534`).
- When a macro supplies the `)`, `end` is in that macro's `#define` line. A program macro is defined before the header that uses it, so `end < start`, the range is empty, the backward loop stops at `k - 1`, and the program's macro is never examined.

Reproducer (the record's own probe (a) shape, `#if __has_include(PROGHDR)` in a system header):

```c
#include <cerastes.h>
#define PROGHDR "p_a2.c") || (0
#include <cerastes_probe_a.h>
int f(void) CERASTES_ENSURES(r, r == PROBE_A) { return PROBE_A; }
```

Evidence:
- **Record dump** (gdb with the session's `dump.py`, through `scripts/cerastes-fe.sh --c23 --sys_include=<scratch>/sysd`), probe `/tmp/claude-1000/s/002743981189/scratchpad/audit/e1.c`:
  - `1 parent 0 PROGHDR seq 3 col 19`
  - `2 parent 0 __has_include seq 3 col 5 end 1 23` (end is in `e1.c` line 1, the `#define`)
  - `__has_embed` behaves the same (record 4, `end 1 23`).
  - With the plain `#define PROGHDR "e0.c"` the end is `3 26`, on the operator's line.
- **`cerastes verify` on a real system header**, `/usr/include/llvm-22/llvm/Passes/TargetPassRegistry.inc:20` (`#if !__has_include(GET_PASS_REGISTRY)`), C23 and C++20, files `l3.c`, `l4.c`, `l6.c` (and `.cpp`) in the same scratch directory:
  - `#define GET_PASS_REGISTRY <stddef.h>`: the (l) error is reported, at the `#define`.
  - `#define GET_PASS_REGISTRY <stddef.h>) && (1`: the (l) error is absent.
  - `#define RP )` with `<stddef.h> RP && (1`: absent as well.
  - The absent runs are still refused, but only by `program_macro_in_system_file`, because this header also uses the macro on its `#include` line 60.
- **Not run**: end-to-end acceptance. It needs the container with `cerastes_probe_a.h`. Predicted for the reproducer above: exit 3, "Silicon did not finish", in both modes.

Related:
- The same defect covers a system shape `#if __has_include SYS_ARGS` with `#define SYS_ARGS (PROGHDR)` (dump `b1.c`, record 10: `end 9 26`, the `#define SYS_ARGS` line).
- A command-line `)` gives `end.seq == 0`, and the fallback at 845-850 does catch it (`l5.c` with `'-DGET_PASS_REGISTRY=<stddef.h>) && (1'` is refused). That fallback covers only the name's own physical line.

### 2. BLOCKING: the forward scan assumes a root's subtree is contiguous, and the operand breaks it

`macro_channel.cpp:873-889`, comment at 837-840.

- When the operator's name comes from an expansion but its parentheses are in the source line (or in another macro), the operand's invocations are separate roots recorded between the root and the operator (`macro.c:6138`: a name in the current source line has no parent).
- The scan stops at the first of them. It reaches neither the operand nor the operator, and the operand scan at 842 runs only for an own-root operator.
- The rule as written has the same hole: it counts the parentheses only "for an operator that is its own root".

Reproducer (system header, then program):

```c
#define PROBE_SYS_ALIAS __has_include
#if PROBE_SYS_ALIAS(PROGHDR)
#define PROBE_F 1
#else
#define PROBE_F 0
#endif
```
```c
#include <cerastes.h>
#define PROGHDR "p_f.c"
#include <cerastes_probe_f.h>
int f(void) CERASTES_ENSURES(r, r == PROBE_F) { return PROBE_F; }
```

Evidence (dump of `/tmp/claude-1000/s/002743981189/scratchpad/audit/b1.c` with `sysd/sysh_b.h`):
- `1 parent 0 SYS_ALIAS`, `2 parent 0 PROGHDR`, `3 parent 1 __has_include`.
- With `#define SYS_ARGS (PROGHDR)` and `#if SYS_ALIAS SYS_ARGS`: `4 SYS_ALIAS`, `5 parent 0 SYS_ARGS`, `6 parent 5 PROGHDR`, `7 parent 4 __has_include`.
- By the code, members are `{SYS_ALIAS}` only, so the evaluation is not steered and is accepted. `PROGHDR` sits on a system `#if` line, which record 0011 item 4 exempts.
- **Not run** end to end (needs the container). Derived from the dump and the code.

### Suggested repair for 1 and 2 (back end only)

- Own-root operator: take the maximal run of records just before `k` whose root starts at or after the operator's name. Use no upper bound from `end`. A root with `seq == 0` in that run counts as steered instead of ending the run.
- Non-root operator: take every record with index in `[root, k]`, whatever its root, then continue after `k` while the root matches. Everything recorded between a root and an operator nested in it belongs to that expansion or to the operand.
- Neither change refuses a system header's own evaluation: probe (d)'s line and the real headers below stay accepted by the same reasoning.

### 3. SHOULD FIX: the system-header half of the rule has no repository test

Invariant 2. The new tests pin only evaluations rooted in the program's text. The operand route, the system macro's parameter, the program macro in a system `#if`, and the system macro invoked by the program rest on one container run (`internal/pending/side-has-include/ctr/probe.out`). Both blocking issues sit there. A system-fixture self-test hook, like `library_fixture`, would let the suite hold probes (a) to (e) and the two reproducers above.

### 4. SHOULD FIX: text that is false (question 5)

- `internal/decisions/0075-chars-and-strings.md:335`: "a root operator's record carries the end of its parentheses". False when a macro supplies the `)` (issue 1).
- Same file, item (l): "a macro of the program in the operand of a system header's own operator (`__has_include(PROGHDR)`, directly or through a system macro's parameter)" is refused. False for issues 1 and 2.
- Same file, line 299: "**Closed by (l)**". Not yet.
- `macro_channel.cpp:839-840`: "the tree is recorded depth first, so they follow the root until the first record of another root". False (dump `b1.c`).
- `src/backend/macro_channel.h:26-31` and `doc/modules/ROOT/pages/verifying.adoc` ("one that a macro of yours forms or names inside a system header's own condition"): overclaim until 1 and 2 are fixed.
- `internal/pending/side-has-include/README.md`: "inside the operator's extent (start .. end)" holds for a plain operand only.
- Minor: "a macro of the program (… a verified file's …)". The code excludes macros defined in library files and `__CERASTES__` (`macro_channel.cpp:89-104`).
- Minor, not determined by a run: item (h)'s "system and library files keep theirs", and the `Pins:` lines edited in this diff ("System and library files are not scanned"). By the code a library file is scanned (`src/backend/annotation_checks.cpp:1990-2003`) and is verified text for (l), so a library header's operator is refused. A library fixture header holding the operator would settle it.

### 5. NOTE: the binary is older than the sources

`build/cerastes` is from 11:24:01 and the backend objects from 11:23:48 and 11:23:50; `macro_channel.cpp` and `annotation_checks.cpp` were written at 11:30:12-13. `scripts/format.sh --check` passes now, so this is probably a formatting pass, but I could not confirm it without building. All my runs used the 11:24 binary. Rebuild before the final check.

### 6. NOTE: a refusal with no position

`l5.c` with `-DGET_PASS_REGISTRY=<stddef.h>` prints the (l) error with no file or line (invariant 7). The program's `#include` line of the system header would be a place.

### 7. NOTE: the dedupe hides a second evaluation on the same `#define` line

`d1.c`: `#define H2(x) __has_include("nope2.h") + __has_##x`, then `#if H2(include)("nope.h")`. Only the written operator on the `#define` is reported; the pasted one shows after the first is fixed. No soundness effect.

### 8. NOTE: smaller observations

- `within` compares columns, and `a_column_number` is `unsigned short` (`third_party/edg/src/basics.h:862-863`), so a line longer than 65535 columns would misorder. The line would be a system header's; not steerable by the program.
- `check_preprocessor_operators` returns early when `il_header.primary_source_file` is null (`annotation_checks.cpp:2374-2378`), before the (l) call at 2679. Unreachable for a real unit.
- Outside this diff: a system header's own `__has_include(<x.h>)` is answered through the `-I` directories too, since the front end keeps one search list. I did not examine this further.

## The five questions

**(1) Can an evaluation influence the translation without a refused record?** Yes, issues 1 and 2. Otherwise no:

- **Other evaluation paths**: none. `scan_has_include` and `scan_has_embed` are called only at `macro.c:6387` and 6408; `header_can_be_found` only from `scan_has_include`. Only three names are registered (`macro.c:12578`, 12589, 12597).
- **Records never made**: none after an evaluation. `is_macro_call` stays true on that branch and the record is registered at `macro.c:6547`. The strict-mode branches that skip registration also skip the evaluation.
- **Records removed**: only `macro.c:7386` (needs `microsoft_bugs && !ms_std_preproc`, line 7372) and 8302 (needs `check_expansion_for_recursion`, set only under `ms_compat && !ms_std_preproc`, 6052-6105). `build/cerastes --cerastes_dump_configuration` shows `DEFAULT_MICROSOFT_MODE 0`, `DEFAULT_MICROSOFT_COMPATIBILITY 0`, `DEFAULT_MICROSOFT_EXTENSIONS 0`. Those flags are set only in `cmd_line.c`, and the driver refuses unknown options (`src/driver/verify_main.cpp:302-306`). The record's claim holds.
- **Configuration in effect**: `RECORD_MACRO_INVOCATIONS 1`, `MACRO_INVOCATION_TREE_IN_IL 1`, `EXTRA_SOURCE_POSITIONS_IN_IL 1`, `FULLY_RESOLVED_MACRO_POSITIONS 1`.
- **Skipped groups, `#elif` after a taken group**: accepted, not evaluated (`a4.c`).
- **`#include` line and stringized argument**: refused (`i1.c`, `i2.c`). The check reads records, so the directive kind does not matter.
- **Command-line macros (seq 0)**: refused (the cmdline test in both modes, `l5.c`). A root with seq 0 is steered (`macro_channel.cpp:895`).
- **`defined`, `_Pragma`**: no evaluation of the operators, by reading (`macro.c:6271-6310`).
- **Operator inside another operator's operand**: found through its own record, by reading.
- **`end`, ordering in `within`, depth-first contiguity**: issues 1 and 2.

Real-header runs that behave as the record says:
- `a3.c`: `#define _POSIX_C_SOURCE (H(include)("nope.h") * 200809L)` before glibc `<features.h>` is refused at the `#define`. Control `a3b.c` is accepted.
- `s1.cpp`: libstdc++'s `_GLIBCXX_USE_TBB_PAR_BACKEND` invoked in the program's `#if` is refused at that line. Control `s0.cpp`, the header's own evaluations, is accepted.
- `s2.cpp`: `#define tbb nonexistent_dir` before that header is refused (the system macro's `<tbb/tbb.h>` is rescanned token by token). `s3.cpp`, `#define pstl …` against a directly written `<pstl/…>`, is accepted, which is correct.
- The `s*` runs used `--std=c++20 -I/usr/include/x86_64-linux-gnu/c++/15 -I/usr/include/c++/15`.

**(2) Can the dedupe skip an evaluation on a line the scan did not refuse?** No. `written_queries.insert` is immediately followed by `report_at(Diag::unsupported_expression, …)` in the same block (`annotation_checks.cpp:2473-2477`), and `report_at` drops only an identical entry (`src/backend/diagnostics.cpp:253-261`). A skip can happen only in a run that is already refused. A line-numbering mismatch between the scan and EDG could at worst hide a duplicate.

**(3) Skip or crash instead of refusing?** None found.
- A missing record, a placeholder on a parent chain, a parent that is negative or not before its child, or a chain deeper than the recorded depth all set `tree.problem` and end in `internal_inconsistency`, exit 3 (`macro_channel.cpp:728-759`, 946-951). Read, not triggered.
- Runs: `c1.c` (operator with no parentheses: front-end error), `c5.c` (nested macros and placeholders around the operator: refused, both modes), `c6.c` (two operators in code: both refused), `c7.c` (`<limits.h>`, `<stdint.h>`: accepted, both modes).

**(4) Does the file classification match the scan's?** Yes, in the fail-closed direction. `own_source_file` and `seq_in_verified_file` both use `is_system_file` with the run's configuration. A file with no name or one that cannot be resolved is verified text for (l). `is_program_defined` treats a macro with no position as the program's. The one difference is that library-file macros are not "of the program"; a root in a library file is still refused.

**(5) False text in the record?** Issue 4.

## What I reproduced and what I did not

Reproduced:
- The nine new program-text tests and the doc example, run directly with `build/cerastes verify … --cerastes_verify_selftest=silicon_timeout` in C23 and C++20. Every rejection is at its `expect:` line and tag, including the header pin and the `has_include_next` warning. The two `lit_has_paste_not_a_file_query` files pass every check before the prover.
- The README's record facts, with my own dumps.
- The configuration macros and the conditions on the revert paths.
- Invariant 1: the five modified tests change only their `// Pins:` line.
- Invariant 4: the diff emits no Viper.

Not reproduced:
- `ctr/probe.out` and `ctr/probe-base.out` (no docker), and the base binary's behaviour.
- `scripts/run_tests.py`, the doc build, `check.sh`.
- The `verified` and `postcondition` verdicts of the two prover tests (Silicon not run).
- End-to-end acceptance for issues 1 and 2.

All probe files are in `/tmp/claude-1000/s/002743981189/scratchpad/audit/`.
