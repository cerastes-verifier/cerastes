# Audit P (M4.7 session 5): the two VeriFast ports — report 1

Not written to `$S` (read-only role); this hand-back is the only copy. Evidence is under `/tmp/claude-1000/s/390942999864/scratchpad/p/run/` (a reboot clears it).

## Verdict

**No soundness defect and no vacuous test found.** Both ports and the variant verify in C23 and C++20, all 8 twins fail at their row for the stated reason, and every one of 85 `check(1 == 0)` points fails in both modes. [R]

**Two items block Commit 8; both concern what the `functions.c` port says about itself, neither is a soundness matter.** Three should-fix, then notes. `byref.c` has nothing blocking.

Build used: frozen `$S/frozen/n1f/` (59695f2f) only, one run at a time through `$S/tools/memrun`. Nothing was run on the current worktree build.

## Blocking (full text)

**B1. `verifast/functions.c` header, line 5 and Adaptation (5): the statement about VeriFast is contradicted by a run.**
- The header says "(the original states no bound: it relies on VeriFast's overflow check being off)" and "not a VeriFast run here". The mutator's report marks this [I] and says `~/Documents/verifast` is absent.
- The checkout is present: `/home/matt/Documents/verifast` at 0fb63506, with a built `bin/verifast`. The two copies in `$S/verifast/` are byte-identical to it (sha256). [R]
- `bin/verifast -c functions.c`, with and without `-disable_overflow_check`, on a scratch copy: `functions.c(17,1-10): error: Duplicate datatype name.` rc=1. **VeriFast rejects the original as it stands.** [R]
- No script in the VeriFast tree names `functions.c` (grep of the tree outside `.git`: no hit). Its only commit is 60071704 of 2009-07-13, "add attempt at specifying "map"". [R]
- With the ghost names `list`, `nil`, `cons`, `length`, `foreach` renamed in a scratch copy: `-c` gives `(141,15-16): error: Potential arithmetic overflow. (Cannot prove (x + 1) <= INT_MAX.)`; `-c -disable_overflow_check` gives `0 errors found (69 statements verified)`. So the reliance on the overflow option is real, but only for a repaired copy. [R]
- That the binary is built from 0fb63506 is [I]: it prints no version; its date matches the commit's (Oct 7).
- Proposed text for line 5: "Port of VeriFast's examples/functions/functions.c (VeriFast 0fb63506; 202 lines: `wc -l` says 201, the last line has no newline). VeriFast, run here with that checkout's `bin/verifast`: it rejects the file as it stands (`functions.c(17,1-10): error: Duplicate datatype name`: its `inductive list` clashes with the prelude's) and no line of `testsuite.mysh` names it (its one commit, 60071704 of 2009, calls it an attempt); with the ghost names `list`, `nil`, `cons`, `length` and `foreach` renamed it verifies under `-c -disable_overflow_check` (69 statements) and fails without the option at line 141 (`Potential arithmetic overflow`)."
- Proposed text for (5)'s parenthesis: "(the original states no bound; with VeriFast's overflow check on, `x + 1` fails at line 141)".
- For the owner, through you: the row's `functions.c` is a file VeriFast itself does not accept today. A sentence in `plan.md` or the page that claims parity for it should say so.

**B2. `verifast/functions.c`, `plusOne` (port line 127): the original's postcondition is left out although a built form covers it.**
- Original line 139 is `ensures fmap_post(plusOne)(x, result)`, and lines 126 to 127 define that instance as `out == x + 1`.
- The port's `plusOne` has no contract. "Left out" lists 126, 127 and 139 under the predicate families, with the reason "question 709, M8: record 0076 'Not built'".
- The family is not built; the fact about `plusOne` is. With `CERASTES_ENSURES(r, x < INT_MAX && r == x + 1)` on `plusOne` and `fmap` still plain, the port verifies in C23 and C++20 and compiles under clang-21, gcc-16, clang++-21 and g++-16 with the harness's flags. [R]
- Question 709 settles `fmap`, `map`, `maprec` and the two checks; it does not speak of `plusOne`'s own `ensures`.
- Two ways to clear it:
  - Add the line. Every later line then shifts by one, so the line map and the two `functions_*` twins' `@ L` (168 to 169, 158 to 159) are regenerated; these are this part's new files, not existing expectations.
  - Keep it out and say in the header that this is a choice, not a necessity, as `sum_full.c`'s header does for its bound.

## Should fix

**S1. `verifast/functions.c` lines 171 to 172: `int tmp = list_ith(l, 0);` and `int tmp2 = list_ith(l, 1);` became bare calls with no form forcing it.**
- Adaptation (10) gives the refused `(void)` cast as the reason. That refusal is real (reproduced), but it does not force dropping the declarations.
- `int tmp = list_ith(l, 0); int tmp2 = list_ith(l, 1); (void)tmp; (void)tmp2;` verifies in both modes with no warning and compiles natively. [R]
- This is the idiom `fnptr_map_plus_one.c` (lines 177, 181) and `reverse.c` already use.

**S2. `verifast/byref.c` header line 5: cite the testsuite, as the earlier ports do.**
- `testsuite.mysh` line 455 is `verifast_both -c -disable_overflow_check byref.c`. [R]
- Run here: `verifast -c byref.c` gives `0 errors found (58 statements verified)`, with and without the option. [R]

**S3. `$S/test-mutator-f-report-1.md` line 26** says `~/Documents/verifast` is absent and that the copies were checked by line count only. Both are superseded by B1's facts; correct it wherever status or notes quote it.

