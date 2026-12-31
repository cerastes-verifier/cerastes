# Advisor report 1 (S19 session 1): the read of record 0086 before it is filed

**Verdict: file with these changes (proceed after the changes). No rule text lets a wrong program verify. 5 questions settled, 1 (question 4) the owner's only if the regeneration names an existing program.** Three changes are blocking (F1 to F3: semantics that the draft code has and the text does not, or text that reads two ways); the rest are should-fix and notes.

## Questions

**1. Does any rule text let a wrong program verify?**
- Soundness first: fails closed, every item.
- Ruling: settled. No. Part A cannot, whatever the amount: the callee's method requires `none < amt_k && amt_k < write` unconditionally (lower.cpp 28862, 40835 to 40838), holds its atoms at `amt_k`, and Silicon exhales that at the call with the value passed (24932 to 24938). A wrong, stale or unassigned amount is a failed row or a failed exhale. Part B cannot: the positions are marked, not the refusals (encode.cpp 37933 to 37985), every new row is an `assert`, and `forall || g` as `!g ==> forall` with `g`'s rows under the guard alone is stricter than C.
- Why: the only `inhale` is 0081's least statement (emit.cpp 552), made only in `call_atoms` (24104, 24201); `with_wf` joins an asserted row (8717); `split_conjuncts` drops only `true` (40534).
- The alternative: none taken. What to add to the "Sound because" texts: F1 to F7 below.
- Agrees with the caller: yes, with the additions.

**2. Item 4's guarded cap.**
- Soundness first: fails closed, all three options.
- Ruling: settled, (a). Whatever `o` holds (unassigned, havocked at a loop head, above `write`) the amount is in `(none, m]`, because the term is the right operand of a minimum over `m` and its guard makes it positive. That answers 0038 item 9's audit S8 (a havocked amount above `write`). A path with `o` unconstrained must verify for every `o`, the base's amount among them, so nothing is lost. Two calls: one term each, flow-insensitive; a term too many only lowers.
- Why: `loop_reassign.capC` rc 0, `capA`/`capB` rc 1 (t-a/times.txt 38 to 44).
- The alternative: (b) adds a `Perm` local assigned in loops and statements outside the call; (c) leaves `g = get(); if (c) g = get();` at exit 3.
- Agrees: yes. Missed: the five wrong twins of item 4 ran with the unguarded cap only (report 1, "Not run"); and each term must be a step of its own (F5).

**3. Item 3's reach.**
- Soundness first: fails closed, both.
- Ruling: settled, cells and ranges. It is inside the plan's approved rule text ("a call lends of an object's liveness `min(perm(..), the caller's own share`", plan l. 186), so the 1,460 files are the rule's, listed as a deviation of count (2225) for the owner's review, not a stop.
- A right program the cap can refuse that the draft misses: none found by reading beyond R1 and R2. Not mended, to add to "Not mended": a place held by guarded atoms only (capped by the first; mended only where its guard holds).
- The alternative: ranges only leaves `w_localrange_cell_own` at exit 3.
- Agrees: yes. Missed: the cap as written inline prints `perm(..)` twice (`min_perm`, lower.cpp 408 to 411 prints both operands twice), on exactly the sites item 1 names to print it once. T-A measured the cap as a bound local (t-a/edit.py `capped`), and never on a ten-call program rooted at a parameter: C5's three programs lend `&head` or `&h->head`. See F5.

**4. Item 9.**
- Soundness first: fails closed, both options; the fix is stricter only.
- Ruling: the fix is right and (c) needs it. It is the owner's only by `internal/questions.md` l. 37 to 40 (an existing program's Viper outside the plan's list; the plan says "B: none"), and only if the regeneration names an existing program. Default: the fix, built at the 15-minute timer; it blocks Commit 2 alone. If the regeneration names none, settled.
- Why: `do_once` writes `o.cond` and drops `o.stmts` (39944 to 39947); the general path writes them (26411).
- The alternative: refusing `pure` applications there refuses programs that verify today, a stop by the plan's section 2.
- Agrees: yes, with F6.

**5. Item 11, the lint.**
- Soundness first: no soundness content for the amounts (question 1: no amount is unsound); the quantifier line has content.
- Ruling: settled. No accepted amount can make a wrong program verify. The gap is in the last sentence: "never under a `!`" would accept a quantifier on the left of `==>` or in a conditional's condition, which is how a negative position looks in Viper. See F7.
- Agrees: yes, with F7.

**6. Left out or changed against the plan's section 3.** Settled, no soundness content: F8.

## Findings (the record before it is filed)

