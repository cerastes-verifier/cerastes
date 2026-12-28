# Cold read 1 of S18's plan (Opus), on the first text

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

**Cold read of the S18 plan.** I read the version saved at 14:29:45 (it changed while I was reading). Nothing was built or run, so the example programs are by reading unless a pin is named. `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14`.

## Blocking

**B1. H4's trigger misses a contract that the `.c` file removes (unsound, inside H5's claim).**
- Plan: "In a unit where at least one name of item 1 is written in a user header".
- `h.h`: `int cap(void)` / `#ifndef QUIET` / `CERASTES_ENSURES(r, r == 3)` / `#endif` / `;`
- `a.c`: `#define QUIET`, the include, `int cap(void) { return 4; }`. The unit has no header contract, so item 4 never starts and it verifies.
- `b.c` has no define and verifies `cap() == 3`.
- An erasing macro around the header's only contract does the same.
- Commit 2's must-verify "a unit whose headers hold no contract, configured by a `#define`" conflicts with its must-fail "`#ifndef N` ... around a contract".
- A contract without a name (`CERASTES_REQUIRES(N)`) does not clearly start the item either.
- **Instead:** trigger on text. Item 4 applies when any user header's tokens, skipped groups included, spell a cerastes annotation or a macro that leads to one. Add the sole-contract case to the must-fail tests.

**B2. "Passed asks nothing" lets ownership atoms through.**
- Plan: "A pointer to it that is only compared, copied or passed asks nothing".
- `cerastes_owns_block(p)` is a call that passes a pointer, but its meaning is the structure's definition: a node with an `owning` link gets a list predicate, a plain structure only its cells.
- Example: the header has `struct node;` and `void f(struct node *p) CERASTES_REQUIRES(cerastes_owns_block(p));`. `a.c` defines `node` with an `owning` link and `b.c` without. The same goes for `owns_range`, `reads_range` and a predicate over `p`.
- **Instead:** an argument of an ownership atom or predicate counts as a place of its pointee type.
- This refuses the usual opaque API (`stack_free(struct stack *s)` with `cerastes_owns_block(s)`, defined in `stack.c`). The owner and the page must be told, and the must-verify "opaque pattern" must say which contract it carries.

**B3. C++ names found through a `using` directive are not covered.**
- Item 2 lists a using-declaration and a namespace alias, but no using-directive.
- Example: `v.h` has `namespace v1 { inline constexpr int cap = 3; }` and `v2` with 4. `a.cpp` includes it, writes `using namespace v1;`, then includes `h.h` (`r == cap`). `b.cpp` uses `v2`. The entity is declared outside the primary file, so item 2 accepts both.
- Declarations and aliases have the same problem. The walk receives the target (`enk_variable`, `W/src/backend/encode.cpp` 11581 on), not the path by which it was found. T-H2's fallback ("refused wherever any position is in the primary file") then has no position to look at.
- **Instead:** judge the scopes' `using_directives` and `using_declarations` lists (already read at `W/src/backend/annotation_checks.cpp:325` and `:333`) and the aliases by position: any in the primary file before the contract is refused. `using namespace std;` above a user include is common, so say so.

**B4. H1's "written outside" makes the `.c` file's own contracts count as header contracts.**
- Plan: a name is outside "when its `seq` or its `orig_seq` position is outside the primary file".
- The nodes of `cerastes_old(e)` have the macro body's position in `<cerastes.h>` (`W/internal/il-inventory.md:5374`; the macro is at `W/include/cerastes.h:168`). Its cast is `__typeof__(e)*`.
- So with `typedef unsigned u32;` in the `.c` file, that file's own `CERASTES_ENSURES(*p == cerastes_old(*p) + 1)` over `u32 *p` is refused. `cerastes_whole`, `cerastes_seq(T)` and `cerastes_seq_at` have the same shape.
- My grep found no corpus test with this form, so T-H1 will not show it.
- **Instead:** for items 2 and 3, outside means that `seq` or `orig_seq` lies in a **user header** or is unknown. A token of a protected file takes its invocation's file. Add this program as a must-verify.

**B5. U5: "One reader does" is false.**
- `int v = have && n->next->value > 0; int *p = &n->next->value; *p = 3;` relies on the unconditional opening too: `&n->next->value` gets no `unfold` (pinned by `W/tests/memory/negative/own_via_limit_address_of_chain.c`). By the same rule, so does `bump(&n->next->value)`.
- **Instead:** state the class (any later use of the node that opens nothing itself) and name both readers. Pin the address form, and extend T-U2's search and Audit U to it.

