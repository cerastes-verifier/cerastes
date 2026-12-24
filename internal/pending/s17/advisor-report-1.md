**Proceed after the changes** (findings 1 to 4 are blocking for Commit R; all are text of the record, one simplifies the design). Questions: 2 settled, 0 the owner's.

## Questions

**1311. Atoms after an unknown.**
- Soundness: no soundness content (the verifier never reads this header); it decides whether a correct program can crash.
- Ruling: **settled, (b) for the atoms; not for `cerastes_strlen`, which keeps counting** (the plan's §2 item 5). To log: "After the mark an atom answers false; `cerastes_strlen` always counts; what is left is listed in 0008."
- Why (b): after the mark the clause is `b || true`, so false loses no detection. The case is common, not exotic: in `old(n) > 0 ? owns(r->v) && r->v > 0 : r == NULL` with `r` null and `v` at a non-zero offset, (a) answers true and the read crashes.
- Why not 0 for `strlen`: it is a made-up value on a path that may be the real one. `tests/memory/str_term_index.c:24` has `r == s[cerastes_strlen(s) - 1]`; with an `old` or `forall` conjunct in front, 0 reads `s[-1]` in a correct program, and the real count does not. Behind an atom evaluated after the mark, `strlen` is short-circuited anyway.
- Alternatives: (a) leaves the crash above. (c) is a change of approach: it puts setjmp into every user function with a clause, on the evidence of one program. Not now.
- Agrees with the recommendation: yes for atoms, no for `strlen`. List it in the status entry: it departs from the letter of 1302 ("else true"), only where nothing is reported.

**1312. `cerastes::owns(place)` and null.**
- Soundness: no soundness content.
- Ruling: **settled, (b)**, the `asm` form. It gives answer 1302 in both spellings; K=1 to 3 stop at -O0 to -O3 in both compilers (`06-cppnull.txt`).
- The alternative (a) misses every null place in the C++ spelling, against 1302 and the plan's own §3 tests.
- Agrees: yes. But the brief's reason "a correct program never does it" is wrong: after a mark, `old(n) > 0 ? cerastes::owns(r->v) : r == nullptr` binds a null reference in a correct program. Harmless as built; UBSan will report it. Do not write that reason in the record.

**Item 3, "read the line": acceptable as it stands.** Function, line and kind are right, and the text is noise, not a false statement. g++ prints the user's text only when the whole condition is the macro's argument (`04-text.txt`, K=1), which the wrapper excludes; printing `#__VA_ARGS__` needs output code in a header that includes nothing. Not worth it. Quote one real message on the page.

## Findings on the draft

1. **Blocking. Item 4, sequences: a verified pure function can recurse for ever.** A ghost unknown compared with anything is an unknown, and that is true. So `cerastes_seq_len(s) > 0 ? cerastes_seq_at(s, 0) + f(cerastes_seq_drop(s, 1)) : 0` never reaches its base case and overflows the stack. The repository's recursions are mostly written `len == 0 ? base : ...`, which hides it (`seq_guarded_rows.c:11` has the `> 0 ?` shape, not recursive). `empty()` is not specified at all; false would break the doc example `seq_class.cpp:15`.
   **Change:** a sequence stands as *the empty sequence*, consistently: length plain 0, `empty()` true, `==` true, an element plain 0; every operation sets the mark. A pure function verified for all sequences its `requires` admits then ends on the empty one, and its guards protect its divisions and reads. The "ghost unknown" type goes (less machinery; a deviation from the plan's §2 items 3 and 6 to list).
2. **Blocking. Items 5 and 6: "the read stands behind its atom; false stops the evaluation in front of it" is not true in general, and "the known remainder, all of it" is too short.** Missing, each a correct program that can crash or hang:
   - an atom answered *before* the mark in the same clause: `owns_range(a, n) && (old(*k) < n ? a[*k] > 0 : true)` reads out of bounds;
   - a pure function applied outside its `requires` in an arm the state does not select, with ordinary values: `sum_to` (`tests/memory/pure_sum_caller.c:8`, `0 <= n`) with `n < 0` never ends;
   - cost without any mark: a *pure function* that recurses `n` deep or in exponential time, not only a predicate over a long list; `cerastes_strlen` in a loop's check.
   **Text:** "After a mark the evaluation may be on a path the program is not on. Whatever is undefined or endless there, and does not stand behind an atom evaluated after the mark, is the remainder: a read or index whose atom was answered earlier (in this clause or another), a division or overflow, a pure function outside its `requires`. Independent of marks: the time and stack of predicates and pure functions."
   **Way out, for the page:** an unknown condition always takes the first arm and skips the right operand of `||`. So `old(g) == 0 || E` and `old(g) == 0 ? true : E` never evaluate `E`; `old(g) != 0 ? E : true` does. The split over two clauses is a form in use (`tests/memory/old_chain_guard.c:11-12`), safe there only because it is written with `||`.
3. **Blocking. Item 4: `f(cerastes_old(e))` "does not compile" is false for a `bool` parameter,** where the implicit conversion applies (the mixed arms need it implicit). Say "unless the parameter is `bool`; then it runs on true, with the mark set".
4. **Blocking. Item 10 claims a complete list and is not one.** An unknown as the index of an ordinary array (`a[cerastes_old(i)]`: `[]` cannot be overloaded from the right, so item 4's "`[]` over an unknown" holds only for an unknown on the left), a cast (`(long)cerastes_old(x)`), and a non-`bool` arm of `?:` beside an ordinary value do not compile either. I found no use of the first two in positive tests or `doc/`: list them, do not build them.
5. **Should fix. Item 3: "an atom called from ordinary code never sees an old mark" is false** once item 8 lets a predicate with a `forall` run in ordinary code: that sets the mark outside any clause and every later atom there says false. Set the mark only while a clause is being evaluated.
6. **Should fix. Item 5: "nothing is loaded"** holds for the place itself; `cerastes_owns(p->next->v)` loads `p->next`. Let the C macros test the mark *before* their operand (`!marked && place_(...)`): free, and it closes part of finding 2.
7. **Should fix. Item 3, a predicate that throws:** not in `step0.md`. Under the default semantic a throwing predicate should itself be a violation and end the program, so "leaves nothing behind" would show only under `observe` or with a handler that throws. Measure it, or drop the sentence and the "then a second call" test.
8. **Should fix. The opening names items 1, 2, 4 and 5 only.** Item 7 ("The header includes nothing") changes too, as do 0006 item 8 ("never called by the program") and 0074's "no sequence is ever evaluated". One sentence: they describe a build without the opt-in.
9. **Should fix, evidence. A read through a freed small block neither crashes nor changes output,** so the sweep and an ordinary run prove nothing about 1311. Give its pin a block of 128 KB or more, or build it with `-fsanitize=address`; see it fail without the fix. I recommend one level 2 sweep under `-fsanitize=address` (no Silicon; an addition to §5's budget, to be listed).
10. Note. "The operand beside it is not read" holds for a bare place; `old(x) == q->a + 1` reads `q->a`. Harmless: no mark is set yet.
11. Note. Item 9: levels 1 and 2 mixed are two settings too. `internal/pending/s17/step0.md` is cited and must land in the same commit.

**The three attacks.** (1) A correct program that crashes or hangs: findings 1 and 2. (2) A wrong claim: 2 to 6. (3) Reaching `cerastes verify`: **none found.** Both refusals go by the prefix `CERASTES_` (`edg_args.cpp:130`, `annotation_checks.cpp:1759`), the branch is closed three ways, a direct include is an `#error`. No contradiction with 0037 item 5 (0069 item 4 is stricter for instances; 0075's `!forall` only sets the mark). Nothing is over the plan's scope.

## Checked
- In the sources: the draft, the plan, `step0.md` with its programs and outputs, `cerastes.h`, both name checks, records 0006, 0008, 0011 item 4, 0022 item 2, 0037 item 5, 0060, 0062 items 3 and 4, 0069 items 4 and 11, 0074, 0075 (the parts these questions need); the uncommitted pointers in 0006 and 0016 are right; no golden names a line of `cerastes.h`; `m4.7` and `s13` have no item 17 in 0016 as committed.
- By reasoning only, nothing was run: findings 1 to 4. The first programs of `tests/run_contracts/` should be findings 1 and 2.
- Unverified: the planning's counts (573 and 241 of 600).

## Needs
- What a throwing predicate does in both compilers, enforce and observe (finding 7): one program for Step 0.
