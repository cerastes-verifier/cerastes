# Audit R: the repair of the dropped atoms (record 0087 item 7), with F5's one repair. Build r2 against base and b1

**Verdict: PASS on soundness. No false claim verifies on r2; blocking list empty.** One regression to repair before the commit: S1, a mapped error of the base is now exit 3 with no mapped error.
Programs S/auditor-R/progs, logs S/auditor-R/logs/<name>.<std>.<build>.log. 310 programs, 321 runs on r2: 224 exit 1, 43 exit 2, 20 exit 3, 34 verified; I checked that the 34 are right programs. Of the false claims I ran on the base, 50 verify there: 47 are exit 1 on r2, 3 exit 3 (N1). All on the lane.

## Question 1: false claims
All refused on r2. Forms, with false claims at the entry and, for a part, true at the entry and false later (r13, n01, o02, s04_leaf_late, x17, x18, l1_*, l2_live_ends) or the reverse (r14, n02, o03):
- guards: `!`, `!(..)`, `?:`, `&&`/`||` nested, casts, arithmetic, an index variable, `ps[1] != &z`, bool, unsigned; an atom behind an earlier false or true clause;
- cells: ranges (constant and symbolic count, offset, elements of structures, rows, matrices), local and global arrays, `char` blocks, `**pp`, `s.p` by value, `n->next->v`, the cells of earlier and later atoms, owners that are address-taken, global, static, a leaf, a parameter, two at once;
- atoms: `owns`, `reads`, `live`, `owns_block`, `owns_vlibc_block`; one block claimed twice (o09_*, v3_*);
- `while`, `do`, `continue`, `break`, nested (outer, inner, both; s01_*); 11 programs in C++20: same outcomes.

By reading (r2-wt/src/vir/lower.cpp, equal to the working tree):
- **"Same term, so no row"** (34270) is sound: the user's clause lowers the same read and asserts that term. One read it does not lower: the pointer of `owns(*q)` with `q` itself address-taken (22100, `reads_heap` is false). Its default is null, and the row `q != null` (34915 ff.) fails: fail closed. Reads without an `InvRead` (named arrays, read-only blocks) have their bound and flag rows in the clause.
- **`order_read_through_sites`**: the order only decides what is framed. The rows, the pair rows and the leak row still stand; Viper's own invariant check catches any difference between rows and invariant (as exit 3). Framings are asserted last, after the ghosts, at both places.
- **`inv_reads_.clear()` elsewhere**: predicate instances and measures (36808, 36983) take a variable or `*n` only (c10 refused); `KEEPS` stands in loops that carry no other place; array parts refuse such a guard (n05). Nested loops lose no kept read: the body is lowered after the clauses (37225).
- **Contracts** have no such hole: order errors are reported at the clause (c01, c04, c05_ensleafo, c06), false claims at the call or the return (c02, c03, c05, c08). A `check` holds no atom (c09).
- No inhale, assume or axiom is added.

## Should fix
**S1. Exit 3 in place of the error** (regression; wrong programs only). `order_read_through_sites` marks only the atom it moves the owner for (`moved_before_.insert`, 38303). A second user's atom behind the same owner is not marked, so `wblock_rows` reads its pointer and guard before the owner's rows. `owns_block(t)` of a structure with an owning member is enough: the front end adds `t->x`.

