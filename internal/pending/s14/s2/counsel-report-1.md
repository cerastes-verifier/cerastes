Two questions answered, none sent back. Q1: build it, after the text changes 1 to 3 below. Q2: keep the text, with two corrections.

# Q1. Question 1421 (b): the node opened again before the rows of a `return`

**Soundness first:** no unsound path found by reading; nothing was run. The exchange gives up a held instance for its body, adds no row and changes none. It can only turn a program whose failing row was "the node is folded".
**Answer:** settled: "1421 (b) is built as record 0071 item 6's last bullet says, in `block_returns` before its first row, over the site's own pointer; records 0038 item 9a(4) and 0071 item 14 name the block; one `expect:` line changes, any second one is a stop."

**The place is right.**
- Before `instance_returns` is required, not only convenient: its separation rows, folds and the snapshot `exm_L` read the leaf `p->next` (base lower.cpp:11366-11520), and both leak rows (0071 item 12, 0077 item 6) read that snapshot.
- After `atom_returns` costs nothing: an atom beside a node instance is refused (0071 item 4).
- `noreturn` and `missing-return` ends never call `postconditions` (base :24028, :35925), so no exchange stands there.

**The attacks you named, by reading:**
- *Two sites, `q == p->next`:* the first exchange frees `P(q)`, the second opens `q`, both block sites pass, then the separation row of the leaf `p->next` against `q` fails (`permission`). It stands before the fold on demand, which would otherwise close `q` again. This is the case that rests on the order: make it a must-fail test.
- *Result aliasing a parameter:* one exchange, then the pair row of `block_returns` fails.
- *`p` reassigned:* `block_ptr` gives the entry value, the same term the rows use.
- *Leak rows:* after the exchange `P(p)` is gone and `P(p->next)` is exempt through `exm_L`. A dropped list is another instance and stays reported. A walk not given back leaves `P(h)` unheld, so the guard is false.
- *Termination plugin:* its `inhale` at the `unfold` relates instances that depend on the heap (`PI_P`, NestedPredicates.scala:55-110). No measure is checked after a `return`'s rows, so the fact matters only if it contradicts an older one. No contradiction found; the audit should try one.
- *Lemma, `pure`, function type, guarded, marked or vlibc site:* the reader refuses each over a node (encode.cpp:9890-9950; 0074 item 16 (f)).

**Changes before the build**
1. (should fix) **Record 0038 item 9a(4) contradicts the bullet.** It lists what a landing may hold, and this `if` with an `unfold` is not in it; `landing_statement_problem` refuses it today (lint_viper.py:28702). Amend 9a(4), and 0071 item 14 for the new shape: over a formal or the result only, that pointer's node predicate, directly before the first block row of a `return`'s tail, never inside a `while`.
2. (should fix) **Which nodes.** "This record's, or record 0073's: a tree node, a node on a mutual cycle" leaves out a node with a payload, or with a link into another cycle. Write "whose pointee is a node (0073 item 1)"; the code asks `list_predicate_of`.
3. (should fix) **Say that such a site is unguarded** (0071 item 4). The draft (`S/il-analyst-l-b/edit.py`) ignores `r.g` and silently skips a node site that is not a formal or the result. Make both an `internal_error`.
4. (should fix) **The proof's sample is too small.** The briefing runs 60 if more than 150 must-fail tests change. In `S/base/vpr` at most 175 negative sources have an `ensures` over a node or a holder (my count by text, holders included), 135 of them expecting `permission`, `leak`, `lifetime`, `postcondition` or `fold`. Run every must-fail test whose Viper changes, in one mode at least, and compare category and line, not only the verdict. A changed category or a lost second error is a changed `expect:` line: the owner's word covers one file.
5. (should fix) **The pin.** It becomes a positive: move it out of `negative/`, correct its `Pins:` line, and add the rule's own must-fail tests (invariant 2): two sites with `q == p->next`; the list given away before the `return`; an empty list where the `ensures` says `h != NULL`; a `return` in a loop.
6. (note) Now untrue: `internal/notes/m8.md`:988, handoff §3, §5 and §8. The owner's answer is only on branch `m5b`: copy its words into this branch's `internal/questions.md`. My search found no page sentence that names the limit.
7. (note) Log as deviations: a commit and a flip outside the plan (its "Flips" allows Commit Q's two), and `unopen.py` in place of `unwand.py`.

**What the audit must attack**
- `p`'s node freed or given away while another held list may have the same address (`q == p` undecided): does the guard open `q` and let `p`'s rows pass on a path that a program can reach?
- A list reversed or rotated in the body, so that old and new nesting facts meet at the exchange: put `assert false` behind it.
- The two-site order above, with the sites swapped, for a tree and for a mutual pair.
- A kept walk whose head is not `p` (`n = h->next`), and one left by `return` inside an outer loop: leak rows after the landing.
- By altered Viper: the exchange over another pointer, without its guard, behind the first leak row, inside a loop. The lint must refuse each.

**The alternative:** a VIR statement written by the reader. Not taken: `is_predicate_loop` and `stmt_holds_fold` would see it, and a loop with a `return` could become a predicate loop.

# Q2. Record 0077, items 3, 7 and 11

**Soundness first:** fails closed. **Answer:** settled: "clarifications of 0077 items 3, 7 and 11; one narrows the clause (`cerastes_old` refused); no new read by the advisor."

- *Item 3:* more checked lines, proved at entry and at the back edge; nothing new is assumed. Keep.
- *Item 7:* text only. Keep, but the code still prints `<when>` where the expression has a text (`k.when->c_text`, `keeps_give_back`). Make it unconditional, or say both.
- *Item 11, `decreases`, guards:* `pgw_` calls only `pg_`, so the empty measure is right; the guards are the ordinary evaluation order. `guarded_conjunct` (`g || c` for `!g ==> c`) is equivalent; `encoding.md` is its place.
- *Item 11, `cerastes_old`:* a narrowing, not a clarification. It fails closed and no program of the plan needs it: list it as a deviation.

**Two corrections**
1. (should fix) **"A getter that returns a pointer ... included" says more than was tested.** `pred_walk_getter_pointer.c` returns a callback. For a data pointer the literal `NULL` is `Expr::Kind::Null`, which `keeps_split` does not take as a literal, so `g(v) == NULL` looks refused. Write "a `bool` or a callback", or probe a data pointer and state the result.
2. (should fix) **Say that a conjunct reads no permission.** `when` is assumed inside a `package` and proved later in another state, so a `perm(...)` in it could be false in the first and true in the second. None gets in today: `ptr_use` returns early in a contract context (lower.cpp:7574). But `keeps_side` takes every obligation it is given. Make one that holds `perm` an `internal_error`, and give it to Audit F, point 5.

# Checked
Read: the diff of both records; 0071 items 1 to 14; 0073 items 1 to 10, 17, 18; 0077 whole; 0038 item 9a; the owner's 1421 on `m5b`; `ret`, `postconditions`, `block_returns`, `instance_returns`, `leak_row` at cac04e8c37; the pin and its Viper; the K2 lowering and reader in the working tree; `part-f-rows.md` (b1); the plugin's source.
From reports, not checked: the T-O times, "0 unexplained", the 6,318 equal rejection outputs.

# Needs
Nothing blocks the build. Before Commit E: the list of changed must-fail tests with category and line before and after (il-analyst-l-b), and the audit's report.
