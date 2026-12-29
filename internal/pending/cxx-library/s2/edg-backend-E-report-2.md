# edg-backend-E, report 2: the names that -O2 alone defines are listed. 64 rows in group O (13 + 51), table 1279 rows.
Diff: S/edg-backend-E/e2.diff, on top of e.diff (`git apply --check` on w3 + e.diff passes). W not touched.

## Numbers
- New: 50 reserved + 1 public = 51. Listed names 1215, group O 64 (14 public, 50 reserved), rows 1279, spellings 405.
- `--selftest` 2838 passed. test_stdlib_macros 33 OK. stdlib_macros.py default: 0 differences. table `--check` ok.
  Not rerun: test_check_parts, the real-reader tests, the whole run_selftests.py.
- No test or doc example holds one of the 51 names (grep -w), so no outcome can change; no new flip run.

## How
- q2040/optimized.py lists, for gcc 16, gcc 15, clang 21, C23 (also with -D_GNU_SOURCE) and C++20 over each library, what
  `-dM` shows with -O2 and not without, per header of the measurement, alone and behind stdlib/string/stddef. Ran on
  clang4 (ubuntu:26.04; libcrypt-dev is not installed there, so <crypt.h> is missing). Committed: names-optimized.tsv (96)
  and names-optimized-lost.tsv. config_macros_table.py makes group O from the first; a public name that is neither taken
  nor left off with a reason turns it red.
- Left off: _FORTIFY_SOURCE, __OPTIMIZE__, __STRINGS_FORTIFIED, __USE_EXTERN_INLINES (group B already); NULL, the LC_*
  (with _GNU_SOURCE also LC_*_MASK and LC_GLOBAL_LOCALE): programs write them; (6) states them "not closed".
- No reserved name left off as ordinarily tested. Nearest: _LOCALE_H (<libintl.h> brings <locale.h> only with -O).
- stdlib_macros.py -O2 pass now compares reserved names too, by presence (a reserved name with another body, `__wur`,
  `__glibc_objsize`, is defined in both builds); public names by presence and text as before. Removing _BITS_STDIO_H or
  __isctype_f turns it red.

## For the record text
- The new public one: `fread_unlocked` (C, clang with _GNU_SOURCE). "13 names" becomes 14.
- "Not closed": the other direction. Names defined WITHOUT -O2 and not with it: __NO_INLINE__ (listed); gcc's intrinsic
  macros (functions under -O; the intrinsics are left off); under g++ -O2 behind <parallel/algorithm> alone, names such as
  STDIN_FILENO (not run through cerastes).
- A GNU mode and other system headers are not listed.
