# Re-read R2 (Opus), S14 session 1: Part C's lint (Commit 1 -> c4) and the clause reader's fixes (cb -> cb2), 2026-12-25 04:28Z to 04:48Z

**Verdict: nothing blocking, no wrong program verifies by either diff. (a) two should-fix in one small patch before Commit 2: the lint still refuses a CORRECT program of Part C's own form (`while (c->flag)`), and the new test form lets a dropped step pass. (b) clean: Commit 2b can land. One older hole of the lint, not of this diff: a dropped loop test is accepted for every loop, and then a wrong program verifies.**

[R] = run or read by me this session; [I] = inferred. `A` = `S/audit-r2`. The lint read is c4's, byte-equal to $W's when I checked [R]. No inhale, assume, axiom or trusted row in either diff [R].

## Blocking
None.

## Should fix
1. **False refusal of a correct program** (`scripts/lint_viper.py:25152`, `_KEPT_TEST_RE`). A condition that is a bare member of type `bool` is printed as `if (!loc(member(v_c__2, 2), 0).v_bool) {`, not as a temporary: the comment at 25151 ("a loaded `bool`") is wrong.
   - [R] `A/p/e_flag.{c,cpp}`: `while (c->flag) { if (c->next == NULL) break; c = c->next; }`, verified by cb2 in c23 and c++20; the lint: "a jump that leaves the loop of the walk 0 has the step ..." (1 problem). Same for `for (; c->flag; c = c->next)` (`e_for`). `!c->flag` and `c != NULL && c->flag` are clean.
   - The first test or doc example of this form turns `check.sh` red. Fails closed.
2. **The new form lets a dropped step pass where Commit 1's lint refused it** (`_kept_test`, 25155).
   - [R] C++, `for (;;) { c = c->next; if (!more(k)) break; ... }`: the break's block is `if (!t__1) {`. With the fold on demand, the step and `w_c := v` dropped, c4 accepts and Commit 1's lint refuses: 5 programs (`t_for`, `t_for3`, `t_for4`, `d_ok`, `d_two`; also `d_noens`), mutants in `A/mut/*.all*.vpr`. In C the break prints `if (((!t__1) ? 1 : 0) != 0)` and stays refused.
   - The same hole stood already for `if (!(..))` (`o_old.cpp`, accepted by both lints), and `internal/notes/s9.md:419` admits it. Commit 2 widens it.
   - Fails closed [R, 3 mutants in Silicon]: `leak` or `permission` at the function's end each time.
   - It need not be an admission. Item 10's reason is that at the test the cursor is still `w_p`; so a "test" behind an assignment of the cursor is a user's `break`.
   - **Patch for 1 and 2: `A/lint-prototype.diff`** (one regex arm, one condition). [R] the 6 mutants whose break stands behind an assignment of the cursor are refused; the ones still accepted leave with the cursor unmoved, where the step does nothing. 422 regenerated walk files and the 11 fixtures clean (run with the same two rules patched in; the diff itself: 141 of them and the fixtures), `KeptWalkTests` 42 OK. Owed with it: a test of each, and s9.md:419 reworded.
3. **A second false refusal, of programs that fail** (`_kept_head_unfolds`, 25222). A call that takes `&c->value` in the condition gets no inserted `unfold` (Audit C, note 6), so its rows read the node "before its `unfold`".
   - [R] `while (c != NULL && geti(&c->value) != k)` (Audit C's `y1.c`, `w_effects.c`): 10 and 14 problems; Commit 1's lint was clean. The program ends in `null-dereference` and `permission`, so only a must-fail test or a pin meets it. It fails closed.
   - Not in my patch. Either name it as a limit in s9.md, or demand the order only where an `unfold` of that node stands in the method's loop head (a dropped one is `permission` in Silicon, Audit C's table).

