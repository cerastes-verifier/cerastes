# Cold read of the S12 plan

I found no way for a wrong program to verify through 7a. Two items block approval, and both are text fixes. Nothing was run beyond reads and read-only scans.

## Blocking

**B1. T-U cannot pass on the self-test as written.** [read]
- `src/viper/selftest.cpp` 1886-1897 puts a header into each emitted self-test `.vpr`: `// expect: error <cat> @ L<Viper line>`.
- Moving rows changes those numbers, so a failing case with a landing gives a header that differs from the base.
- Examples: `hl_loop_return_leak` (the leak row after `l_end` shifts), `arrl_return_in_loop_wrong`, `mem_loop_return_owns_consumed`, `rngd_search_wrong`.
- T-U refuses "any text it does not fully account for" and calls a non-base inverse "a finding … or a stop". The proof would stop on correct output.
- The `.map` files can be compared. Column 1 is the Viper line and there is no column field. The landings' entries must be renumbered and put back in base order.
- **Fix, in T-U:** "`unland.py` renumbers the `.map`'s first column and restores base order. In self-test files it also renumbers each header `@ L<n>` through the same line map, and refuses any other header difference."
- **Fix, new T-U row:** "a self-test case whose expected category, count or C line would have to change: stop, listed for the owner." The planning swept the 13,086 programs, not the 37 self-test cases. The case names and expectations I read show no pinned false alarm. [inferred]

**B2. 9a does not say how lint readers find the fall-through's end.** [read]
- The plan covers the landings, but three rules also use `label l_end` as the end of the body:
  - `_lit_return_rows` (`scripts/lint_viper.py` 20555-20565);
  - `ro_body` (21262-21275);
  - `lint_scope_exits` (10040-10058).
- Each accepts a missing exit only when the line directly above `label l_end` is `assert false`. With landings that line is `goto l_end`.
- The new first `goto l_end` follows the missing-return `assert false`, and the rules read it as a `return` without its rows. Correct text is refused at both places.
- 9a is filed as record text before code, so the re-anchoring should be in it, not found by trial.
- **Fix, add to 9a:** "In a method with landings the fall-through ends at the one `goto l_end` before the first landing. Every rule about the end of the body reads that line in place of `label l_end`, its `assert false` exemption included. `label l_end` is then reached only from `goto l_end` lines, and needs no rows of its own."
- **Fix, add to T-L's battery:** the fall-through's rows dropped before that `goto` in a `void` holder, and in a `void` function with an array of structures.

## Should fix

1. **F3's twin cannot be "the callee keeps `*q`" inside the loop.** The loop carries no place through the assigned parameter (0040), so the call itself fails, not the landing row. [inferred]
   - Put the keeping call before the loop and expect `permission` at both `return`s, or use a false `ensures`.
   - Do the same for F1's "header freed": free it before the loop, as `w1` does.
2. **The hours exceed the 10-hour rule without saying so.** [read]
   - Commit 1 is at hour 8 and the check takes 3.5 to 5 hours, so the close falls at 11.5 to 13 or later. `orchestrator.md` ("Stopping") closes at the first split point after about 10 hours.
   - State that the full check and the close run past it by plan.
   - Give an outcome for "the box is still held by M5b". Today §0 only says "waits". Suggested: after a stated wait, close with the check named as owed.
3. **There is a safer split before hour 8.** [inferred]
   - Commit the lint first, admitting landings and still admitting the old shape. It is testable on fixtures and lets no unread text through.
   - The lowering commit then removes the old shape and `return_tail_reaches_end`.
   - Without this, Commit R is the only cut, and one slipped lint finding postpones everything.
4. **Merge M can be needed at the start.** `m5b` already holds commits beyond `main`: 747's fix, the moved EDG pin and `CLAUDE.md`. [read]
   - Add to Step 0: "if `main` has moved and `s12` holds only the planning commit, fast-forward before the baseline." Otherwise the baseline and V-1 are built twice.
5. **"In every method" in 9a (1) needs a scope note.** [read]
   - 23 hand-written fixtures in `tests/viper-smoke/memory/` have `goto l_end` inside a `while` (`s37_b_*`, `s44_g_*`, `s45_b_*`, `s45_c_*`, `s51_*`). The one I opened says it is not checked by the lint, and `check.sh` 155 and 177 pass no such path.
   - Say "in every linted file; these fixtures stay as they are", so nobody edits them or their `expect:` lines.
