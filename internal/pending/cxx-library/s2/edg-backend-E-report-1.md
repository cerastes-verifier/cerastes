# edg-backend-E, report 1: record 0011 (6) built. No flip beyond the settled test; one older unsound case found (1).
Diff: S/edg-backend-E/e.diff (13 files, `git apply` on w3 checked; two are new). Nothing in W, nothing committed.

## For the orchestrator
1. UNSOUND, older, not closed by (6): reserved names that only `-O` defines. `#include <stdio.h>` + `#ifdef _BITS_STDIO_H`
   verifies r == 1; g++-16 -O2 returns 2 (p/o2res.cpp; measured). Same class: `__isctype_f`, `_EXTERN_INLINE`, the fortify
   names (from the -O2 listing; not each run). State it in (6) "not closed", or list them (conditions only).
2. Pages: verifying.adoc ~1740-1743 ("__cpp_constexpr ... but for the four on the list") is now wrong. Not my file.
3. W's src/backend/late_checks.cpp fails `format.sh --check` as w3 has it (not touched by me).
4. Record text: the 13 `-O` names are rows of the table (group O) beside the 1215; table 1228; selftest 1750 -> 2784.

## What is built
- config_macros_measured.inc, written by scripts/config_macros_table.py (`--check`, in check.sh lint stage): I 967, F 19
  (equal to kept-I/kept-F), O 13, and the 405 spellings. Per row: languages, where (everywhere, conditions, code).
- 13 `_WIDTH`/`ATOMIC_*` aliases not followed; `__cpp_concepts` in code alone; `-O` names in `#if`-family lines, a
  `#define` holding `defined`, a `-D` holding `defined`.
- Paste rule from the invocation records, exemptions (i)-(iii). Message says to write the value or paste in the macro.
- encoding.md updated.

## Ran
- Flips (clang4, e-old = w3 against e-new, default and --stdlib=libc++, 25,957 runs each): only
  config_read_cpp_feature_test_unlisted.cpp (settled); with W's version of it, no difference.
- selftest 2784 passed; test_stdlib_macros 33 OK (+ 4 real-reader tests OK); test_check_parts 83 OK; format on my files.
- Must fail / must verify (p/): f1 f2 m7 m8 k4 ap alias split objalias iff, C++ one, _SIZE_T_DEFINED, _MM_ROUND_MASK,
  ATOMIC_CHAR8, __cpp_constexpr, coroutines, toupper/htons/tolower tests refused; DECL(1, INT_MAX), MAX(INT64_MAX,..),
  assert(x < INT_MAX), WRAP(assert), own INT_MAX, _Bool in C, aliases, __cpp_concepts in #if verified (with prover).
- Fuzz of the built rule: 3 seeds, 5,342 uses with `assert` (ii) and INT64_C (iii): 102 leaks, 0 missed, 48 extra refusals.

## List rows met in ordinary use
- Tests and examples: none but the settled test (__cpp_static_assert).
- System headers (every public macro of the standard and some POSIX headers under `#ifdef`): cpuid.h's bit_*/signature_*
  and bit_AES etc. through them; pthread_cleanup_push; HUGE_VAL_F32..F64X, SNANF32..F64X; ATOMIC_CHAR8_T_LOCK_FREE; and in
  C every <tgmath.h> macro (via __tg_promote*). All named by the draft. BOOL_WIDTH etc. are read as before.
- Not measured: how often a program with `##` now meets "can be formed by token pasting" (986 more triggers); no test does.

## Cost (clang4 at load ~80, best of 7, front and back end)
cerastes.h alone 184 -> 198 ms; limits+stdlib+stdint 643 -> 672; with a paste 583 -> 627; <string> and ten C++ headers
5 to 9 s: no difference beyond noise.

## scripts/stdlib_macros.py, default run on the reference toolchain: 1436 units, 4374 runs, 51 s at 8 jobs, green
C++20 over every library and C23; standard headers, arpa/inet.h libintl.h netinet/in.h, gcc's and clang's own include
directories; public and reserved names; each compiler again with -O2 (public names).
LEAVES OUT (write the record to match): reserved names under -O2 (item 1); a compiler's header that any reader refuses to
include alone; GNU modes; other system headers; names of names-presence.tsv (presence only); text differences of the
405 spellings, the aliases, the left-off names and the KNOWN entries (macros with no value). Elsewhere than the reference
toolchain: C++20, standard headers, public names, as before.
Not empty: one name removed per group and language turns it red for A, B, D (C, C++), E (C++), F, H (C), I, O (C, C++).
It cannot for C (same in every reader of a row), E in C (operators are in no listing), H in C++ (they differ across
libraries not installed): those rest on the self-test counts and `--check`.
counsel: not called.
