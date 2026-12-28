# Audit C, session b1: Step 0's comparison (pin 9a224d16f2 against tip 27b2162025, cerastes 96b99e7772)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b1, SP = /tmp/claude-1000/s/676674575445/scratchpad (my scratch; nothing written under W).

## Verdict

**Step 0's lists hold for the corpus, but the pin commit may not go in with `pp_events.cpp`'s logic unchanged.**
- **Corpus:** no must-fail test and none of the 62 wrong programs verifies at the tip. No Viper file differs.
- **Outside the corpus:** the tip accepts a wrong program that the pin refuses, a system header's `_Pragma(S(GCC ivdep))`. One condition closes it (B1).
- **One line of the comparison had no evidence:** the raw two-readings runs compared empty output. I reran them correctly and the claim now stands (S1).

## Blocking

**B1. `src/backend/pp_events.cpp:125` (also 176 and 293): two refused shapes are accepted at the tip, and a wrong program verifies through them.** This answers the item you added.

*Can a wrong program verify?* Yes, both at Commit 1 with this file's logic unchanged and with C5 as filed.
- The loop is B2's `whole.c` and `lp.c`: `a[i] = a[i - k] + 1`, with `k == 1` and `ensures r == 63`.
- `gcc-16 -O3` with either header returns **2**. clang 21 returns 63, and gcc without the pragma returns 63 [run].
- The same body without the `#include` verifies with Silicon at the tip [run].
- The tip reaches Silicon with the header, and the pin exits 2. That is B2's output; I could not repeat it, because the header must lie in the fixture directory.
- That the pragma leaves the Viper file unchanged is my inference.

*Why did 0074 refuse an operator outside every macro?* Item 18, rule 2: the program can supply its operand, by a macro or by a `("...")` behind the `#include`, and version 1's event did not show the operand.

*Does that reason hold for these two shapes?* No, because operator and operand are both the header's.
- What makes them wrong is another hole, already stated in record 0017 item 4: a system header whose last text is a whole `#pragma GCC ivdep`, "or the operator", binds to the program's loop.
- That record says both forms verified at `c8a18a5c47`, and that none of 8,219 installed headers ends that way.
- So the class is not new, but the refusal of these two spellings would vanish without a decision.

*Is it safe without the second net until Commit 3?*
- For the split shapes, yes as far as probed. The driver's split check runs on every program before Silicon.
- There is a fifth split shape that B2 did not list: a header ending in `_Pragma NONE`, where `NONE` is an empty system macro, followed by the program's `("GCC ivdep")`. gcc runs it (returns 2). The event's chain is `[NONE]`, so by the code the back end's gate passes it. The annotated reading puts `(` in the program's file, so the driver check refuses it by its code. I did not run the whole driver on it.
- For `whole` and `LP`, no: nothing else refuses them.

*What the pin commit must hold.* The operator stands outside every macro exactly when its two places are equal:

```cpp
const bool outside_macros {e.position.seq == e.position.orig_seq && e.position.column == e.position.orig_column};
if (e.n_invocations == 0U || outside_macros || !platform_position(e.position)) { return false; }
```

- Use the same predicate in place of `e.n_invocations == 0U` at lines 176 and 293, so message and line stay the pin's.
- Evidence from cerastes's own `list_events` at the tip:
  - all 2,466 libc++ operator events of a four-header program have different places, so none would be refused;
  - six in-macro shapes (argument, alias, nested, multi-line) have different places;
  - `_Pragma("...")`, `_Pragma(S(...))`, `_Pragma LP` and `_Pragma NONE (...)` have equal places.
- It also restores the second net for the four split shapes and the fifth, since the operator is bare in each.
- Not built or run by me as a patch.
- Tests it needs: must-fail for `whole`, `LP` and `_Pragma NONE`.

*C5 as filed* (record 0084, line 171) has the same defect. Under version 2, "its chain is not empty" speaks of the operand, not of where the operator stands. Add "and the operator does not stand outside every macro". Accepting the two shapes instead would widen 0017 item 4's stated hole, which is the owner's decision.

## Should fix

**S1. `S/tools/s0.py`, `do_readings_grouped`: the raw readings compared nothing.**
- `TwoReadings::start` adds `-E` before the source file; the harness did not.
- All 50,046 raw outputs have an empty stdout at both ends, and 24,937 of the 25,023 erased runs ended with exit 2 on `cerastes.h`'s own `static_assert`.
- I reran all 50,046 with `-E`: 50,038 are equal. The other 8 are two `__TIMESTAMP__` tests, which print each checkout's file times.
- `comparison.md` line 10 and `differences.md` lines 18 and 60 to 62 should cite this rerun (`SP/readings_e.py`, `SP/rdall.log`; copy them if wanted).