6. **"Not built" omits the natural case of 1104.** [read for the page, inferred for the program]
   - In a list or predicate loop, `return s->count;` with `s` in the frame still reports `permission`. The page says such a loop "carries its lists and nothing else" (`memory.adoc` 2736).
   - Name it in §1 beside the assigned parameter, and tell the owner. Once the page's bullet goes, a user may expect it to work.
7. **T-A should include `return` expressions that bind temporaries.** A landing may read a local assigned in the loop by the value's evaluation. That is sound, because it is the same path, but the record should list it. No corpus program has one. [inferred]

## Judgement on the questions asked

- **1104 (the value stays in the loop):** right to settle, with item 6 disclosed. Moving the value would change what the loop analyses see.
- **1105 (the redundant `return` half stays):** right. It keeps every invariant byte for byte, and it is a question of speed only.
- **Consumers:** each form built has one. The flips are covered by the owner's answer 1102.
- **One session:** possible but tight. Items 2 and 3 are the mitigation.

## Checked and found right

**Soundness**
- Silicon merges the frame at every out-edge (`Executor.scala`, `handleOutEdge`), and `LoopDetector.augment` splits an edge that leaves several loops into one out-edge per loop. Today's `goto l_end` already makes this same merge before the leak row and the method's postcondition check. The landing is no new kind of state. [read]
- A row that passes only because of the frame passes on permission the function really holds. Upper-bound and `== none` rows can only become stricter with more permission. [inferred]
- `ret()`'s callees: I read `scope_end`, `owners_exit`, the scope exits, `literal_returns`, `instance_returns`, `returned_owners` and `postconditions`. I read `atom_returns` 23800-24090, which the survey skipped, and parts of `block_returns` and `range_returns`. None reads `loop_stack_`, `cur_loop_` or a loop snapshot. The loop reads near 10730 and 10846 are the call path. [read]
- Locals: across the 113 programs the only local assigned in a moved tail and read elsewhere is `exm_L0__0`, in F1 and F2. Every `return` path assigns it before the leak row. [read, by scan]
- Nothing after the value has to stay in the loop. The return path never reaches the back edge, and the rows only assert, exhale, fold or assign their own locals. [read]
- `do { } while (0)` returns before `loop_stack_` is pushed, so inside a real loop it gets a landing and alone it does not. Each body is lowered at one call site. `Fn {}` is reset per function. [read]
- Backward user `goto`s are refused, so no loop exists outside `loop_stack_`. [read]

**Counts and claims**
- 13,086 programs, 113 affected, 105 at depth 1 and 8 at depth 2, never two in one method: recounted, exact.
- One writer of `goto l_end` in `src/` (22813). No `.inc` file mentions `l_end`.
- The line numbers I opened in `lower.cpp` and the lint are right.
- The two lint fixtures named are the only ones under `scripts/testdata` with the old shape.
- The S16 tools, `rejtexts.py`, M4.7's `memrun` and both briefings exist.

**Flips and twins**
- `verified` is illegal under `negative/`, so the `git mv` is required.
- The two mended tests do lose their only twin and need new ones. F1's old twin keeps two others.
- The new file names are free.

**Interactions**
- `m4.7` adds `leak_row` after `postconditions` in `ret()` and in the fall-through, for dispatchers only, as Merge M says. It also makes the row after `l_end` conditional. Its self-test files end at 82, so 90 is free.
- I found no conflict with handoff §4 or `CLAUDE.md`'s invariants.

## Not checked

- No build, test, lint or Silicon run. The spike outcomes are taken from `spikes.md`.
- `atom_returns` 23420-23800 and most of `range_returns`, `block_rows` and `fold_on_demand`.
- The three carry triggers beyond their `return` tests, and `is_predicate_loop` in `vir.cpp`.
- The survey files, which do not exist yet, and the count of 37 self-test cases.
- `m4.7`'s 2,400 lint lines against 9a, and the regeneration and bootstrap times behind the hour budget.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/src/viper/selftest.cpp
- /home/matt/Documents/cerastes/cerastes/internal/decisions/0038-loops-and-jumps.md
- /home/matt/Documents/cerastes/cerastes/scripts/test_lint_viper.py