1. **Blocking. Item 8, the marked rows' reach** (draft patch lane-q2a.patch l. 324 to 340, over lower.cpp 19364). Add after "a guard that reads memory has its own rows before.": *"In the two marked rows (the permissions of the element's value and flag) the reach keeps only what of the guard reads no memory, as 0082 item 4 does for a read's own guard: under `*p == 0 || forall(..)` the permission is asked also where `*p == 0`. Stricter; a false alarm where that guard is what makes the range owned. Way out: a local for the guard's value. M8."* With a pair of tests.
2. **Blocking. Item 8, the left quantifier's own rows.** "The guard of its position" reads two ways on the left of `||`; `!g` would ask less than C. Add to "On the left of `||`": *"The quantifier's own rows stand under the clause's guard alone as well, never under `!g`: C evaluates the left side first."* Must-fail twin: an unframed read on the left where `g` holds.
3. **Blocking. Item 8, the rule is the marking.** Add after (c): *"A quantifier is read only where every node between it and its clause is `&&`, a `||` by (a) or (b), or a `?:` that holds it in an arm, through the front end's generated conversions alone. Every quantifier that is not marked is refused: the list below gives examples, not the rule (a comma, a cast, `!!`, an argument of a function or of `cerastes_old` are refused the same way)."* Say also which layer refuses `forall || atom` and `forall || instance`: the draft encoder tests quantifiers only, the checker adds `mentions_resource`.
4. **Should fix. Item 5, "rooted at".** `owns(*gp1)` and `owns(*gp2)` are rooted at two globals and may be one cell. Replace with: *"between two sites whose keys are two different globals (`site_is_global`: the place is the global itself, a member or an element of it; a place read out of a pointer global has a derived key, lower.cpp 17608, and keeps its terms)"*, and add: *"Were a dropped term not `none`, the row would ask less than Silicon's exhale, which takes both amounts from the one cell: exit 3, not a proof."*
5. **Should fix. Items 3 and 4, the shape.** Add to item 3: *"`j` is a site with no load step whose key is that parameter, never an atom of a place read out of it (`**pp`). The amount before the cap is a step of its own and each cap one further step, in item 2's form, for a lend of one cell too."* Replace item 4's last sentence with: *"Whatever `o` holds (not assigned on this path, havocked at a loop head, above `write`) the amount lies in `(none, m]`: each term is the right operand of a minimum whose left operand is `m`, and its guard makes it positive; `o` never stands as an amount by itself (0038 item 9, audit S8). The terms are those of every call of the function that assigns the pointer, on whatever path."* Before item 1, the backstop: *"**What Part A rests on.** An amount is a ghost argument. The callee's method requires `none < amt_k && amt_k < write` of each and holds its atoms at `amt_k`; Silicon exhales that `requires` at the call with the value passed and inhales the `ensures` at the same value. Whatever expression or local is passed, the callee receives only permission the caller held: a wrong, stale or unassigned amount is a failed row or a failed exhale, never a proof. The rows before the call give the failure its category. Items 1, 2 and 5 keep the value; items 3 and 4 lower it."* Item 1 then does not rest on "nothing stands between" alone: under 0026's base sets I did not establish that.
6. **Should fix. Item 9.** Add: *"Only `do_once` changes. Each program whose Viper this changes is run through Silicon in the modes it lists; a changed verdict is a stop."* The same shape (conditions written, statements not) stands at lower.cpp 36505, 36561, 36609, 36685, 36884, 40126, 40156, 43438, 43682, 43759; only 18749 refuses a statement row. Whether one can reach them is not established: say so in the record, and give it to Audit Q or M4.8 (loop() is not S19's column).
7. **Should fix. Item 11.** Replace "never under a `!`" with *"never under a `!`, on the left of a `==>`, in the condition of a conditional, or as an operand of `==`, `!=` or `<==>`"*. "One guard or one arm" is narrower than what the encoder marks to depth 32 (`g1 || (g2 || forall)` in a loop invariant is one unflattened line): say *"a chain of guards and arms whose left sides and conditions hold no quantifier"*, or refuse the nesting at its C line. The operands of a minimum step forget two that 24104 to 24220 use today: a least local of 0081 item 1, and the liveness amount less its shares.
8. **Should fix. Against the plan.** (a) Item 10 (b) drops the plan's lint rule for E6's binding, and "item 1's argument" does not carry: a pointer argument has no exhale behind it. Write: *"The local is assigned once from the lowered argument, where the rows read it, and the callee receives it in the argument's place. It is an argument, not an amount: the lint reads the binding, or the form is refused."* (b) Item 10 (a) states no number: enter it before Commit 3, and add *"no program that verifies today is above it (the proof's refusals show it)"*. (c) Item 8 does not say whether (b) is open in a `pure` function's `ensures`. (d) One list "Differs from the plan": R1 to R4, item 9, item 7's widening (2223), the `pure` `requires` refusal (2224), the four self-tests (2222). (e) Tests: name the twins that pin new semantics (findings 1 and 2; `g`'s row failing where the left holds; item 4 on the path where `o` is unconstrained; item 9's `lifetime`).
9. **Note.** A ten-call program rooted at a parameter (capped and named) belongs in Part A's tests or T-C: it is the one place where items 1 and 3 meet and nothing measured it.
10. **Note.** Q2's `same(p)` (a dangling pointer passed to a `pure` function that reads nothing verifies in a `check`, on the base): log it for M4.8; no content for the program's behaviour if an application in code draws 0028 item 3a's row, which I did not check.
11. **Note.** E12: S19's own T-0 agrees (t0/out/e12_no_tie.c.c23.out: two `permission` errors at l. 18 beside the internal row, both modes), so item 10 (d) stands, though the state log still says provisional.

## Checked
In the sources: the draft; plan sections 2, 3, 7, 8; both T-A reports, the Q report and Q2's state; `call_atoms` 24055 to 24229 and 24446 to 24529, the call 24765 to 25062, `binary` 22399 to 22513, `do_once`, `fq_check_rows` and `reach_parts`, `ptr_use`, `formal_param_of_place`, `own_live_perm`, `less_kept_statics`, `site_key`; encode.cpp 37915 to 37985; the draft patch for lower.cpp, encode.cpp and check.cpp; 0038 item 9, 0047 item 6, 0061 item 1, 0076 item 16; no `wrong` entry with rc 0 in t-a/times.txt. From the brief and state log, unverified: the owner's 2222; the file counts; the lane's results (c5 twins); Q2's measurements. Not read: `lint_viper.py`, check.cpp beyond the patch, 0082 item 10, the test-mutator's T-0 report (none on disk).

## Needs
- The regeneration's list of existing programs that item 9 changes (decides whether question 4 goes to the owner).
- T-0's number for E2.
- For finding 5 only if the backstop paragraph is not added: whether under 0026 step 2 an effect can stand between a `bind` obligation and its call.
