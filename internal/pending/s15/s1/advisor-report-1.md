# Advisor report 1, S15 session 1: record 0078 before it is filed (Commit R)

**Verdict: proceed after the changes.** Nothing unsound found in items 1 to 3 once the changes below are in; the draft's fourth fact of "Which exits" is false as written (the switch join) and item 10 is wrong for C++. 7 questions settled, 0 the owner's. Option C would have been the owner's (a cut the plan does not list); B makes the question unnecessary.

## Questions

**Q1. Fails closed. Settled: the `case` rule as drafted, and the switch join by option B.**
- *The `case` rule:* stays as drafted (confirmed: `encode.cpp` 47556/47563 at `cac04e8c37` let an uninitialized declaration stand before and between labels; `lower.cpp` 23835 allocates before the dispatch). It is the `goto` rule's sibling, which the owner approved; log it as 1520 and list it as a deviation.
- *The join:* confirmed in `lower.cpp` 23884 to 23906 (`break` and the no-`default` dispatch reach `l_brk__n`, the body's one exit behind it). **B is sound and its lint shape can be exact: build B.** Why sound: it only gives permission up; an edge that already passed the freeze fails the `internal` row; an edge that lacks it fails the scalar exit. Why not C: it refuses programs that verify today, a cut the plan does not list (`internal/questions.md` line 31: the owner's). Why not A: a second exit rule, exactness lost, permission left on a dead cell.
- *The alternative (C):* one sentence to a user, but the owner must be asked and Part L waits on him. Keep C only as the fall-back if B's lint cannot be made exact; then it is the owner's question.
- *Other ways past a freeze:* none found. A `for` initializer is one statement with its loop (encode 47938); a declaration in a condition is refused (47344, 47814, 47848, 47932); a nested `case` is refused (48063); a `goto` only goes forward to its own or an enclosing block (`goto_problems`: `enters`, `backward`); a landing's rows are generated at the `return` (T-P section C); a `noreturn` call ends the path; recursion has its own cells.
- *Agrees with the caller:* yes on the `case` rule; no on C (see above).
- **Text, item 2.** Replace the fourth fact of "Which exits" by: "and every jump to a `switch`'s break label that has not passed the freeze carries it (the bullet 'A `switch` body')". Add the bullet: "**A `switch` body.** Its cells are allocated before the dispatch and its one scope exit stands behind the break label, which a `break` of that switch and, without a `default`, the dispatch of an unmatched value reach without running a freeze that stands in the body. For a frozen local declared directly in a `switch` body the freeze's rows (the `internal` rows, then the `exhale`s) are therefore lowered again before each jump to that switch's break label at which its freeze has not been lowered: each such `break`, behind the exits of the blocks it leaves, and the dispatch's jump where there is no `default`. These do not enter the set. Every path into the body's exit has then given the half up exactly once." In "Why it is sound": "the freeze's `exhale`, once on each path, is the only place".
- **Text, item 13.** "once per frozen local" becomes: "once at the local's freezing statement and, for a local whose block-end exit stands behind `label l_brk__n`, once directly before every `goto l_brk__n` that stands before that statement in the text, and before none behind it". "after the freeze in the text" becomes "where the freeze stands before **the jump** in the text (a landing is judged at its `goto`, not where it is printed)" (il-analyst-L's point D.3: without it the lint refuses correct output).
- **Tests (invariant 2):** the two probes as positives in both modes (scalar and array, with and without `default`); twins: a callee that keeps a share in the last section, the `case`-behind pins (C), the lint mutants "edge freeze dropped" and "edge freeze behind the statement".

**Q2. Fails closed as far as read. Settled: the list is complete in kind, with three additions.** Agrees with the caller, with the additions.
- Confirmed: references are unsupported (encode 6429); `is_const_object` reads typedefs, `typeof` and aliases (EDG `f_get_type_qualifiers`, `types.c` 4400); an uninitialized `const` scalar is refused (42413).
- **Finding (should fix, a trap for session 3):** `is_const_array_object` and `const_array_gate` read ONE array level (top_level is TRUE, so EDG does not descend). A `const int m[2][2]` is not named by either; it is refused only because `array_vtype` (1028, 1043) does not pass `const_ok` to its row recursion. At encode 19505 it counts as `mutable_obj`. Add to item 3's list: "a `const` matrix or array of rows (refused by the array reader's own test in its row recursion; the two predicates read one array level and do not name it)". Add to item 7: "before a `const` row is accepted, both predicates read the element at every array depth".
- Add to the list for Audit C, each to be shown refused: a `const` structure local with a member outside item 2's leaves (an `owning` member, an array of structures or rows); an array member of a `const`-qualified structure compound literal that decays (the two literal tests at 33231 and 33424 cover the array literal and `&`); a `const` union.
- Item 2 says a C structure without an initializer is frozen at its declaration; today 42413 refuses it ("a const local variable without an initializer") while an array passes. Say which, by T-I.
- *The alternative:* leave the list; then a later part that opens rows hands out a `const` matrix at `write` with no refusal left.