**S2. "Nothing that was refused is accepted" is true of the corpus only.** Besides B1:
- **C, unary plus on an enumerator (0044, d864b360cc).** `c == +PEAR`, `GREEN + +PEAR`, `GREEN | +PEAR` and `cond ? GREEN : +PEAR`, with two enumerations, were refused (records 0018, 0023, 0025) and are accepted.
  - 19 of my probes flip. No wrong value was found: the value and the overflow check are in the Viper files I read.
  - gcc 16 and clang 21 give no enumeration warning on the 16 I compiled. In C++, `c == +PEAR` was accepted at the pin already.
  - It needs a must-verify and a must-fail test and a sentence in the record.
- **`_Noreturn void f(void), g(void);` (0037, c16e22601a).** This was exit 3 (a crash) and is now read. With Silicon it is judged rightly: a `g` that returns is an error, wrong postconditions fail, and a shared typedef does not make its other functions noreturn. No test in cerastes covers it.

**S3. Rows 27, 29, 47 and 48 of the 62 are refused with exit 3** ("an expression with a side effect would be encoded twice"), as are `reject_constant_dropped_bound_wrong` L60 alone and probes `x1` and `y1`. This is fail-closed, but a `rejected` test needs exit 2, so Commit 2 cannot make these rows must-fail tests until it is fixed.

## The five questions

1. **Must-fail tests and the 62: none verifies.** Recounted from the raw files:
   - the 62: accepted 33 at the pin, 0 at the tip (58 exit 2, 4 exit 3);
   - rejected and front-end runs: 0 accepted at either end;
   - probes: 542 accepted at the pin, 401 at the tip, none new.
   - Rows 35, 36 and 50 are refused only by `side_effect_not_evaluated`. Two `noexcept` probes of mine without that report are refused by the generic `eok_noexcept` rule. C6 is still needed for a proper reason.
2. **Rejections:** the 18 differing runs are the right 18, and each has a plausible fork commit. In `masked*.txt` every unit of the four isolated tests is still refused alone. `reject_mode_query_dropped_bound_wrong` and `reject_statement_expression_dropped` were not isolated; each keeps a refusal in the same function. The causes come from reading the diffs, not from a build per commit.
3. **Verified and `error` tests:** 17,909 Viper files and maps are equal after replacing the checkout paths, and so are exit status and output. All exits are 3 by the hook, so the outcomes follow from the equal Viper files, not from a Silicon run.
4. **Completeness:**
   - *Binaries:* the SHA256SUMS match, and both source trees are 96b99e7772. EDG is at 9a224d16f2 for the base and F at 27b2162025 for the tip, both clean. Each binary holds its own EDG path, and only the tip's holds the `cno_` names. The configurations differ only in build time and one path.
   - *Coverage:* every test in every mode is in a list, but for 19 macOS-only rejected runs (12 files) that no list names. I ran those 12 files, one mode each, on both binaries: same output, exit 2.
   - *My sample:* 72 runs (36 tests, both binaries), 0 mismatches with the lists, Viper files included.
5. **Can the tip make a wrong program verify?** Yes, B1. For the rest I found none:
   - **0035:** 15 probes (library sizes, alignment, traits, `noexcept`, `npos`, a default argument) have the same result at both ends.
   - **0036:** every `__builtin_memcmp` probe is refused at both.
   - **0044:** S2 only. `_Generic`, the comma and `__builtin_choose_expr` become stricter.
   - **0045:** in 400 random push/pop sequences the tip agrees with gcc and clang in 400, the pin in 394.
   - **0038:** the `[[gnu::noreturn]]` parameter forms go from a crash to a refusal.

## Notes

- The VIR self-test's 11,382 equal files say nothing about the fork: I found no EDG source path in that binary.
- The walker listing runs without a test's `verify-options`, so `-D` variants are not listed.
- `comparison.md` should say that the causes are inferred.

## Not determined

- The cause of each difference by a build per fork commit (il-analyst's part).
- `whole.c` and `lp.c` end to end with Silicon at the tip. B2 can settle it by placing the headers again and running without the hook.
- The macOS-only tests on macOS.

