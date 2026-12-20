# auditor-a report 1 (M4.6 session 8, Commit A: the driver's macOS `-D_FORTIFY_SOURCE=0`)

(Saved by the orchestrator from the auditor's hand-back, 2026-12-20 ~02:40Z; the auditor cannot write files. Probe
files: /tmp/claude-1000/s/725945654988/scratchpad/auditor-a/.)

**Verdict: BLOCKING, one item, not a soundness item.** The record's soundness argument holds (question 1: no
counterexample, probed). The blocker: the fix breaks the header check on macOS. Snapshot `dcf225ab`, frozen `frozen/a`.
Time 02:10Z to 02:24Z. Nothing run on macOS.

## Blocking
**B1 (fail closed, CI only). `check_vlibc_headers.sh` will fail on macOS after this commit.** [R]
`scripts/check_vlibc_headers.sh:52-55` drops only `-D__CERASTES__=*` from the probe words and passes the rest to
`$CERASTES_FE` (lines 68, 82); `cerastes-fe` refuses every `-D` of a reserved identifier (`src/driver/edg_args.cpp:67-71`,
`:170-178`, `:249-255`; no exemption in fe mode). Reproduced on Linux with `frozen/a/cerastes-fe` and the script's words
plus `-D_FORTIFY_SOURCE=0`: exit 2, "-D of _FORTIFY_SOURCE is not supported: it is a reserved identifier". [I] On macOS
the probe prints the word, so every header and `src/string.c` fails in `scripts/check.sh:121-125`. The record's sentence
"the command probe, whose words `check_vlibc_headers.sh` passes on, so the header check reads the same unfortified
headers" is false of the code. Fix (a) (recommended): the script also drops `-D_FORTIFY_SOURCE=*`; the header check then
reads the system's default (fortified) headers, which still exercises the parenthesized names; the record says so. (b)
`cerastes-fe` accepts the word on `__APPLE__` (widens the evidence binary's options; record 0011 item 2).

## Should fix
- **S1.** The property the argument rests on has no test: no file under `tests/` or the doc examples calls `memcpy`,
  `memset` or `strcpy` with a row or a member array as destination. Add must-fail pins with fitting twins (the probes
  below); replace "(to be confirmed by the audit of this amendment)" with the evidence.
- **S2.** "That is sound" covers the three calls only. Under cerastes on macOS `_FORTIFY_SOURCE` is 0; in the default
  native build it is 2 after any SDK header. [I] `#include <string.h>` then `int f(void) CERASTES_ENSURES(r, r == 0) {
  #if _FORTIFY_SOURCE > 0 return 1; #else return 0; #endif }` verifies on macOS after Commit A while the native build
  returns 1 (before Commit A both read 2). The class exists already: [R] `auditor-a/edgmacro.c` (`#ifdef __EDG__ return
  0; #else return 1;` with `ensures r == 0`) verifies on Linux today; [R] `gcc -O2` here predefines `_FORTIFY_SOURCE 3`,
  EDG does not. The docs name only `__CERASTES__` as such a macro (`verifying.adoc:1264-1265`). Not determined: whether
  any record accepts this class for other names. Settled by an owner decision: refuse a verified file's own text that
  names `_FORTIFY_SOURCE`, or state the residual in the record and on the page.
- **S3.** The macro-channel rule treats the driver's define as a program macro: `src/backend/macro_channel.cpp:87-98`
  (`is_program_defined`) exempts only `__CERASTES__` among command-line macros (record 0011 item 4). If an SDK or libc++
  header expanded `_FORTIFY_SOURCE` outside an `#if`/`#elif` line, the unit would be refused (`program_macro_in_system_file`,
  "defined on the command line"). [I] The known uses are `#if` lines; not run on macOS. Say it in the record; leaving it
  is safe.
- **S4.** No `platform: macos` pin for the routes that turn fortification back on (`#define _FORTIFY_SOURCE 2`,
  `#undef _FORTIFY_SOURCE` before `<string.h>`, each with a `memcpy` call: `call_without_contract` at the call; N1's
  warning on the first).

## Notes
- **N1.** [R] `auditor-a/redef.c`: a source `#define _FORTIFY_SOURCE 0` then `2` gives EDG warning `#47-D: incompatible
  redefinition of macro`, not an error; the last definition wins.
- **N2.** What is verified also differs from the native build on Linux with `gcc -O2` ([R] gcc 15.2.0 predefines
  `_FORTIFY_SOURCE 3`; clang-21 -O2 does not). [I] The same argument covers glibc's fortified build. The paragraph should
  not imply Linux never differs.
- **N3.** The bounds-safety branch of `<secure/_string.h>` and `<secure/_strings.h>` (`bcopy`, `bzero`) are not
  described; neither has a contract (vlibc has only `stdlib.h` and `string.h`).
- **N4.** [R] A global row as destination (`memset(g[1], 0, n)`) is refused with `byte_range` at the call. Fail closed.
- **N5.** `verifying.adoc:332-336` (working tree): "When cerastes verifies a file it defines `_FORTIFY_SOURCE` as 0"
  reads as unconditional (macOS only) and omits S2's consequence.

## Answers
1. **Right for `memcpy`, `memset`, `strcpy`; a cerastes range cannot extend past the innermost array of its first
   element.** [R] record 0060 lines 122, 184: every range atom carries `offset_of(p) + n <= len(block_of(p))`; [R] 0064
   lines 360-366: each row and each member array is a block of its own with its own length; [R] 0075 item 12: a
   byte-range argument is a pointer to plain `char`, so the block is the innermost array; [R] Apple's headers as
   fetched: `memcpy`/`memset` object size type 0, `strcpy` type 1 at level 2. [R] Probes (C23, frozen/a): each over-size
   call fails `permission` at its own line and nowhere else, each fitting twin verifies: `strcpy(m[0], ...)` of `char
   m[2][4]` (8 over, 4 fit); `strcpy(s.a, ...)` of `struct { char a[4]; char b[4]; }` (8/4); `char *p = m[0];
   memcpy(p, src, n)` (8/4); `memset(s.a, 0, n)` (8/4); `memset(v[1].a, 0, n)`, member `char a[3]` (4/3); `memset(s->a, 0,
   n)` under `owns(*s)` (5/4); `memset(p + 4, 0, n)` of `malloc(8)` (5/4); `memset(c[1][2], 0, n)` of `char c[2][3][5]`
   (6/5). Files `auditor-a/over.c`, `fit.c`, `over2b.c`, `fit2b.c`. No pre-existing unsoundness and no gap. [I] No case
   where the compiler's object size is smaller than the cerastes block.
2. **Nothing changes on Linux or WSL.** [R] probe words hold no FORTIFY word; differ from frozen/base only in the
   `--sys_include` path; `strings frozen/a/cerastes | grep -c FORTIFY` = 0.
3. **Every route found is fail closed, except S2.** [R] `-D_FORTIFY_SOURCE[=2]`, `-D _FORTIFY_SOURCE=1`,
   `-D_FORTIFY_SOURCE(x)=1`, `-D__OPTIMIZE__=1`, `-D_USE_FORTIFY_LEVEL=2`, `-U_FORTIFY_SOURCE`, `--define_macro=...`: each
   refused (exit 2). [R] `auditor-a/chk.c`: direct calls of the three `__builtin___*_chk` get `call_without_contract`. [I]
   A program's `#define`/`#undef` before the header therefore ends at those refusals on macOS; after the header both
   builds read the same text. [R] `__OPTIMIZE__` is read by neither Apple header given. [I] C++ via `<cstring>`: no native
   fortification.
4. **Not true in the new text:** B1's sentence; the open "to be confirmed" (S1); the scope of "that is sound" (S2); the
   Linux/macOS line (N2). True as read: the placement (`verify_main.cpp:490-499`, `:651-658`); the two call sites of
   `build_edg_command` (`:680`, `:951`); the object-size modes; none of the other names has a contract.

## Not checked
Anything on macOS; Apple's `<_types.h>`, `<_string.h>` (session 7's reading), `<secure/_stdio.h>`; Apple's library
side (`__memcpy_chk`, `__strcpy_chk`: from memory Apple's `strcpy` checker may also abort on overlap, which the
contracts exclude; not determined); `lower.cpp`'s shape row for every range atom (the probes stand in); C++20 for the
probes; an array-of-rows range parameter; a `void *` round trip from a non-`char` pointer; a walker or IL golden on
macOS through `cerastes-fe`; whether the PR tier runs the "edg configuration" step. The frozen `cerastes-fe` cannot start
EDG from the frozen directory (#1696, `lib/predefined_macros.txt` missing); B1's refusal comes before EDG starts.
