# edg-backend G, report 1: rule (6) after Audit X3, built on c2b. Nothing committed, nothing in W.
S = W/build/cxx-library/s2; G = S/edg-backend-G. State: S/edg-backend-G-state.md.
## Outcome
x3-fix points 1 to 7 are built. Diff on refs/tmp/cxxlib-s2-c2b: G/rule6-on-c2b.diff (22 files); over e+e2: G/g.diff.
--selftest 5415; format, table --check, stdlib_macros (0 differences, 0 stale) green; check still red with a name taken out
(G/mut.log). test_stdlib_macros 33, test_check_parts 83 OK. config_differ_* (36 files): 94 passed, none moves.
Flips c2b -> merged, both libraries: see the second round below.
## Audit X3's programs (G/acc-p-final.txt, acc-ord-final.txt)
p/ refused: ex2 cd1 cd3 cd4 cd5 cd9, cd12 cd13 (with their -D), co1 co3 co6 co7 co8, kd2 kd3, ft5, nv1 nv2 nv3 nv7 nv8,
rb1-rb5, every lo_*, and all others but the ones below. p/ accepted: kd.cpp (stated); controls where every compiler returns
r: cc2 cc3 cd10 li4 or1 pa6 pa7 pa16 pa17 pa21 (cd12, cd13 too without the -D). st1.c: front-end error (stated).
ord/ accepted: a2 a3 a4 a5 b1 b2 b3 o5 o7 o9. Refused: a6 o4 (pasting helper), a7 o1 (atan2pi formed, older), a1 o2 o3 o6 o8
(unrelated older rules).
## Fuzz of exemption (iv) (G/fz/fuzz_g.py, against gcc -E)
12,502 uses, 11,145 read, 930 leaks, 0 MISSED, 275 accepted by (iv) alone (the old rule refuses them).
## Where I went past the orchestrator's text (please judge)
1. __f32 __f32x __f64 __f64x __f128 are group I, not spelling: `return __f32(0x1);` was verified 31, gcc gives 7986.
2. -O names followed by `(` are also judged on the erased reading's tokens (ID(toupper)(3), APPLY, a paste).
3. (iv) has a second half: a name inside a whole call, in an argument whose parameter no ## takes. X-macro tables need it (the
   records give the name the table's expansion as parent, so (i) misses). Conditions: record text below.
4. __THROW is on no list (it differs inside its parentheses): listed, the HEAD test cstdlib_noexcept_macros_taken_libstdcxx
   (`#undef __THROW`) flipped.
5. Condition rows also for the names gcc defines only WITHOUT optimization (`_mm_prefetch`, 1666+ intrinsics): without them
   lo_mm_1/2 still verified. Condition rows count a #define/-D that holds `defined` or that a condition reaches, not any.
## Ordinary code newly refused (to put on the page)
A macro that names a -O function, used or not (`#define TOLOWER(c) tolower(c)`, `#define _(s) gettext(s)`); a program's own
toupper/gettext... followed by `(`, skipped groups too; `#ifndef static_assert`, `#ifdef FLT_ROUNDS`, `#ifdef _mm_*`;
#undef/#define of assert, log, sin... after a system header defines it.
## Not closed, stated
kill_dependency/atomic_load as a program's own function in C++ behind <stdatomic.h>; the names g++ alone loses with -O2
(parallel mode headers); E's: NULL/LC_* behind <libintl.h> in C with -O, GNU modes, other system headers.
## Sentences of record 0011 (6) (S/orch/0011-6-asbuilt.md) no longer true
I is 3374 names (998 wherever read, 2376 in conditions), F 19, O 64; the list is 1246 names + 2440 in conditions; spellings
419. Measurement also holds names-bodies.tsv (function-like and empty macros) and names-optimized-lost.tsv. "Left off, by
decision": only _Pragma, __THROW and 19 intrinsic bodies; static_assert, thread_local, noreturn, FLT_ROUNDS, atomic_*, the
intrinsics are refused in conditions. "-O": 14 public names (fread_unlocked), also in any replacement list or -D, and followed
by `(` in code ("in code it is read as before" is false). The spelling rule gains (iv); "a macro that pastes through a helper
and also names INT_MAX" only where the helper's call is written in another text than the name. New rule: a program's #define
or #undef of a spelling name that a system header defines is refused. __cpp_concepts: not refused on a #define line of a
macro that only conditions see (no paste in the program). "Flips: none": the numbers above.
(iv) as built: the `)` of the record's end and its `(` in one text (code, or one #define line), a name before it, no directive
between, every expanded macro with balanced parentheses, no #line; the name's own token there outside the call, or in an
argument whose parameter is no ## operand (no __VA_OPT__; the name before `(` is the macro's or a parameter of the line's
macro; no other parameter of it inside); on a #define line both in one expansion of that macro.
## Join with M5b (S/join-wt)
Conflicts in two_readings.cpp and .h only: both add functions at one place (their check_empty_braces/empty_braces_findings,
my optimized_call_findings/_errors). Keep both; theirs needs its closing `}`. Resolved: G/joinres/src/driver/ (two_readings,
verify_main, selftest pass -fsyntax-only there; not built or run). Same functions otherwise: verify_command (mine: one block
before (7) of the late errors), run_selftest (one call, test_text_tokens). verify_config.h: I do not touch it.
annotation_checks.cpp and pp_scan.cpp, which M5b changes too: no common function.
## Cost and not done
t1 (cerastes.h alone) 76 -> 83 ms, ten C++ headers 5.8 -> 6.0 s (best of 7, load ~30). internal/encoding.md updated; doc/,
record and tests are not mine. No counsel call. Not run: Viper lint, run_selftests whole, test_run_tests.
## Second round (a macro that names a -O function; this replaces what is above where they differ)
TOLOWER and _(s) are accepted. -O names: conditions and lists a condition reaches or that hold `defined`; followed by `(` only
where the program has its own entity of that name (the base accepts a library function redeclared with a contract: the first
build refused that); given to a paste or string: the spelling rule's test without (ii). lo_* all refused; audit outcomes as
above. Fuzz 0 missed (--opt: 3,696 uses, 525 leaks). Selftest 5415, config_differ 94/0, flips: none for both libraries.
Fixed on the way: a second IL walk changed a later gate's reports; the encoder's entity list is used.