## Should fix

1. **`pop_macro` in the primary file.** `h1.h` defines `N` as 3, pushes it, and redefines it as 4. `a.c` writes `#pragma pop_macro("N")` before `h2.h`. The primary file neither defines nor undefines `N`, so both nets miss it. The pragma is accepted (`W/tests/scalar/source_push_macro_plain_literal.c`). Count its operand as an undefined name.

2. **4(b) "anywhere in that file" refuses more than the plan tells the user.** "What a user may have to change" speaks of a `#define` above the `#include`. A `#define N 16` *below* the includes, with a header prototype `int sum(const int *a, int N);`, is refused too. Limit it to directives before the last user include, or say so. X-macro lists and `NDEBUG` in a user header also deserve naming on the page.

3. **The reporting place is ambiguous.** "Once per macro at its `#define` or `#undef` line" does not decide the line for the idiom `#define N 3`, include, `#undef N`. Say: one report per name, at the `#define` in force for (a), at the first directive for (b). The place itself agrees with `static_header_named_by_macro.c` (L7) and invariant 7.

4. **"Completed after the include" depends on the pin move's Commit 2.** Today `cerastes_owns(*p)` over a structure completed later is EDG's `incomplete_type_not_allowed` (`W/tests/annotations/negative/fn_type_contract_owns_incomplete.c`). The flag that lifts this lands in the pin move's Commit 2, but S18 waits only for Commit 1. The test's `expect:` line would then flip at the later merge. Wait for Commit 2, or use a contract that does not need the flag.

5. **An audit after its commit.** "Audit H's second half on this cut if session 1 still runs, else Audit M (Opus, 60 min) in session 2" commits `src/` without an audit. `W/.claude/agents/orchestrator.md` puts the audit before the commit. If session 1 cannot audit Commit 2, it should not cut it.

6. **The Fable count contradicts itself.** 1715 allows a Fable audit in session 2 "unless Part H's Commit 2 opens it"; §3 makes that audit Opus. The "second half" in session 1 would be a third Fable call after the advisor and Audit H. Name each call's model.

7. **The checker cannot see U2's range.** `insert_unfolds` puts the `Unfold` into a flat list, and one declaration can become several statements. The VIR has only `inserted` and `at_head`, so "written in the range" is not decidable in `check.cpp`. Store the extent beside `when`.

8. **"The end of the statement" for an `if`.** If the range includes the branches, `if (have && n->next->value > 0) { have = 0; }` loses its condition and keeps the false alarm. Say that the range ends with the controlling expression.

9. **S15's session 3 may share a function.** Its plan reads "As session 2 for item 7's shapes", and session 2 edits "the private-name exemption". That exemption uses `array_of_integers` (called from `contract_variable`). §1 calls this landed before S18 starts; make it a named check in Step 0.

10. **A typedef repeated in the `.c` file.** "Every declaration outside the primary file" refuses `typedef struct s s;` written again after the include, a common C11 form. One declaration outside is enough, since a repeat must name the same type and item 3 judges the target.

## Notes

- **Corpus count (grep, one include level, 138 quoted includes):** three tests define a macro that a directly included user header names: `macro_channel_user_header.c`, `pp_pragma_user_header.c` and `static_header_named_by_macro.c`. All three are `rejected`, so I expect no flip from item 4.
- **U's disjunction** covers a shorter prefix read by a longer chain under `have` and directly under `!have`. `note_chain` drops repeats today, so the briefing must say "merge the conditions", not "skip a known prefix".
- **Plain locals:** a `Local` whose `Var::address_taken` is false lowers to a Viper variable (`W/src/vir/lower.cpp:4467`). `have = have && n->next->value > 0` stays a false alarm; name it in the pins.
- **`writes_local`** sees `Assign`, `Decl` and `AssignE` only, not `GhostAssign`, and sits in an unnamed namespace.
- **§1's table** omits `src/backend/il_query.h`, where the new declaration maps go. The function names and lines I sampled are right.
- **"Not built" for U:** 1712 tells the owner only about the root variable. The kept walk's head and step and the 1421 `unfold` are further exclusions; add them there.
- **Size:** Commits 1 and 2 with three tables, the advisor's read and a 120-minute audit look tight for one session. Session 3 is the likely outcome; the split points allow it.
- **Slip of mine:** one command contained `cd /dev/null`, which failed and changed nothing.
