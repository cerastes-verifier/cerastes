# il-analyst-g, M4.7 session 5: the spike S62 (e): the address of a pointer local as a by-reference argument (record 0076 item 17), about one hour

Read first: `$S/briefings/common.md`; record 0076 items 13 to 17; the plan `$W/.claude/plans/m4-7-function-pointers.md` §2 (S62 (e)) and §6 "Part N2"; record 0032 (address-taken locals as cells), 0070 items 3, 11, 12, 0071 (inserted unfolds: address-taken node variables); `$S/il-analyst-e/rows.md` (the rows Part N1 emits), `$S/il-analyst-c-report-1.md` (how the last spike spliced), `$S/auditor-report-6.md`. Role `il-analyst-g`: reports `$S/il-analyst-g-report-<k>.md`, state, scratch `$S/il-analyst-g/`. **You edit no file of `$W`**; the build `$S/frozen/n1f/` (Part N1 in it), checkout `$S/n1f-wt`. Your share: 2 Silicon runs.
**The programs** (what a user writes):
```c
struct node *head = NULL;           /* or malloc'ed */
CERASTES_FOLD(nodes(head));
push(&head, 1);                      /* requires owns(*n) && nodes(*n) */
nodes_filter(&head, p);
CERASTES_UNFOLD(nodes(head));        /* reads x's value in its cell */
```
**Step 1, the spike** in emitted form (splice cerastes's own emission: the caller's cell for `x`, the fold and unfold over the value it holds, the call rows with `&x`): the positive over push, filter, dispose by reference and by value; twins as S62 (c)'s: `assert false` at each point; a stale copy (`struct node *old = head;` used after a call that may change `head`: must fail); the list lost at the scope's end (`leak`); `head` overwritten while the instance is held; two locals; the local uninitialized; `x` whose value is null; the block of `x` ended while the callee's pointer is kept. Which rows need nothing new?
**Step 2:** what today's build says of each program (the pins: `pred_reject_call_address_taken_argument.c`, `own_list_unfold_addr_taken.c`, `own_list_store_through_alias.c`), and what the code needs, by function, in the encoder (the instance's, `fold`'s and `unfold`'s argument over an address-taken local; the argument reader; "its address is taken only as such an argument": how is that decided, by a scan of the function's uses?), in `check.cpp`, in `lower.cpp`, in the lint: sizes in lines; the hazards an auditor should attack; what stays refused (a loop that carries the instance of such a local, an `owning` list variable, every other use of `&x`).
Report 1 with the table of runs, the verdict against the plan's row (verifies with every twin failing: item 17 is built; else pinned), the interface notes. Hand back.
