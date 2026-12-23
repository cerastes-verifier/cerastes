# Audit X, round 4: the re-read of the enumeration rule (M4.7 session 2, before Commit 2)

2026-12-22, 08:03Z to 08:13Z (inside the 15-minute box). Scope: `git diff 0205e252 45b83cb4 -- src` (vir.cpp, vir.h, selftest_cases75.inc).
Binaries: `frozen/x4` (sha256 of `cerastes` matches SHA256SUMS), `frozen/x3` for comparison. Everything of mine is in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s2/audit-x4/` (`p/` probes, `out-x4/`, `out-x3/`, `vpr-x3/`, `vpr-x4/`, `native/`, `out/`, `st/`, `table-x4.txt`, `table-x3.txt`).
One verifier run used (of 1). No process of mine is running. [R] = output I produced; [I] = inferred.

## Outcome
**The change itself is clean: refusal-only, no Viper change, no over-refusal found, every enumeration shape of the briefing is refused.
One blocking finding that is older than the diff but is the same class by the briefing's own test, and whose stated premise in record 0076 is false:
`int` against `unsigned` (and `char` against `unsigned char`, `long` against `unsigned long`) needs NO cast in the other file under gcc's default flags, gets no diagnostic, and the wrong `check` verifies on x4.**

## Issues
1. **Blocking (wrong program verified; the record's sentence is false as written). Sign-only pairs without an enumeration.**
   `audit-x4-wt/src/vir/vir.cpp:3989-3990` (`same_for_output` asks for `is_enum` on one side); record 0076 line 233
   ("`int` against `unsigned` needs a cast in the other file ... a stated limit") and line 409; `il-analyst-e-report-1.md` "Left open" ("It needs an explicit cast").
   - Program: `audit-x4/p/c01_sign_combined.c` (three units of the shape: `int* where1()` hands out `static int n`; declared-only `unsigned* get1()` with `owns(*r)`;
     `*q = 0; *a = 1; CERASTES_CHECK(*q == 0)`; the same for `char`/`unsigned char` and `long`/`unsigned long`).
   - Command: `frozen/x4/cerastes verify p/c01_sign_combined.c --std=c23` (real Silicon). Output [R]:
     `p/c01_sign_combined.c: verified (6 functions; one translation unit: ...)`, exit 0. x3 emits byte-identical Viper (not a regression of this diff).
   - No cast is needed [R, `audit-x4/native/syntax.log`]: `int* where(void); unsigned* get(void) { return where(); }`
     - `gcc -std=c23` and `gcc -std=c17` (gcc 15.2.0, default flags): exit 0, **no diagnostic**;
     - `gcc -Wall -Wextra`: a warning only (`-Wpointer-sign`); `gcc -pedantic-errors`: error;
     - `clang -std=c23` (23.0.0): a warning by default; silent with `-Wno-pointer-sign`.
     The same for `char*` to `unsigned char*`, `char*` to `signed char*`, `long*` to `unsigned long*`. (`long*` to `unsigned long long*` is an error everywhere.)
   - It runs wrong [R]: `gcc -std=c23 native/m_other.c native/m_use.c` builds with no output; the binary aborts, `Assertion '*q == 0' failed`.
   - [I] The access is defined C (6.5p7: the corresponding unsigned type may alias); only the conversion is a constraint violation, which gcc does not report by default.
   - What it takes: either one clause (two integer types of one width are one type for (C), enumeration or not: refusal-only by the same argument as below),
     or the record's two sentences corrected to say that gcc accepts it silently without `-Wall`. I did not measure what the clause would newly refuse in the suite
     ([I] a handed-out structure with an `int` leaf beside an `unsigned` leaf and an `int*` output would go, so some `static_local_ext_leaf_kinds*` tests may need reshaping: not determined). The decision is the orchestrator's; it should not go out as "needs a cast".
2. **Note. The rule also reports on a unit that is already rejected.** `p/a05_packed.c` (`enum __attribute__((packed))`): x3 gives 1 error (`unsupported_attribute`), x4 gives 2 (that one and the new `unsupported_declaration`). Both refuse; the rejection corpus can gain a line on such files.
3. **Note (question 3). In C++ the refusal is wider than "without a cast".** `p/a08_enum_class.cpp`, `a08b`, `a08c`, `a08d`: an `enum class`/`enum : T`/plain C++ `enum` local beside an `int*`/`unsigned*`/`short*` output is refused in `--std=c++20` too, where C++ has no such implicit conversion. Fail closed, as the record says ("at any pointer depth", no mode), and the six tests expect it in both modes. Not a defect.
4. **Note. An atom's place of pointer type `void*` or a structure that only contains the twin is not this diff's.** `void*` is refused by the encoder (`p/d01_void_live.c`: `unsupported_type`), so `vir.cpp:4124`'s skip of an atom without a pointee is not reachable that way.

## Question 1: can it accept what x3 refused, or change any Viper? No.
- [R, code] `same_for_output` is `==` or more, so `has_sub_object` (vir.cpp:4017) and `array_holds` (:4037) only turn true more often; `listed` (:4134) only gains a conjunct and its `Cover::Leaf` arm only turns false more often; so `static_unclear_output` is non-null on a superset. Its only consumers reject: `encode.cpp:19261-19317` (`reject(Diag::unsupported_declaration ...)` at :19317), `check.cpp:5498-5516` (`err`). `Block` and `HidesBlock` are tested first and unchanged. No other caller (grep over `src/`). For a program already refused, the atom or the function named in the message can change; the category and the line cannot [I].
- [R] 12 probes accepted by both builds: Viper byte-identical x3 against x4 (`vpr-x3/`, `vpr-x4/`; 122 to 684 lines each), no `inhale`/`assume` in them. No probe is accepted by x4 and refused by x3 (`table-x4.txt` against `table-x3.txt`).
- [R] `git diff $(cat snap-x4) -- src/vir/vir.cpp src/vir/vir.h src/viper/selftest_cases75.inc` in the worktree: empty at 08:11Z.

## Question 2: the pairs (hook, `--cerastes_verify_selftest=silicon_timeout`; `.c` in c23, `.cpp` in c++20)
| shape | probe | x4 | x3 |
|---|---|---|---|
| enumeration under a pointer to pointer; triple; reversed | `a01_pp.c`, `a17_triple.c`, `a15_depth_rev.c` | refused (C) | accepted |
| in an array member | `a02_array_member.c` | refused (C) | accepted |
| in a nested structure | `a03_nested.c` | refused (C) | accepted |
| pointer-to-enumeration member beside `int**` | `a13_ptr_member.c` | refused (C) | accepted |
| other widths: `: short`/`short*`, `: long`/`long long*`, `: unsigned char`/`unsigned char*` | `a04_short.c`, `a04b_long.c`, `a04d_uchar.c` | refused (C) | accepted |
| plain `enum` with a negative enumerator beside `int*`; typedef of an unnamed `enum` | `a04e_plain_neg.c`, `a16_typedef_anon.c` | refused (C) | accepted |
| `enum : char` beside `char*`; `enum : signed char` beside `char*` | `a07_char.c`, `a07b_schar.c` | refused (C) | accepted |
| C++ `enum class : int`, `enum : unsigned`, plain, `enum class : short` | `a08*.cpp` | refused (C) | accepted |
| a function that hands out a part (`return &q.c`) | `a10_part.c` | refused (C) | accepted |
| `enum : bool` | `a06_bool.c` | refused earlier ("underlying type bool", 0018) | same |
| bit-field of enumeration type | `a09_bitfield.c` | refused earlier ("a bit-field", 0043) | same |
| enumerator outside `int`; `packed` | `a04c_plain_big.c`, `a05_packed.c` | refused earlier | same |
| handing out through a converted pointer (`int* where() { static enum color c; return &c; }`, the reverse, a local, an argument) | `a11*.c` | refused ("a conversion to or from a pointer type") | same |
| `char` local beside `signed char*` | `a07c_char_schar.c` | accepted; [I] one VIR type (`char` prints as `signed char`), so the cover lists it; the wrong check was **not run** under Silicon | same |
| **`int`/`unsigned`, `char`/`unsigned char`, `long`/`unsigned long`** | `a12_signed.c`, `a07d_char_uchar.c`, `c01_sign_combined.c` | **accepted; verified wrongly (issue 1)** | same Viper |
| `long` beside `unsigned long long*` | `a12b_long_ulong.c` | accepted; [I] the same Viper shape as issue 1 since `long`/`long long` are one VIR type, but gcc and clang reject the other file without a cast (`n4`): not a finding by the briefing's test | same |
The (C) message was read in `out-x4/` for a01, a03, a07, a08, a10: "the `static` local ... gives `owns` of a `int` that may be a part of it" at the local's line.

## Question 3: over-refusal. None found.
Accepted by x4 with x3's Viper byte for byte: a local nobody hands out beside an `int*` output (`b01_not_handed.c`); an unrelated `enum` local (`b02`); a handed-out `struct Q { int x; enum color c; }` beside a `struct Q*` output (`b03`); a handed-out `enum` beside its own `enum color*` output (`b04`, `b09` in C++); another `static enum` that is not handed out beside a handed-out `int` (`b06`); an `enum` in a structure that is not the local's (`b08`). `b05` and `b07` are refused by both for my probes' own faults (`double*`, a call without a contract): they show nothing. [R, code] the test runs only for a handed-out local (`encode.cpp:19250-19251`, `static_handed_out`; `check.cpp:5493`, `handed_out`).

## Tests (invariant 2)
[R] At the snapshot, `tests/memory/negative/static_local_ext_reject_enum_{direct,loaded,member,output,plain,pointer}.c` (`rejected cerastes-unsupported_declaration @ L20`/`L26`, both modes): x4 gives that category at that line in c23 and c++20 (12 of 12), x3 accepts all 12, so each bites on this diff. Their twins and `static_local_ext_enum_other_width(_checked)`, `leaf_kinds_enum(_checked)`: accepted by both builds through the hook; their `verified`/`error check` verdicts were **not run** by me (no Silicon budget).
[R] `frozen/x4/cerastes-vir-selftest audit-x4/st`: "4858 lowering cases written ..., 1480 rejection cases checked, 0 problems"; `fnptr_decl_enum_not_handed.vpr` is written.

## Reproduced / not reproduced
- Reproduced: refusal of q09/q10-shaped and r1 to r4-shaped programs on x4 with acceptance on x3 (my own probes of each shape); the self-test counts; identical Viper for accepted programs (my 12); `s1_signedness` verified (as `c01`).
- Contradicted: "`int` against `unsigned` needs a cast" (il-analyst-e report 1; record 0076:233, :409).
- Not reproduced (not run): the negative control (needs a build); the 360-file regeneration and the `$S/x3/vpr` comparison; `vprdiff` over the base; the lint; `run_tests.py`; il-analyst's native run of two enumerations.
- Not determined: what a signedness clause would newly refuse in the suite (regenerate `static_local_ext_*` with the clause, as il-analyst-e did for this one); two untagged structures (session 3, as the record says); `enum color (*)(void)` against `int (*)(void)` (Part C).

## A slip of mine
At 08:12Z I copied this report to `$S/auditor-report-6.md`, outside the directory my briefing allows. I removed that copy at once (it was byte-identical to this file, and no file of that name existed before). Nothing else was written outside `audit-x4/`.

---

# Round 5: the re-read of x4 -> x5 (any two integer types of one width)

2026-12-22, 08:21Z to 08:27Z (inside the 10-minute box). Scope: `git diff 45b83cb4 14eade3c -- src` (vir.cpp, vir.h, encode.cpp's message, selftest_cases75.inc).
Binaries `frozen/x5` (sha256 of `cerastes` matches SHA256SUMS), `frozen/x4` for comparison. One verifier run used (of 1). No process of mine is running.
New files of mine, all in this directory: `p/e*.c`, `p/f*.c`, `out-x5/`, `table-x5.txt`, `table-x4e.txt`, `native5/`, `suite5.list`, `suite-x4.txt`, `suite-x5.txt`, `vs-x4/`, `vs-x5/`, `out-t5/`, `st5/`, `out/a07c_char_schar.c.x5.out`.

## Verdict
**Clean: no blocking and no should-fix finding. Round 4's issue 1 is closed.** The diff is refusal-only and changes no Viper; `c01` and its siblings are refused;
no existing test or doc example is lost; I found no pair that gcc converts silently and that the test still misses. Three notes.

## Notes
1. **Note. What an ordinary program loses is wider than the shape named, and still rare.** Not only a structure with an `int` and an `unsigned` leaf beside an `int*` output: one leaf of the
   same width and another signedness is enough, with no exact leaf at all, and `reads` and `live` outputs count as `owns` does. Newly refused (accepted by x4):
   - `p/e01_int_unsigned_leaves.c` (`struct Q { int x; unsigned u; }` beside `int* get()`), the shape named;
   - `p/e04_size_long_leaves.c` (`struct Q { size_t n; long v; }` beside `long* get()`);
   - `p/f03_u8_member_char_output.c` (`struct Q { unsigned char flags; long total; }` beside a `char* get()` with `owns(*r)`: no `char` leaf);
   - `p/f05_reads_called.c`, `p/f06_live_called.c` (a handed-out `static unsigned` beside an `int*` output with `reads`, with `live`).
   Only when the declared-only function is called in the unit: `p/f04_counter_errno.c` and `p/f07_owns_uncalled.c` (never called) are accepted by both builds, as before this diff.
   **How common: 0 of 686 in the suite.** Every `.c`/`.cpp` under `tests/` and `doc/modules/ROOT/examples` of the x5 snapshot with a `static` and an `ensures` (686 files, 215 of them `static_local*`),
   through the hook on x4 and on x5: exactly 4 verdicts change, and they are the 4 new must-fail tests (`static_local_ext_reject_sign_{char,int,long_reverse,member}.c`). No doc example goes.
   [I] In user code it needs three things at once: a `static` local handed out by address under a contract, a called function without a body whose `ensures` gives an integer place, and a leaf of
   that width with another signedness or an enumeration. `size_t` beside `long`, and `unsigned char` flags beside a `char*` result, are the likeliest ways to meet it; the message names the way out (file scope).
   My round-4 guess that `static_local_ext_leaf_kinds*` would need reshaping was wrong: none did.
2. **Note. The message of every (C) refusal changes** (`audit-x5-wt/src/backend/encode.cpp:19311-19313`: "of type `T` that may be the local or a part of it"). Category and line are the same; the rejection corpus
   will differ in text for the (C) refusals that existed. No copy of the old wording is left under `doc`, `tests`, `scripts`, `src`, `internal` of the snapshot (grep).
3. **Note (process).** For the 686-file scan I ran two `xargs -P 3` batches side by side for 17 seconds (hook only, no Silicon); the rule wants one batch at a time.

## Point 1: refusal-only, no Viper change. Yes.
- [R, code] The one semantic edit is `vir.cpp:3989`: the conjunct `(is_enum || is_enum)` is gone, so `same_for_output` is true on a superset; by round 4's argument (`has_sub_object` and `array_holds` up,
  `listed` at `:4133` down, both consumers reject) `static_unclear_output` is non-null on a superset. `has_enum_twin` is renamed `has_inexact_twin` (`:4026`), body unchanged. `is_fn` types and `bool` (another `Kind`) stay apart.
- [R] No probe and no suite file goes from refused to accepted (62 probes: 55 in `table-x5.txt`, the 7 `f*` ones in `out-x4/`, `out-x5/`; `diff suite-x4.txt suite-x5.txt`: the 4 lines above, all accepted -> refused).
- [R] Viper: 291 sources (the `static_local*` and `fnptr*` files of the scan and my probes), `--keep-vpr` through the hook on both builds: x4 writes 234 programs, x5 writes 223, **223 byte-identical, 0 differ, 0 written by x5 alone**; the 11 that x4 alone writes are the 4 new tests and 7 probes that x5 refuses. No `inhale`/`assume` in them.
- [R] `frozen/x5/cerastes-vir-selftest st5`: "4860 lowering cases written, 1483 rejection cases checked, 0 problems" (x4: 4858 and 1480: 2 new lowering cases, 3 new rejections); the 4858 `.vpr` of x4's self-test are byte-identical in x5's.
- [R] Worktree `src` equals snap-x5 at 08:25Z.

## Point 2: `c01` and its siblings. Refused.
`frozen/x5` through the hook: `c01_sign_combined.c` gives three `unsupported_declaration`, at lines 4, 7 and 10 (the three locals), naming `unsigned int`, `unsigned char`, `unsigned long`;
`a12_signed.c`, `a07d_char_uchar.c`, `a12b_long_ulong.c`, `e12_uptr_depth.c` (`int*` local beside `unsigned**`) refused too. All were accepted by x4.
The 4 new must-fail tests and `reject_enum_other_enum`, `reject_enum_member`: their category at their `expect:` line on x5 in c23 and in c++20 (12 of 12); x4 accepts the 4 sign ones, so each bites.
`a07c_char_schar.c` (a `char` local beside a `signed char*` output, one VIR type, accepted): **my verifier run**, `frozen/x5/cerastes verify p/a07c_char_schar.c --std=c23` ->
`p/a07c_char_schar.c:6: error: check: this `check` may not hold`, exit 1. The cover lists it, so the wrong check is reported (round 4 had left this "not run").

## Point 3: pairs gcc converts silently that are still missed. None found.
[R, `native5/syntax.log`, gcc 15.2.0, `-std=c23` and `-std=c17`, default flags]
- silent: `int*` as `char32_t*`, `__int128*` as `unsigned __int128*`, `&where()->u` (an `unsigned` member) as `int*`: all one width, all matched now (`e01` is the last one);
- an error, so no pair: `_Bool*` against `unsigned char*` and `char*` (both directions), `enum*` against `_Bool*`, `int**` against `unsigned**` (also from a member), `int (*)[2]` against `unsigned (*)[2]`,
  `long*` against `long long*`, `int*` against `short*`. So `bool` staying apart costs nothing under gcc 15; `e03_bool_uchar.c` and `e11_bool_char.c` are accepted and need a cast in the other file.
- A `static` function-pointer local handed out is refused before the rule (`p/e13_fn_ptr_local.c`: `unsupported_type`, "M4.7, not built yet"), so `is_fn` being apart is not reachable today (Part C, as il-analyst-e said).

## Over-refusal on x5 (point 3 of the briefing). None found beyond note 1.
Accepted by x5 with x4's Viper: `e02` (`int` and `long` leaves beside `int*`), `e05` (`unsigned` beside its own `unsigned*`), `e06` (two `int` leaves), `e07` (`char` and `unsigned char` leaves beside an `int*`),
`e08` (the mixed structure beside its own `struct Q*`), `e09` (the mixed structure beside `long*` and `short*`), `e10` (the mixed structure not handed out), and round 4's `b01` to `b09`.

## Not run, not determined
- The scan took one mode per file (c23 for `.c`, c++20 for `.cpp`); the 6 tests above are the only ones I ran in both.
- Outputs of type pointer to array: my probes `f01`, `f02` fail on my own syntax (EDG #3610, the attribute's place) and show nothing. gcc rejects the sign-differing form, so no silent pair lies there; `int (*)[]` against `int (*)[2]` has exact element types and is not this diff's.
- clang was not rerun for the new pairs (round 4: it warns by default on a sign difference). gcc before 14 warned where gcc 15 gives an error [I, not tested]: a diagnostic either way.
- Not run: the lint, `run_tests.py`, `vprdiff` over the base, the new tests' `verified`/`error check` verdicts under Silicon (the hook shows only that both builds accept them), a negative control of the 3 new rejection cases. `$S/x5/steps.txt` held only the self-test line when I read it.
- Still open from round 4, unchanged: two untagged structures (session 3); a cast in the other file (`char*` over any object).
