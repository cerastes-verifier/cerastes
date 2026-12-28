# Counsel report 1, S15 session 5 (draft 1 of record 0078 item 10), 2026-12-28

**Proceed after the changes** (A1, A2 blocking in the text; A3 to A7 should fix). Questions: 4 answered (1, 2, 4, 5), 1 sent back (3, the owner's).
No wrong program found that verifies under the draft with a verified callee. `lower.cpp` = `src/vir/lower.cpp`, base + Part P.

## 1. The draft's text
**A1 (blocking; as drafted it rejects correct programs, and removes a fact's only support). Do not leave the distinctness row out; state the fact in the `requires`.**
- The `internal` entry row (28310-28327) is one of FOUR places that use `p != q`. The others:
  - the return row (28591-28613), for every `exclusive_pair`, category `permission`, "may be the same object";
  - the fact `p != q` that `f__wf` takes as given ("the fact Silicon derives from the two `acc`s", 14987-15033);
  - the call rows (22640-22665), which stay.
- The hand run hid the return row. `hand/c_allconst.vpr` has `assert p_p__0 != p_q__1` TWICE (lines 52, 53: entry, return). Silicon reported 52 and assumed it for 53. With only the entry row gone, the correct `f` fails at 53 with a USER error.
- With both rows gone, the return's `perm(L) >= write / 2` rows no longer see the sum: `requires(owns(*p)) ensures(owns(*p) && owns(*q))` with `p == q` passes each row on one half and fails only in Viper's own postcondition (fail closed, `internal`). And the `f__wf` fact would have nothing behind it.
- **Instead** (tried: `c_allconst_fact.vpr`, `f` verifies and exactly the two call rows fail): under both guards, the `requires` states `x != y` for each pair the rows name where the two amounts can fit in one cell. Every call already asserts it, so it is no assumption, and all rows stay. In `f__wf`, leave the fact out for such a pair of the `ensures`.
- **It is wider than "every leaf `const`" and wider than `owns`/`owns`:**
  - (i) `owns(*p) && reads(*q)`: half + a fraction fits in one cell; `exclusive_pair` covers it, no hand text does.
  - (ii) `struct rec { const char name[8]; int n; }`: with an array member the row compares only the FIRST leaf's first slot (`overlap_pairs`, 13620-13645), here a `const` one, although `n` is whole. Whether Silicon gets it from `n` is untried.
  - (iii) two different types (`owns(*outer)`, `owns(*item)`): one row per pair of cells, some with both cells `const`.
  - So write the condition per ROW (both cells of the row at the const share, or one at the share and one read), not per type. Hand texts owed before code: (i), (ii).

**A2 (blocking; two readings). "A leaf is `const` when a member on its path is" must say: on the path BELOW the atom's place.**
For `struct outer { const struct in k; int m; }`: `owns(*o)` gives `k.x` at the half, but `owns(o->k)` is both "an atom that names the member" (`write`) and "a member structure" (half). Take the type of the place: `owns(o->k)` asks `write`, as `owns(*q)` with `q = &o->k` does; `owns(o->in)`, `in` not `const` with a `const` member, gives the half on that leaf. Pin both.

**A3 (should fix; trust boundary, put it to the advisor by name). A function without a body.**
`requires(owns(*p)) ensures(owns(*p) && p->id == v)` is an ordinary contract for a C library that sets `id` through a cast. A heap caller now keeps the other half and `id`'s old value, so after the call it holds `false` and everything behind verifies. Same class as a false `reads` contract (trusted), but new here and easy to write. Least: a sentence in the record and on the page ("`owns(*p)` never lets the function change a `const` member; a contract without a body that says otherwise is false; use `owns_block`"), and Audit M told. If the advisor calls it unsound, it goes to the owner at once.

**A4 (should fix).** `must_init` / `ref_to_uninit` over a type with a `const` leaf is not in the draft. No body can keep `must_init` there (it cannot write the leaf). Refuse both, as record 0043's amendment of 2026-12-25 keeps them refused over a pointer to `const` (0043:359). Pin.
**A5 (should fix).** The loop limit is too narrow: `owns(*c)` in a loop clause also fails for a pointer PARAMETER that the function holds by `owns(*p)`, on a heap block too. That is the common case. The same atom means the half in the contract and `write` in the loop: say so (and see 3).
**A6 (should fix).** `interface-notes.md` lets a `const` member be "an array of element structures"; the draft's positive list does not. The draft wins; correct the notes before il-analyst-v codes.
**A7 (note).** "never has more than the half anywhere": add "from its freeze on" (between allocation and freeze it holds `write`).

**The rest of question 1 holds.**
- Heap sum: caller's half + callee's half = the block's own `write`; a local or a global never has a second half to give.
- `>= write / 2` at a return is tight enough once A1 stands: `==` is needed only where a skipped freeze must show, which is the local's and the copy's own exit row (T-M row 2). `==` would reject a heap holder (`b_w_heaprows_eqhalf`).
- The `Owns ? write` term at 28547 must become the leaf's share; left alone it fails closed.
- Global `owns(g)`: `program_start` is the silent site (T-M row 3; `f_ps_write_mainstore` verified). It needs its must-fail test and the lint row.
- A callee that keeps the half: the local fails at its exit, the heap block at `free`. Both fail closed.

## 2. Nodes and payloads in C: settled, accept (fails closed)
"A list or tree node and a payload may have `const` members in C; every predicate row stays at `write`; an object of automatic or static storage whose type has both a `const` leaf and an `owning` or marked member is refused." The pin is in the plan's survey list, so the form is in scope. (Refusing, il-analyst-v's default, is also fail closed, but leaves a common C idiom out.) Needs:
- Encoder AND `check_program` (default deny) refuse the both-kinds OBJECT at: a local, a by-value parameter's copy, a global, a `static` local, a compound literal, and nested or as an array element of these. `interface-notes.md` refuses the TYPE: change that row. A `const` member that is itself `owning` stays refused.
- What can go wrong, one test each: a node that is an automatic object (`owns_block(&n)`: `permission`); a fold in a callee that holds only `owns(*n)` (must be `permission`, not Viper's own fold error, which is `internal`: `fold_node`, 11545 ff.); a `reads` instance; an unfolded node lent under `owns(*n)` and folded after the call (verifies, the caller kept the other half).
- C++: such a type has no usable object at all, so refuse it at the `const` member. `fnptr_node_reject_const.c` then keeps `L13` in C++ and flips in C only; the file needs a mode split (owner's word, see 5).

## 3. Arrays of structures with `const` members: the owner's (fails closed)
- Plan §8: a form that is not in §2 is pinned at once (M8) and listed as a deviation; widening is his. Default while he is silent: refused and pinned.
- **Do not build it tonight after 23:00Z.** It adds a freeze method kind, a lint rule and a SILENT site (`agg_array_start_rows`, T-M row 5), behind Audit M and just before the joint check's join at about 02:00Z. Ask: (a) its own commit with its own audit in session 6 (recommended), (b) M8.
- Refusing the range atom and the heap view now is right: accepting `owns_range` at `write` today would change its meaning later.
- **Put the loop atom (A5) in the same question:** T-M rows 11 and 13, a share per leaf. It is the same kind of hole, and the draft sends it to M8 without asking him.

## 4. The forgotten `const` member: settled, keep the approved rule (fails closed); correct the reason
The brief's reason does not hold for automatic loop places: they keep a value held below `write` by themselves (34783-34788). Better reasons: an automatic `p->id == old(p->id)` would be ASSUMED for a function without a body, and would contradict a contract as in A3, for every storage. On the page: name the members, or restate the equality; a heap caller keeps the value, a local's or a global's does not. List it for his review with an M8 row.

## 5. The pins: the owner's word on every line; ask now, together with 3
The 15-minute rule does not cover `expect:` lines, so a late question can hold Commit 8. Ask with the predicted outcomes and apply each only if the build gives exactly that:
- `reject_struct_const_member.c` and `fnptr_cell_reject_const_member.c` to `verified`;
- `struct_array_reject_members.c` loses **L26** (the plan's L31 is the `volatile` member);
- `const_arr_reject_element_leaves.c` loses L39 (not on the plan's list);
- `fnptr_node_reject_const.c`: `verified` in C, unchanged in C++, split by mode.
Nothing else must be asked before the code, unless the advisor takes A3 as unsound.

**Checked:** the draft; T-M, row shapes, interface notes, IL evidence, T-F; record items 1, 2, 5, 7, 10; plan §2, §4, §6, §8; the `lower.cpp` lines above; the `c_allconst*` and `b_bump` texts and outputs; pins 4 and 5. **From the brief or reports, unverified:** the count of 13 places, the encoder line numbers, the other hand runs, that the loop's `owns(*c)` fails for a parameter on a heap block (read from T-M row 11, not run).
**Needs** (il-analyst-l, before code): hand texts for `owns(*p) && reads(*q)` over an all-`const` type and for `struct rec { const char name[8]; int n; }` under two `owns`, each with the `requires` fact and without it.