## Notes

- **N1. `int oldVal = n->value;` (original line 166) is rightly left out, but for a reason the header does not give.** Kept with `(void)oldVal;`, the C++20 run prints EDG `#550-D` ("set but never used"); kept with a `CERASTES_CHECK` that reads it, both modes print it. A verified test must be warning-free (`run_tests.py` line 1946). [R]
- **N2. `byref.c` Adaptation (2)** reads as if `0 < count` were part of `cerastes_owns_block(n)`. It follows from the getter: `nodes(n) && n != NULL` proves `0 < len`, `n == NULL` proves `len == 0`, and without either `0 < len` fails. [R, C23] No clause of the predicate is lost or added, in either port.
- **N3. `functions.c` header** says "201 lines by `wc -l`" while its map has `175 : 202`. Line 202 is the unterminated `}`; say so as `reverse.c` does.
- **N4. `functions.c` Adaptation (4)** could say why `void *f` became `fmap *f`: the front end refuses the conversion (EDG #167, both modes). [R]
- **N5. `ith` is total in VeriFast; `cerastes_seq_at` is not.** It is used only under `0 <= i && i < len`, so nothing is lost; the header does not mention it.
- **N6. `functions_index_out_of_list` would fail without `map`'s length clause too.** The positive is what pins the clause: without it both `list_ith` calls fail `precondition` (L171, L172); without `maprec`'s, `map` fails `postcondition` (L149). [R, C23]
- **N7. No `byref` twin for a missing `fold` in the keep branch or for the measure.** My copies fail as they should (`permission` L110, `termination` L102). Optional additions.

## What I checked, by briefing item

**1. Contracts clause by clause** [R, read against `$S/verifast/*.c`]. No contract is weaker without a header line except B2.
- Equivalent to the original: the filter's `requires` and `ensures`, `stack_filter`, `create_stack`, `stack_push`, `stack_pop`, both disposes, `create_list`, `addFirst`, `list_ith`, and `nodes_ith` including its value clause.
- `map` and `maprec` keep only the length; this is disclosed and settled by 709.
- The count contracts compose: three pushes then three pops verify (both modes); a fourth pop fails `precondition`. [R]
- `len + 1` and `len - 1` written directly fail `conversion` and `overflow`, as Adaptation (4) says. [R]

**2. "Left out" and the forced adaptations.** Each of these is refused in C23 and C++20 (rc=2) [R]:
- `&(*n)->next` and `CERASTES_UNFOLD(nodes(*n))`;
- `nodes_dispose(n->next)`, `nodes_dispose(s->head)`, `nodes_ith(l->head, i)`, `nodes_ith(next, i - 1)`, `maprec(l->head, f)`, `maprec(n->next, f)`;
- `(void)list_ith(l, 0)`, `cerastes_old_value(cerastes_seq_len(...))`, `void *f`.

The exceptions are B2, S1 and N1.

**3. The program.** Order of functions, control flow and calls are the original's in both ports. [R]
- Added locals, each forced by a refusal above: `node`, `next`, `head` in `byref.c`; `head`, `next`, `j` in `functions.c`.
- `plusOne`'s `abort()` is needed: without it, `overflow` at `x + 1`. [R] The header says what it changes and lists the three lines; only its VeriFast clause is wrong (B1).

**4. Line maps.** I compared every entry, not ten: 129 in `byref.c`, 141 in `functions.c`. All are right, and no non-blank line on either side is unaccounted for. [R] The random ten (seed 20261223) are among them.

**5. Not vacuous.** `CERASTES_CHECK(1 == 0)` appended on the same line at the end of each function, at each return path and after each call: 26 points in `byref.c`, 28 in `functions.c`, 31 in the variant. All 85 fail with `check` at their line in C23 and in C++20; nothing else is reported. [R] Points after `abort()` were skipped as unreachable by construction.

**6. Twins.** All 8, in both modes, give exactly one error at the `expect` line with the header's reason. [R]

**Beyond the briefing** [R]:
- Ten wrong-program copies are all rejected (C23): keep branch without `fold`, recursion on `n`, same-length recursion, dispose without `free`, use after free, double free, the variant without the store, the variant without the recursion, `nodes_ith` with the wrong value, `addFirst` with the wrong value.
- The six emitted Viper programs (three files, two modes) hold no `inhale` or `assume`. Their bodiless methods are `malloc`, `free`, `abort` and, in the variant, the type's trusted method `fnptr_ext_1`, each tagged.
- The three positives compile under the four compilers with the harness's flags (12 of 12).

## Not run or not reached

- `run_tests.py` and `--check-headers`: they need the files inside a checkout. I read `run2.log` ("38 passed, 0 failed") and did not re-run it.
- `lint_viper.py`: its token check starts a JVM tool from the checkout and I did not establish that it writes nothing there. `viper_mutate.py`: not run.
- Any run on the current worktree build or after Part N1's audit fixes: the ports need one before the commit.
- C++20 for the ten wrong-program copies and for the probes of N2 and N6 (C23 only).
- VeriFast's `verifast_both` wrapper: only the default invocation was run.
- Record 0076 was read for items 1, 3, 13 to 17 and "Not built" only; `internal/notes/m4.7.md` was not read.

No process of mine is left. The `lintdrv.py` processes under `scratchpad/audit-n2/` are another agent's and were not touched. The audited files are unchanged (sha256 before and after); nothing was written into the repository.