| Program | base | r2 |
|---|---|---|
| e02_w_freed (`w` address-taken, freed before the loop; C++20 too), e10_global, e15_two_clauses | exit 1, mapped | **exit 3, no mapped error** |
| e04_body_dangle, e12_body_free (freed in the body) | exit 1 | exit 3 beside mapped errors |
| s06_f5_after_freed (F5's form; the owner moved by `order_written_through_sites`, 38157) | exit 2 | **exit 3, no mapped error** |

*Smallest repair, by reading, not built:* in both functions, when an owner's site moves, mark every user's atom after it that reads through that owner (`site_reads_through`). Only loops with a moved site change. Right twins that verify today: e02_ok (the base refuses it), e11_null_ok.

**S2. A class of right programs lost that the record does not name, with a text that misleads.** Base verified, r2 `permission`: `owns_block(u)` first, then `u->peek == NULL || owns(*u->peek)`, or `reads`, or `live` (z01_{owns,reads,live}_after_block, z01_guard_{owns,live}). The user already did what the page says ("write the permission that gives the object first"). For `live` there is no way out except, for a local's block, to leave `owns_block(u)` out (z02_auto_* verify). The same for `live` behind an owner (z03_adr_live, z03_adr_guardlive). They cannot be kept cheaply: the clauses of `owns`/`reads`/`live` stand before every site's. Recommend: accept; name the class and `live` in the record and on the page, one pin with `live` (no `loop_atom_read_*` test has one), and for these atoms a text that says they are read before every `owns_block`.

**S3. Sentences against the code.**
- Record, first bullet, and page (memory.adoc:2849, "the ranges of the invariant"): no range can be written in an invariant (range_reject_range_in_invariant.c). They are the ranges that the function holds.
- Record: "Every other loop keeps its Viper" is false. t03 (a true claim behind `a[0]`) gets another Viper and no row, and so does a loop with a moved site. True is: a loop without a written atom that reads memory keeps its Viper.
- Record and page: "`owns` and `reads`" are read first; so is `live`.
- Page: "the objects of the permissions written before it" does not hold for an `owns_block` of a block without an owning member (z07_intblock, z07_stblock: refused on both builds).
- Five comments in lower.cpp and the head of the `siteread_*` self-test cases cite "item 6"; the record has it as item 7.

## Notes
- **N1. Exit 3 that the base has for the same claim behind a guard that reads no memory.** Now reached behind one that does: `owns_block(v)`, `v` an owner by name, null under a true guard (m03_rng, n06_merged_lost: base verified; plain twin m01 exit 3 on both; the row at 39618 is written only for an unguarded site); `reads(*q)` false at the entry's guard and true later (l1_reads: base verified; l1k_reads exit 3 on both; 34933 compares with an amount of none); a dangling `t` with an owning member (e03: base exit 1; plain twins e07, e08 exit 3 on both); m03_rngfreed (base exit 1). e01_u_freed and z06_walk: exit 3 on both.
- **N2.** I found no lint for the new row (one grep of lint_viper.py and lint_mutate.py).

## Question 2
Place: the clause's line at both ends; category `permission`; text right but for S2.
## Question 3, right programs that the base verifies and r2 refuses
z01_* of S2 (5); z01_block_before_block (known, order); z03_adr_{owns,reads,live}, z03_adr_guardlive (known class, but `live`). All 34 programs that verify on r2 have a guard or a pointer that reads memory (I ran the base on 9 of them; it verifies 8). Gained: e02_ok.
## Question 4: F5
B1's six: exit 1 on r2 (13 to 136 s); the seven base twins exit 1. Right: k3_block_pvdata, k1, g4_true (271 s), h1 (179 s), v1_nguard_ok, v4_q_ok verify. Wrong v1, v2, v3, v4: exit 1. Gate: I compared the regenerated trees: r2 against b1 differs in 12 of 39930 files, all `written_atom_member*`, and has 160 new ones.

## Not run, not determined
- v5_replaced_n (600 s limit): not measured. Predicate bodies (c07: my program was refused for its member type), quantifier and `old` in a guard (x10 my syntax; x07 refused for another reason), `*this` in C++ (my program was wrong); references are refused.
- No refusal corpus, self-test, mutants or native runs. The regeneration itself is the builder's. The repair of S1 is not built.
- At 9 to 10 jobs the box's ssh reset two runs of mine; I ran them again at 5. One `cd` to the worktree in a compound command, against the rule; no effect. No process of mine is left here.