**Q3. No new hole found. Settled: none beyond "Not new", with one condition.** Agrees, with the condition.
- The five shapes each need `write` from the caller or state only a pointer value (record 0040 lines 93 to 113 names this lift as their end).
- **Condition (should fix):** T-C reads `check.cpp` only. The encoder reads a pointee's `const` for more than item 3's refusals: 13352 (a predicate link's agreement), 24596 and 25129 (`range_pointee_ok`), 25375 (`byte_argument`), 27258, 37191 and 37441 (byte shapes), 28800 (a byte-range definition's one conversion), 38167. Widen T-C to them: each stays byte for byte or is shown to rest on permission. Add to item 3: "inside a byte-range definition (record 0075 item 15) the conversions stay refused as they are".
- *The alternative:* trust Audit C to find them; it has 120 minutes for much else.

**Q4. No soundness content found. Settled: neither.** Agrees. A lend is a fraction of `perm(..)` and comes back; nothing `inhale`s the half; the exit is exact for scalars. Add two positives: the same cell lent twice in one call, and a recursive function that passes `&k` down.
- **Finding (should fix):** an array leaf's exit rows (`acc(.., write / 2)`) pass with `write` in hand, so Silicon cannot see a path that reached an exit past a skipped freeze, for the commonest kind of frozen local. Both holes of today (the `case`, the join) were of that kind. Add to "From the freeze on": "an array leaf's exit also states `perm(loc(block_of(a), 0).v_T) == write / 2` (`internal`)". If not built, the record says why arrays are exempt.

**Q5. Fails closed. Settled: no more is needed.** Agrees. The objects behind `int *const *` are a frozen pointer local or parameter copy and the `const` tables; every other one is refused where declared. Add to item 3: "for a pointee that is an array (a row), `const` on its elements is not the pointee's top level here: such a conversion stays refused until Part A".

**Q6. One item is unsound as text for C++; settled with a fail-closed sentence.**
- **Item 10 (blocking for session 5, not for Commit R):** "in a heap block at `write`" holds for C only. In C++ a member declared `const` is a const object in any storage ([basic.type.qualifier]p1, [dcl.type.cv]p4), so a write to it is undefined and would verify. Change to: "in a heap block at `write` in C (1507); in C++ a structure type with a `const` member stays refused in a heap block until Part M's amendment decides its form". It amends 1507: tell the owner in the status entry.
- Item 5: "every value known" is sound for an object defined here with a constant initializer. Needs: no accepted attribute lets another definition replace it (`weak`, `alias`); session 2 confirms from the allow-list.
- Item 12: sound in shape (no permission is stated; the caller's rows are proved on the current heap). State the length over offsets, not as the C difference `r - s`, which the spike showed reports `overflow`.
- Items 4, 6, 7, 11: nothing unsound as text.

**Q7. No soundness content. Settled: three wording changes.**
- Item 13: the same "`x` is a `const` object" wording at an `owns` or `owning` lend and at `free` whose root is a frozen local or read-only block; the generic text misleads.
- The `case` refusal's text says the way out (a braced block for the declaration).
- Item 1: "holds at most the const share"; a literal's `write / (L + 1)` is not `write / 2`.

## Findings beside the questions
1. (note) `src/vir/check.cpp`, `vir.cpp` and `vir.h` are modified in the worktree before Commit R. Nothing of them is committed before the record; `frozen_rules` is read again against the filed text (F12 stays under B).
2. (note) il-analyst-L's D2 (item 13's message built in Part L with a self-test case) is inside the plan; list it.
3. (note) The probe's edge freeze (`sw_break_edges.vpr` line 80) has no `internal` row before its `exhale`; the build has both.

## Checked
Read: the draft; the plan's sections 2 to 4 and 8; `spikes.md`; `cold-read.md`; the two surveys; `interface-notes.md`; `table-t-p.md`; il-analyst-L's report 1 and the four `.out` files of its edge probes; record 0040 item 2; `internal/questions.md` line 31; at `cac04e8c37`: the switch reader, `initialized_variable`, the `for` and `goto` cases, `const_array_gate`, `array_vtype`, the local declaration path, `goto_problems`, `switch_stmt`, `leave_to`, `ret`, the block case, `alloc_cell`, `array_scope_exit`; EDG's `f_get_type_qualifiers`.
Taken from the brief or the agents, unverified: that no corpus program has a frozen local directly in a switch body; T-L; the spike's results; records 0037 item 12, 0065 item 7, 0075 and 0076 (not read); `pointer_conversion`, `comparison`, `spec_atom`, `TrustedPointerEq` and `pure_compares` (the cold read's account).

## Needs
- What a byte-range definition's body holds for a `const void *` parameter (`lower.cpp`, record 0075 item 15): a read share from its contract, or `write`.
- Whether `weak` or `alias` is on the attribute allow-list (session 2, before item 5's code).
