# test-mutator-F, report 1 (M5b keep-written b2), 14:20 New York

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2.

## Outcome
**S/COMMITS.md is final.** Every set ran once on S/frozen/asm3: 111 files, no mismatch (hook 131 file-and-mode rows, Silicon 66, native for the
verified ones); self-test classes 34 of 34; `--check-headers` 15777 of 15777, 0 orphans. No wrong program verified in my probes.
The pin is already committed (404ac20508); COMMITS.md says to start at section 2 (c7).

## To decide
1. **A record sentence is wrong** (fail closed): record 0006 item 6 (amendment) and question 2039 (b) say `r <= 2 * 50` against `r <= 100` is the same
   contract "as before". It is a redeclaration mismatch on main (S/frozen/base) and on asm3, in C and C++, either order. `r <= 100` against
   `r <= 0x64` or `(100)` is the same contract. So the test you asked for uses `0x64`, and its Pins line says `2 * 50` mismatches. Fix the two sentences
   (and any page text).
2. **The C7 (v) refusal message gives advice that does not work**: "write `T()`". A scalar `T()` as an argument, a returned value or an initializer is
   refused ("a struct temporary used as ..."), on main too. `(T)0` and `static_cast<T>(0)` of a plain alias verify (probe/cast0.cpp).

## Checks that no test can pin (redundant rows, keep or drop)
- C4: the library-name tests (`names_library_alias`, the library cases of `refused_in_bound`) stand behind the header rule; the "callee declared in a
  verified file" test stands behind C7 (vi), which refuses the same callees.
- C8: a string literal as an arm of `?:` is refused by record 0075's literal rule first (the C8 message never shows).
- C8: braced SCALAR arguments are not refused, as the record now says. My own sweep: 4,200 cases, none where the front end accepts and a compiler that
  builds picks the other (test-mutator-F/braced-scalar/sweep2.txt).
- Later contracts: the template-instance-member case is refused in the first contract already (class templates, M5).

## What the drafts gained since E (details in COMMITS.md, "What changed")
- c7: question 2039 (one accepted file, two refused; moved from the pin set, they need c7's gate) and C7 (v) (accepted, wrong twin, refused).
- commit3: re-read B2's units (header rule, library return type, deduced return type, string literals, braced class lists), one unit that pins each road
  by which a call reaches a second declaration (`using` declaration, `using` directive, argument namespaces, namespace around the call) and its accepted
  side (a namespace that is not reached).
- literals: `-9223372036854775807 - 1`, accepted and with a wrong twin.

## Deviations
- Dropped E's four `reject_array_bound_call_library_{alias,argument,callee,type}_wrong.cpp` (each is now refused for its header alone); kept in
  S/test-mutator-F/dropped/.
- `..._library_header_wrong` and `..._library_return_wrong` are two files: with `<locale>` read, `labs` has two declarations, a second reason.
- My first 2039 drafts expected mismatch errors (the fix first taken); replaced after the change to "kept and judged".

## Not run
Each commit by itself (all four diffs were in one binary), run_tests.py on the merged tree (my runner test-mutator-F/run.py), lint_viper, format.sh,
run_selftests.py, mutation. Counsel: 0 of 2.