## Older than this diff, worth its own fix
4. **A dropped loop test is accepted for every loop, kept or ordinary, by Commit 1's lint and by c4, and it is unsound for what follows the loop:** the text `while (true)` then has no exit, and everything behind it holds vacuously.
   - [R] `A/p/q_vac.c` (kept walk) and `A/p/q_ordi.c` (ordinary loop) divide by zero after the loop: exit 1. With the three lines `if (!(..)) {`, `goto l_brk__1`, `}` dropped the lint accepts both, and **Silicon verifies both** (`A/mut/nt_q_*.vpr`). It takes an encoder fault to get there; the lint exists for that.
   - Cheap rule: every `label l_brk__N` has a `goto l_brk__N` in its method. [R] holds for all 2268 such labels of c2's 21593 files. Not needed for Commit 2; I found no admission of it in s9.md.

## Notes
- a. The lint reads the test's form, not its content: `if (!t__9)` over an undeclared temporary, or over one set to `true`, is accepted (new); so were `if (!(false))` and `if (!(false) || (true))` (old). Item 4's rule does not see a constant test.
- b. A temporary assigned BEHIND the rows that read it is not followed (accepted by both lints; Silicon reports it [I]).
- c. The root's block stated twice before the test is accepted by both; its guard makes the second do nothing.
- d. edg-backend-d's "only the six `l_strlen*` outputs differ": I get 10 (also `h_strlen*`, `h_strlen_then*`), all the intended change.

## Question 1 (a)
- **A user's `break` or a dropped step as the test:** yes, item 2.
- **An `unfold` over anything else before the test:** none accepted [R]. Refused: over `t__0`, `x`, `h`, `w_h`, `w_p`, `null`; a chain from a temporary; over the value member; bare; with a weaker or `true` guard; half amount; on a row's line; `unfolding` in a row or in the test; chain before root. New against Commit 1's lint: the block over a temporary.
- **A read of a node before its `unfold`:** none accepted, through the path or a followed temporary [R]: 265 moves and drops of every line and block of the head region of `cond_chain` and of a three-link chain; both blocks dropped, moved behind the test or behind a read are refused. What moves freely are single rows and loads behind both blocks (dropped rows are `viper_mutate.py`'s `assert-dropped`).
- **Accepted now, refused by Commit 1's lint, not written by the encoder:** only item 2 and note a. The head rule only refuses more.
- `lint_mutate.py`'s 16 kept classes over 7 C++ probes: 454 mutants, 0 accepted; none of them drops a whole step at a jump, which is why item 2 was not seen.

## Question 2 (b)
- **Every accepted kind is inside item 11's words** [R, read and 621 probe runs of Audit CB's programs on cb and cb2]: literals, enumerators, `sizeof`; locals whose address is not taken (ghosts, sequences and parameters included); unary, binary, `?:`, casts, truth tests; pointers and `NULL` only as operands of a `bool`; the `cerastes_seq_*` operations; the walked predicate's getters over the cursor; `cerastes_whole` of one in `then`. Item 11 names types, not kinds; none of these reads memory.
  Audit CB's note 7 (pointer comparisons and uninitialized locals need ordinary rows) stands for Part F.
- **The removed arms reach no accepting arm:** `Formal` and `Old` fall to `default` in `keeps_part_problem` and in `keeps_split` (both refuse); `StrLen` is refused before its operand is read, alone and beside a getter (`l_strlen_g`). 10 of the 621 outputs differ, all strlen.
- The texts "in `CERASTES_KEEPS`" match the code; `encoding.md`'s sentence matches `keeps_part_problem`.
- **The two rejection cases:** frozen cb2 states 5301 lowering and 1664 rejection cases, 0 problems [R]; the floors 5301 and 1664 agree. By reading, each case names the text of its own rule (`check.cpp`: a loop with the clause; no kept walk). That each fails with its line disabled is il-analyst-L's claim, not rebuilt by me.

## Not reached
`test_lint_mutate.py` whole (one test of it run: OK; `KeptClassTests` with my patch was cut by my time limit); the whole regeneration with c4's lint or with the patch over files without a walk; `run_tests.py`; the KEEPS drafts.
No process of mine is left. No slip against the rules that I know of.
