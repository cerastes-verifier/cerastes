# il-analyst report 1 (M4.5e2 session 3): the re-survey, the offset's VIR shape, the consumer list, C0's plan

Instance 1. Tree: worktree `m4.5e2-s3`, base `aeffe16c`. **No change was made under `src/`** (`git status --short`: empty
at hand-back). Everything below is read or compiled in a throwaway copy `build/m4.5e2/il/x/src/` (scripts:
`build/m4.5e2/il/{compile_x.py,variant.sh,enclosing.py,classify.py,fnat.py}`). Nothing ran on the box (none needed).
Line numbers are the tree's now (aeffe16c). "Read" = I read the lines; "listed" = found by compiler or grep and
named, the body not read in full.

## 0. Method and its honesty limit

The briefing asked for the compiler's list by changing the type or name of what consumers read as a range atom's base
and count. **That cannot be done as written**: the base and the count are `Expr::a` and `Expr::b`, members shared by
every node kind (thousands of reads), so renaming them lists the whole program. I used the four names only atoms have
and compiled each variant over all 30 TUs of `src/` (`-fsyntax-only`, the copy's include paths; the clean copy gives 0
errors):

| variant | rename in the copy's vir.h | error lines | functions |
|---|---|---|---|
| e1 | `AtomKind::OwnsRange`, `ReadsRange`, `is_range_atom` | 301 | 142 (incl. ~85 self-test builder lambdas) |
| e2 | `AtomSite::atom` (every reader of any atom site's node) | 518 | 110 |
| e3 | `Expr::Kind::Atom` (every expression walk that handles atoms) | 29 | 28 |
| e4 | `Expr::atom` (the kind field, read through a variable) | 179 | 69 |

The union is 143 non-self-test functions (`build/m4.5e2/il/consumers-compile.txt`, raw errors `e1..e4-*.txt`,
classification `classify-all.txt`: 53 mention a range token in their body, 90 are cell/owner/block-site code that holds
an `AtomSite` and skips or ignores range sites). **The weakness the advisor named is not closed by the compiler:** a
reader that takes a range atom out of a variable of another type (a `const Expr&` that came from `site.atom`) is caught
only if its origin is caught. Every origin is: a range atom reaches a reader through `AtomSite::atom` (e2), through an
expression walk on `Kind::Atom` (e3) or through `e.atom` (e4); the one other origin is `Builder::range_atom`'s product
at the encoder. The residual risk is therefore a reader that takes `s.atom` and reads only `->a`/`->amount` and no count
(offset-blind by design: the key readers), listed as "offset-blind" below with the reason. **Recommended complement for
C3 (compiler-enforced):** give the range helpers a REQUIRED offset parameter (section 3) so the compiler lists every
caller then; a default argument would repeat the weakness.

## 1. Re-survey (plan 5.2 and section 8's C1 to C4), located by function name in this tree

Plan numbers were read at `d3438ec6`; the shift is 600 to 1,000 lines in lower.cpp.

| Site (plan) | Function now | Line now | What Part C does there |
|---|---|---|---|
| C 4699 PtrDiff refusal in an annotation | `check.cpp` `expr`, `case Expr::Kind::PtrDiff` (err "a pointer difference ... in an annotation is not accepted yet") | 4696-4702 (the `pointer_arithmetic_position(ctx)` test, 4698) | C2: accept in Requires, Ensures, Annot (invariant, check, measure refused by the new flag, below); keep `pointer_pair_rules` (4709) |
| C 4720 ElemAddr of Add/Sub form | `expr` `case ElemAddr` (Part A backstop, text "of an array element in an annotation is not accepted yet") | 4723-4726 | C2: lift for the value forms in Requires/Ensures/Annot at the positions the record builds; keep for a base that is not a parameter (contract) |
| C 4727-4739 / 4757-4770 | `expr` ElemAddr in a contract; `contract_elem_ok_` | 4731, 4760-4763 (text "used as a value ... M4.5e2's"), set at 4155-4191 | C2: a value-form ElemAddr gets its own admit set (NOT `contract_elem_ok_`, which means "operand of `p[e]`"); require `e.a->kind == Formal` for the value form; exclude an ElemAddr whose type's pointee is an array (`&m[k]`) |
| C 5681 `pointer_arithmetic_position(Ctx)` | static member | 5681-5684 | C2: becomes a non-static member (reads `fn_->pure`, the measure flag); today `Ctx::Body/LoopCond/Assert` only |
| C 5688 `pointer_pair_rules` | member | 5688 | unchanged (operands rule); also for annotations |
| C 5808-5816 ordering in an annotation | `expr` Binary relational, text "an ordering of pointers in an annotation is not accepted yet" | 5808-5816 | C2: accept the statement meaning in Requires/Ensures/invariant/check; refuse in a measure |
| C 2035-2040 range atom base not a parameter | `range_atom_operands` | 1991-2065 (`array_atom`/`row_atom`/global branches 1996-2030) | C2: add the offset operand test (section 2); base stays a bare `Formal`; offset only with a `Formal` base (never `array_atom`, never `GlobalAddr`) |
| C 4705-4711 atom on one element, C 2836-2876 forall pointer argument, C 5988-5998 apply pointer argument | `forall_shape` (2830; texts 2845, 2868-2875); `apply` (6022; pointer-argument test 6110-6132, text "record 0062 item 4: M4.5e2") | 2830-2920; 6022-6140 | C2/C4: accept an `ElemAddr` argument whose root passes today's base test (a `Formal` in a contract; a pointer variable or named array at a loop/check site) and whose offset is a constant/parameter integer; keep "two homes" (M8) texts for non-parameter bases (trap 3) |
| `range_sites` (record 0060 item 1) | `range_sites` | 1692-1757 | unchanged on purpose (key = parameter; offset-blind); a case that two atoms at different offsets on one parameter stay refused |
| `atoms()` partner rule | `atoms` | 1759-1960; the partner test 1919 `atom_partners(a, partner)` | the ONLY partner rule the lowering rests on (section 3, row V3); `atom_partners` compares offsets |
| `place_root` has no step for ElemAddr | `vir.cpp` `atom_place` | 2075-2142 | unchanged (the key stays the parameter) |
| `range_atom_value` | lower.cpp | 10365-10522 | C3: bounds with the offset (the `lo` below) |
| call rows | `call_atoms` (S built 14738-14758; shape 14936; separation 15077/15113; sums 15125, 15603; marked 15485; type range / flags 15348-15370, 15521-15533) | 14665-15630 | C3 |
| Part X `struct_pointer_rows` | lower.cpp | 15637 | no atom read; no change (one regression case) |
| return rows | `atom_returns` (18670; 19065, 19176, 19202), `range_returns` (19360; 19460, 19498-19596) | 18670-19620 | C3 |
| `f__wf` framing | `contract_read` (11979; 12135-12190), `wf_method` (30067; 30437-30506, 30683, 30701), `wf_keep_facts` (29771; 29803-29839) | | C3 |
| loop range place | `range_places` (20533), `range_place_hit` (20434), `range_row_amount` (20446), `range_marked_rows` (20495), `inv_range_chain` (6600), `inv_framing_any` (6750), `loop` (22803; 23302-24730) | | C3 (bounds at entry values) |
| quantifier read classes | `fq_ival` (11477), `fq_slot_from` (11490), `fq_base_formals` (11288), `FqClass{arg,c}` (11160), the `Fq` args lowered at 11551 | | C4 |
| pure application framing | `pf_atom_quants` (28727), `apply_frame` (28878), `apply_conjuncts` (28929), `apply_inv` (29251), `apply_check` (29396) | | C3/C4 |
| trap 1: value-position ElemAddr in a contract | `elem_addr` (14096): the two loud sites 14123-14135 (Add/Sub with `cmode_ != None`; any ElemAddr with `cmode_` not None/Inv) | 14096 | C1 replaces them |
| PtrDiff / ordering in an annotation | `lower_node` PtrDiff 13871-13878 (loud); `binary` 14340-14351 (loud, ordering) | | C1 replaces them |
| Builder | `Builder::range_atom` | vir.cpp 999-1012 | C0: offset parameter; `c_text` spelling |

**Two findings of this re-survey that change the plan's text:**
1. *Trap 4 / the `decreases` gate "check.cpp cannot tell".* It can (`grep '[^_a-z]measure('` over check.cpp: exactly two callers, 1430 and 3428). A function's `decreases` (check.cpp:1430) and a loop
   measure (3428) both run through ONE function, `measure(c, ctx, what, memory_ok)` (3130-3151). A flag `in_measure_` set
   around `expr(*c.expr, ...)` inside `measure()` covers both. (Reports 3 and 5 looked at `Ctx` and `in_loop_measure_` only.)
2. *A `check` is lowered with the code's semantics* (READ for the `check`: `Stmt::Kind::Check`, lower.cpp:17800-17820, calls
   `full_expr` with no mode change; `binary()` 14345 and `elem_addr` 14123-14135 test `cmode_ != None` for "in an
   annotation"). For a loop invariant the mode is `CMode::Inv` (assigned at 22152, 22179, 24386: I read that those lines
   assign it, not what each path around them does): UNCLEAR whether every invariant lowering runs under it. A `check` cannot
   be told from code by `cmode_` alone. Item 7's ordering in a `check` is a statement; today it would lower through `ptr_order` (a
   `pointer-comparison` row). C1 needs a lowering bit `annot_` (set around the `check`'s expression when
   `!s.from_assert`, and around invariants) independent of `cmode_`. See question Q1.

## 2. The offset's VIR shape (proposed; nothing built)

- **The field.** `Expr::c` (the third operand, unused by `Atom`) holds the offset of a range atom (`AtomKind::OwnsRange`,
  `ReadsRange`); null = absent = zero. `a` stays the bare `Formal` (or, for `owns(g)`, the `GlobalAddr`), `b` stays the
  count. Why `c` and not a new member: `reads_heap`, `has_range_atom`, `fq_base_formals` and every generic
  `{e.a, e.b, e.c}` walker (vir.cpp 1918, lower.cpp 28076, 11315) already recurse into `c`, so an offset that reads no heap
  is walked like the count; a new member would be walked by nobody. An element atom `owns(p[i])` is the range atom with
  `c = i` and `b = Const 1`; its `c_text` keeps the user's spelling (`owns(p[i])`), which messages use.
- **Builder.** `range_atom(kind, ptr, count, amount, loc, const Expr* offset = nullptr)`; `e->c = offset`; `c_text` only
  builds the `owns_range(p, n)` text when `offset == nullptr`; with an offset the encoder sets `c_text` (as the report 5
  recommends: "where the offset has no spelling, `p + ...`"). An accessor `const Expr* range_offset(const Expr& atom)`
  (null for absent) and `bool range_offset_is_zero(const Expr&)` (absent or `Const "0"`) in vir.h.
- **Structural equality.** New `bool same_range_offset(const Expr& a, const Expr& b)` in vir.cpp: both absent/zero is equal;
  absent against a non-zero `Const` is unequal; two present compare by `same_pure_expr`. `atom_partners` (vir.cpp 2144)
  becomes `... && same_pure_expr(count) && same_range_offset(a, b)`. (`p + 0` against `p` pair, as the encoder does.)
- **The printer.** There is none: VIR atoms are spelled only by `c_text`; no change.
- **check.cpp Atom rule.** In `range_atom_operands` (1991): `c` is null or an integer expression over parameters and
  constants (the count's own test, lines 2054-2063: not a bool, enumeration, pointer or float; `!reads_heap`; also no `Result`,
  no `Old`, no call: whatever the count test refuses), with `expr(*e.c, ctx, false)` and the same errors; **plus**: `c`
  non-null only if `e.a->kind == Formal` (never with `array_atom`, `row_atom` or a `GlobalAddr`: record 0065 item 1, M8), only in
  Ctx::Requires/Ensures (invariants: Part D), never with `implicit_atom`, and a `Const` offset must be `>= 0`
  (`p - k` is the encoder's refusal; a negative constant `&p[-1]` is built by the encoder and left to the shape line's `0 <= k`:
  check.cpp refuses a negative constant too, to keep the lowering's row as a backstop only; Q5).
- **Where the offset enters the lowering (C3).** `lo = off_of(root) + k`, `hi = lo + n`; the shape line gains `0 <= k` and
  `offset_of(p) + k + n <= len(block_of(p))`; the trigger stays `loc(block_of(p), slot)` (S52 (a): verified fixtures). Add a
  REQUIRED `const E& off` (null = zero) parameter to: `range_quant` (5755, 5761), `in_range` (5798), `range_shape` (5808),
  `range_disjoint` (13160), `place_disjoint` (13142), `leaf_in_range` (12930), `leaf_ranges_disjoint` (13023),
  `range_covers_cell` (13109), `cell_outside` (12976), `atoms_disjoint` (12986); and an `off` field to `S` (call_atoms),
  `Acc::Atom`, `RangePlace`, `ApplyConj`. The array-part uses of `range_quant` (4906, 9078, 9095, 9593, 26692: a structure
  leaf's array of constant length at its first slot) pass an explicit null: the compiler lists them.
  One accessor `E site_off(const AtomSite&, const Env&, ...)` lowers `s.atom->c` (null if absent) in the right mode, as
  `site_root` lowers the base.

## 3. The consumer table (work list of C0 and C3; goes to audit round C-b)

Sources: "C" = in the compiler's union (e1-e4); "G" = found by grep/read only; "NC" = in the briefing's list and not
found by the compiler (why in the last column). Reads: B base, L lower bound, U upper bound, N count. C0's default
for every row marked **E**: an internal error "range atom at an offset reached <site> (record 0065 item 8: C3)" at the
named line, with a self-test case (cases are in the new `selftest_cases43.inc`; names `e2c0_*`; each case builds a
program whose contract holds a range atom with `c = Const 1` (or a parameter) and calls/loops/returns so the
consumer is reached, and expects the internal error, using the harness's "lowering with a hook reports an internal
error containing X" form, selftest.cpp 591-627, of which I read the comments at 591, 597, 621 and 627 only; whether a program that check_program ACCEPTS and lowering refuses by internal error has a form WITHOUT a hook is UNCLEAR: the 627 form needs a hook and the 621 form needs check_program to refuse it; C0 may have to add a form: Q8). **O** = offset-blind on purpose (the reason is given); **M** = message
text only.

### 3.1 vir

| id | consumer | line | reads | src | C0 | C3 |
|---|---|---|---|---|---|---|
| V1 | `Builder::range_atom` | vir.cpp 999 | builds B, N | C | new optional param, default null; no error | the one producer; `c_text` rule |
| V2 | `atom_place` | 2075 | B (Formal index) | C | **O**: the key stays the parameter; case `e2c0_key_two_offsets_one_parameter` (two atoms, different offsets, still refused by `range_sites`) | none |
| V3 | `atom_partners` | 2144 | B, N | C | **E-by-rule, not by error**: compare the offset (`same_range_offset`); cases `e2c0_partner_offset_differs` (requires `owns_range(p, n)`, ensures `owns_range(p + 1, n)`: refused by check_program), `e2c0_partner_offset_same` (accepted by check; lowering's E then fires) | none |
| V4 | `same_pure_expr`/`reads_heap`/`walk` (AtomSite creation, 1858) | 1956, 1918, 1858 | walks a,b,c | C (walk, reads_heap) | **O**: generic; the offset in `c` is walked by `reads_heap`; `walk` does not descend into an atom | none |
| V5 | `collect_contract_atoms`, `loop_block_atoms` | 2214, 2261 | sites | C | **O** | none |

The lowering has **no partner rule of its own** (READ: `atoms_of`, lower.cpp 8166-8205, builds `FnAtoms` from `contract_atoms` and
counts requires atoms; `ens_amount` 10153 reads `site.atom->amount`; `same_place` 9413 compares key and path only): it pairs
an `ensures` atom with its `requires` partner by `amount` (set by the encoder, checked by `atom_partners` at check.cpp:1919). Of the briefing's "the lowering's partner match":
does not exist as a separate test; V3 is the one guard (plus the encoder's `finish_atoms` and `apply_owning`, which are
edg-backend's: encode.cpp 15927, 6475, comparing counts with `vir::same_pure_expr` at 6564 and 16149).

### 3.2 check.cpp

| id | consumer | line | reads | src | C0 | C3 |
|---|---|---|---|---|---|---|
| K1 | `range_atom_operands` | 1991 | B, N | C | accepts the offset operand (section 2) | none |
| K2 | `range_sites` | 1692 | B (key) | C | **O** | none |
| K3 | `atoms` partner rule 1919; ensures-needs-partner 1844 | 1759 | via V3 | C | by V3 | none |
| K4 | `init_markers` (marker on a range, 2300) | 2257 | B (key), kind | C | **E-by-rule**: a marker over a range at a non-zero offset refused by check_program (record 0060 item 12 meaning "the whole parameter range"; the marked rows' bounds are C3); case `e2c0_marker_offset_refused`. Q2 | C3 admits it (marked rows over `lo..hi`) after audit C-b |
| K5 | `struct_range_neighbours`, `holds_matrix_range`, `holds_struct_range_on`, `holds_struct_range` | 1657, 5877, 5889, 5902 | kind, B | C | **O**: pairing of a range over structures with the function's other atoms by parameter; the offset does not change which atoms exist | none |
| K6 | `pure_contract_rules` | 6235 | kind, B, N | C | refuse an offset in a `pure` function's own `reads_range` (M4.5f1); case `e2c0_pure_own_contract_offset` | none |
| K7 | `expr` `case Atom` (4291 outside req/ens: Part D text; 4321) | 3810 | kind | C | **O** (+ the Part D refusal text stays) | none |
| K8 | the Sequencer (check.cpp 6581-7300) | | | NC | **not a consumer**: a `Call` is a sequence point after its arguments (7053-7069); no range atom is read there. The interval test of "a call beside an access" is the LOWERING's, row L9 | none |

### 3.3 lower.cpp, the range atom's own rows

| id | consumer | line | reads | src | C0 | C3 |
|---|---|---|---|---|---|---|
| L1 | `range_atom_value` (own value / shape / per-leaf quantifiers, Method/Wf/Call/Ret modes) | 10365; N at 10379; shape 10380; quantifiers 10435-10510 | B, N | C | **E** at 10379 (`e.c != nullptr`): `e2c0_atom_value_offset` | `lo = off_of(root) + k`, shape adds `0 <= k` and `lo + n <= len`; per-leaf `range_quant(root, off, n, ...)` |
| L2 | `atom` (dispatch to L1) | 10525 | | C | via L1 | |
| L3 | `contract_read` framing (12135-12190: `lower(*s.atom->b)` 12178; `range_covers_cell`/`in_range` 12182-12183) | 11979 | B, N | C | **E** at 12178: `e2c0_read_framed_by_offset_range` (callee reads `p[0]` under `owns_range(p + 1, n)`) | the interval `lo <= q < lo + n`; the partners-by-path ensures row |
| L4 | `wf_method` framing (30437, 30454, 30492-30506) and `wf_keep_facts` (29803-29839) | 30067, 29771 | B, N | C | **E** at 29821 / 30455 / 30701 (first read per function) : `e2c0_wf_method_offset`, `e2c0_wf_keep_facts_offset` | rows over `lo..hi` |
| L5 | `call_atoms` S build (14738-14758: `x.root` bound, `lower(*atom->b)`, `bound_args[k] = x.root`) | 14665 | B, N | C | **E** at 14747 (one error covers S's downstream uses): `e2c0_call_row_offset` | `x.off`, bound to a local (the offset expression is lowered in `cenv`); `bound_args` binds the PARAMETER (not `p + k`) |
| L6 | `call_atoms` downstream of S: shape row 14936; separation 15077 (`leaf_ranges_disjoint`), 15113 (`range_disjoint`), 15060-15130 the "may be one object" messages; sums 15125, 15603 (`in_range` of a cell/other range against `x`); marked rows 15485; type-range and flag rows 15348-15370, 15521-15533 (`range_quant`) | 14665-15630 | B, N (through S) | C | covered by L5's error; each use listed so C3 carries the offset: `e2c0_call_separation_offset_vs_cell`, `e2c0_call_separation_offset_vs_range`, `e2c0_call_sum_term_offset`, `e2c0_call_marked_offset` (cases that reach each row; they pass at C3, are first the same internal error) | each use passes `x.off`; one dropped-offset mutation per row, failing the case named |
| L7 | `call` building `Acc::Atom` for a memory call (16033-16063: `k.count = lower(*site.atom->b)`) = the **interval of "a call beside an access"** | 15670 | B, N | C | **E** at 16061: `e2c0_unsequenced_call_beside_access_offset` | `Acc::Atom.off`; `cell_outside`/`atoms_disjoint`/`place_disjoint`/`range_disjoint`/`leaf_in_range` take it |
| L8 | `atom_returns` (18975: `site_is_range`; count 19062, 19201, 19215; `range_covers_cell` 19065/19202; `range_quant` 19176) | 18670 | B, N | C | **E** at 19062: `e2c0_return_rows_offset` | `range_returns` and `atom_returns` both pass the site's `off` |
| L9 | `range_returns` (19370: count 19379, 19411, 19459; `range_shape` 19498; `range_quant` 19503-19596; `in_range`/`range_covers_cell` 19460) | 19360 | B, N | C | **E** at 19379: `e2c0_range_returns_offset` | |
| L10 | loop range place: `range_places` (rp.base 20592, rp.count 20597), `range_place_hit` 20434, `range_row_amount` 20446, `range_marked_rows` 20495, `inv_range_chain` 6600 (6627), `inv_framing_any` 6750 (6800), `loop` (22803: 23302, 23346, 23374, 23510, 23613, 23883, 24063, 24730), `written_array_splits` 22274 (22305), `wblock_part_distinct` 26284, `wblock_splits_of` 26818 | 20533 and the rest | B, N (RangePlace) | C (range_places, inv_*, loop, writes_in_expr 20772), G (the others by call list) | **E** at 20597: `e2c0_loop_range_place_offset`; also the cell place's "not inside r" guard (`range_place_hit` against cells, 23346/23374): `e2c0_loop_cell_outside_offset_range` | `RangePlace.off`, bounds at the entry values of `p` and `k`; Part D lifts the written-parameter case |
| L11 | entry case splits of the loop (the `loop` body, 23883-24730 `range_place_hit` and `range_marked_rows`) | 22803 | B, N | G | in L10 | |
| L12 | markers: `site_marker` (10055), `call_atoms` 15485, `range_marked_rows` 20495 | | kind, key | C | K4 refuses; **O** after | |
| L13 | `has_range_atom`, `push_clauses` (28144) | 28076 | presence | C | **O** | |
| L14 | `pf_atom_quants` (28727: `lower(*s.atom->b)` 28737), `apply_frame` (28878; 28913), `apply_conjuncts` (28929; 28953), `apply_inv` (29251; 29287, 29342), `apply_check` (29396; 29443) | | B, N | C (e2 only) | **E** at each of the five counts (they read a callee's `reads_range(p, n)` to frame a `pure` function's reads): `e2c0_pure_apply_frame_offset`, `..._inv_`, `..._check_`: the callee `pure` function with `reads_range(p + 1, n)` is refused at M4.5f1 (K6), so these are reachable only through a CALLER's range atom framing an application's read class (record 0061 read classes against the caller's atom) | the caller's atom at an offset frames a class read at `q` iff `lo <= q < lo + n` |
| L15 (item 10 as written: the read class's base is the ROOT and the offset joins `i = q0 - offset_of(base) - c`, with the tie `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)`. The C4 cell below first said "class over the argument's own E", the existing code's shape and NOT the record's: C4 builds the record's form; Q7) | `fq_ival` 11477, `fq_slot_from` 11490, `fq_base_formals` 11288 (requires `e->args[i]->kind == Formal`: a `p + 1` argument is not bound at a call: a silent miss), classes `FqClass{arg,c}` 11160 | | arg base offset | G | **E** in `fq_base_formals` when an argument is an ElemAddr whose base is a Formal (trap 5's lowering half); `e2c0_forall_arg_offset` | C4: `FqClass` stays over the argument's own E (lowered once at the site, 11551, a bound local); `offset_of(arg)` then includes `c`; the tie `fq_slot_from` between two classes over one root reads each argument's own offset (S52 (e)); one mutation (drop the second class's offset) fails `e2c0_forall_two_args_one_root_false` |
| L16 | helpers `range_quant`, `in_range`, `range_shape`, `range_disjoint`, `place_disjoint`, `leaf_in_range`, `leaf_ranges_disjoint`, `range_covers_cell`, `cell_outside`, `atoms_disjoint`, `range_leaves` | see section 2 | L, U | C | unchanged at C0 | required `off` parameter |
| L17 | `struct_pointer_rows` (Part X) | 15637 | none of the atom | NC | **O**: reads the callee parameter's type and the argument value; a regression case `e2c0_part_x_with_offset_atom` (callee `owns_range(p + 1, n)` with a structure pointer argument: the row is `WF_S(arg)` as before) | none |
| L18 | `site_text` 9881, `range_call_text` 9919 (9936), `site_call_text` 9979, `site_phrase` 9907 | | N's `c_text` | C (e2) | **M**: the message names the count and would omit the offset: C3 uses the atom's own `c_text` (the encoder's spelling) | |
| L19 | `site_fields` 9616, `memory_fields` 12628, `site_key` 9390, `site_root` 9421, `site_pointee` 9370, `site_is_range` 10038 | | B (key), kind | C | **O**: key and field sets are offset-independent | |
| L20 | the 90 cell/owner/block-site functions (`classify-all.txt`, `rangehits=0`) | | | C | **NOT READ** (my first label "offset-blind" rested on `classify.py`'s token regex, which omits `place_disjoint`, `cell_outside`, `atoms_disjoint`, `site_ref`, `.b`). READ: `ens_amount` (10153: cell sites; its one range test raises an internal error for a range over structures through a load) and `overlap_obligations` (10851: `site_takes_cell` only): offset-blind. `atoms_of` (8166) read: builds the sites with `contract_atoms` and numbers them; no partner logic. The rest (`entry_checks` 18553, `exclusive_pair`, `cov_of`, `leaf_cover_read`, `closure_cover`, ...) NOT READ: e5 (section 7) lists the ones that reach a range helper or carrier; the others reach no bound; C0 gives the listed ones the default **E** | |

Briefing items with no row of their own above: *the call's separation rows* L6/L7; *"x in range r" sum terms* L6, L8, L9,
L10 (loop); *the f__wf framing interval and partners-by-path row* L3/L4; *the loop's range place and the cell place's guard*
L10; *entry case splits* L11; *markers* K4, L12; *owning(n)'s merge*: encoder only (encode.cpp:6475 `apply_owning`;
`b_.range_atom` direct, no offset; edg-backend's rule in report 5 section 1), nothing in vir; *the Sequencer's interval
test*: K8 (not a consumer in check.cpp) and L7 (the lowering's interval); *`range_atom_value` and the range leaves for a
structure pointee*: L1 (the `RangeLeaf` loop at 10404-10440); *Part X's `struct_pointer_rows`*: L17; *the pure/quantifier
paths*: L14, L15.

**What the compiler found that the briefing's list did not name:** `fq_base_formals` (L15, a silent miss, found by reading
the quantifier code after e2/e3); `pure_contract_rules` (K6); `holds_*range*`/`struct_range_neighbours` (K5, offset-blind);
`has_range_atom`/`push_clauses` (L13, presence only); `site_text`/`range_call_text`/`site_call_text` (L18, messages);
`range_atom_operands` (K1: where the new operand is checked); the encoder's `struct_range_carried`,
`check_marker_atoms`, `pure_clause_ok`, `clause_has_atom`, `atom_text`, `range_phrase`, `spec_range_atom`, `finish_atoms`,
`apply_owning` (edg-backend's, listed in `consumers-compile.txt`). **What the briefing named that the compiler did not
find:** the Sequencer (K8: it reads no atom), the lowering's own partner match (does not exist: pairing is by `amount`).

## 4. C0's plan: the five traps, the checker rules and the loud sites (each with the case that reaches it)

C0 = the offset operand in VIR + the consumers' internal errors (3.3 E rows) + the checker's rules below. Gate closed:
the encoder still refuses an atom with an offset at the end of `finish_atoms` until C3. Cases are `e2c0_*` in a new
`src/viper/selftest_cases43.inc`.

1. **A function's `decreases` and a loop measure with the new forms** (refused until Part D; question 490). Rule in
   `check.cpp` `measure()` (3130): `in_measure_ = true` around `expr(*c.expr, ctx, false)`, and `expr` refuses, when
   `in_measure_`, an `ElemAddr` with `elem_form != Subscript`, a `PtrDiff` and a pointer ordering ("... in a measure is
   Part D's (record 0065 item 7)"). `p[e]` and `*p` keep working (question 490). Reaches both the function's (1430) and
   the loop's (3428) measure with ONE flag. Cases: `e2c0_measure_function_decreases_ptr_diff` (`int f(int *p, int *q)
   requires p <= q decreases(q - p)`: a check_program refusal), `e2c0_measure_loop_ptr_add`, `e2c0_measure_ordering`,
   `e2c0_measure_subscript_still_built` (positive: `decreases(p[0])` verifies/lowers as before). Behind it also the loud
   lowering sites `elem_addr` 14123 / `lower_node` 13871 / `binary` 14345 until C1 replaces them.
2. **A non-parameter base of the value form in a contract** (`g + 1`, `s.a + 1`, a row, the result). Rule at check.cpp
   4760-4770: the value form is admitted in Requires/Ensures only when `e.a->kind == Formal` (the pointer operand, not
   `contract_elem_ok_`); the result base and the global/member/row bases keep an error with the M8 text (item 1). Cases:
   `e2c0_value_form_global_base`, `..._result_base`, `..._member_base`, `..._row_base`, each a check_program refusal.
3. **`&m[k]` of a row pointer as a value.** In the same admit test: an `ElemAddr` whose type's pointee is an array
   (`any_row_param_type`/`is_row`) is refused (item 1's row rule, question 492), including the Subscript form `&m[k]`;
   case `e2c0_row_pointer_value_form`. (`row_atom` in `range_atom_operands` also refuses an offset: K1.)
4. **The forms inside a count or an index** (`owns_range(p, q - p)`, `a[q - p]`, `owning(b - a)`, a trailing quantifier
   argument). check.cpp has no rule today (report 3 section 5: the encoder's `no_read` is the only stop). Rule: a flag
   `in_count_` set by `range_atom_operands` around `expr(*e.b ...)` and `expr(*e.c ...)` and by the quantifier's trailing
   arguments (`forall_shape`'s trailing-argument walk) and by the index operand `x->b` of an `ElemAddr` read in a
   contract; `expr` refuses `PtrDiff`, a pointer ordering and an `ElemAddr` with `elem_form != Subscript` while it is
   set ("... in a count, an index or a quantifier's trailing argument (record 0065 item 7)"). Cases:
   `e2c0_count_ptr_diff`, `e2c0_count_ordering`, `e2c0_offset_operand_ptr_add`, `e2c0_index_ptr_diff`,
   `e2c0_forall_trailing_ptr_diff`. (An index in a `check` or invariant reads like code there: `element_index`; decided
   by Q3 below.)
5. **The partner match.** V3 (`atom_partners` with `same_range_offset`) with cases `e2c0_partner_offset_differs`
   (check_program refuses `requires owns_range(p, n)` / `ensures owns_range(p + 1, n)`), `e2c0_partner_offset_zero_equals_absent`
   (`p + 0` against `p` pairs), `e2c0_partner_reads_offset_differs`. Also L5-L9 each error with the offset present
   whatever the partner.
6. **`owning(n)`'s merge.** No VIR code (encoder only: `apply_owning` builds `b_.range_atom` without an offset and
   merges only when the explicit atom's offset is absent or zero). The VIR half: a case
   `e2c0_owning_range_atom_has_no_offset` (the builder's product for `owning(n)` has `c == nullptr`; a self-test
   assertion on the Builder).
7. **The tie of two quantifier arguments over one root** (unsound if missed). C0: L15's error in `fq_base_formals`
   and `fq_slot_from` when an argument is an ElemAddr (case `e2c0_forall_arg_offset_two_args`, expecting the internal
   error). C4 builds the tie `q1 == offset_of(p) + c1 + (q0 - offset_of(p) - c0)` and its mutation (the second class's
   offset dropped) must make `e2c0_forall_two_args_one_root_false` (the false claim) verify, i.e. the case catches it.
8. **`pure` function's own contract and body** (trap 4). K6 refuses an offset atom; `pointer_arithmetic_position` (made
   a member) refuses the value forms, difference and ordering when `fn_->pure` in Requires/Ensures (the function's own
   contract, M4.5f1), and `pure_body_rules` (6183) refuses them in the body. Cases `e2c0_pure_own_requires_ptr_add`,
   `e2c0_pure_own_ensures_ordering`, `e2c0_pure_body_ptr_add` (check_program refusals). `apply_ok_` is NOT the rule
   (true for every function's requires/ensures).
9. **`old(p + 1)`**: `Old` over a pointer-valued `ElemAddr`: C1; the encoder refuses; backstop in `expr` `case Old`:
   refuse an `Old` whose operand is a pointer node with `elem_form != Subscript`: `e2c0_old_ptr_add`.
10. **Stale comment (audit note 10 of session 2).** lower.cpp 15631-15636, `struct_pointer_rows`: delete the last sentence
    ("Only a parameter of structure-pointer type has the clause that reads more than the shape (a `void *` parameter states
    the shape alone and is not a structure pointer to the callee)"). Auditor report X note 10: `void *` is rejected in user
    code and the vlibc views are typed, so `free(q)` of a structure pointer does get the row. Reword to: "every pointer
    parameter's `requires` states the shape; a structure pointer's states `WF_S`".
11. **A `check` and an invariant are lowered with `cmode_ == None`/`Inv`** (finding 2 of section 1): C0 adds the lowering
    bit `annot_` so C1 can give the ordering its statement meaning; at C0 the existing loud sites are kept and a case
    `e2c0_check_ordering_is_annotation` pins that a `check(p <= q)` does not draw the code's `pointer-comparison` row once
    C1 builds it (a must-fail twin: `check(!(p < q) )` does not give `q <= p`).

Mutation at C3 (one per consumer, each failing the named case): drop the offset from `lo` in L1/L3/L4/L5/L6 (4
mutations)/L7/L8/L9/L10 (2)/L14/L15 = about 14 mutations; from the bound row alone (shape's `0 <= k` dropped); from only
one of the two bounds of `range_quant`; the partner offset compare in V3.

## 5. Questions (each: fail closed or unsound; what I would do)

- **Q1 (soundness-relevant if wrong)**: a `check` and a loop invariant are lowered like code, so the ordering's statement meaning needs the lowering bit
  `annot_` (section 1 finding 2). Unsound? If C1 forgot it, `check(p < q)` would draw a `pointer-comparison` ROW (an error
  for two blocks) instead of asserting the statement: a different category, not a false "verified". I would build `annot_`
  in C1 and test both. Needs the orchestrator's confirmation that a `check`'s ordering is the statement (item 7 lists "a
  check"); an `assert` (`s.from_assert`) stays code.
- **Q2 (fail closed)**: marked ranges (`ref_to_uninit`, `must_init`) with an offset: I propose check.cpp refuses a marker
  over a range atom at a non-zero offset (K4) until audit C-b, then C3 admits it. If the plan wants it in C3 at once I
  build the marked rows over `lo..hi` instead.
- **Q3 (fail closed)**: an index or a count holding a form (`a[q - p]`) in a `check` or an invariant (not a contract): item 7 says
  values are built in a check; the encoder reads such an index like code (`element_index`). I would admit in check/invariant
  (code semantics, rows) and refuse in contract counts/indexes (rule 4). Please confirm.
- **Q4 (fail closed)**: the offset in `Expr::c` versus a new member `Expr::offset`. I chose `c` because every generic
  `{a, b, c}` walker already visits it; the cost is that a reader that treats a third operand as `Cond`'s arm sees it
  (none does for `Atom`: read `lower_node` and `vir.cpp walk`; `fq_base_formals` and `has_range_atom` walk `c` generically,
  which is right).
- **Q5**: `check.cpp` refuses a negative constant offset (so the shape line's `0 <= k` is a backstop) while the encoder
  report 5 says it "built negative constants and left it to the lowering's `0 <= k`". Which wins? I would refuse in both
  (fail closed): `p + -1` as a range base is an offset below the pointer, item 8's rejected "base below the pointer".
- **Q7**: item 10 puts the base at the root with the offset in the index; the existing `fq_ival` takes `offset_of(args[arg].e)` of the lowered argument. If a lowered `p + 1` argument were a bound Ref local, `offset_of` would already include the `+1`, but then the trigger `loc(block_of(arg), q0)` is over a derived local (S44 F-b1: Silicon refuses a trigger over an operator unless bound to a local); S52 (e) used the ROOT's trigger. C4 follows the record (root, the constant in the class) and must not rely on the argument's value. Not read further.
- **Q6**: the compile experiment could not be run on the type of `a`/`b` (section 0); I recommend the required `off`
  parameter at C3 as the compiler-enforced complement. If the orchestrator wants a second, dynamic experiment (the
  self-test with the count moved to `c` and `b` poisoned, run on the box) it is a half-hour task I did not run.

## 6. Files

- `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/il/consumers-compile.txt` (the compiler's list)
- `.../build/m4.5e2/il/{e1-kinds,e2-sitefield,e3-kindatom,e4-atomkind}.txt` (raw errors), `*-fn.txt` (mapped), `classify-all.txt`
- `.../build/m4.5e2/il/{compile_x.py,variant.sh,enclosing.py,classify.py,fnat.py}`; the throwaway copy `.../il/x/src` (not under `src/`)
- State: `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/il-analyst-state.md`
- `git status --short` under `src/`: empty (read at hand-back).

## 7. Amendments after the advisor's read (e5 variants, walker arms)

**e5: two more compile variants on the copy** (raw `e5-helpers.txt`, `e5-carriers.txt`, mapped `*-fn.txt`; script `mk_carriers.py`):
- *helpers* (the definitions of `site_is_range`, `range_quant`, `in_range`, `range_shape`, `range_disjoint`, `place_disjoint`,
  `leaf_in_range`, `leaf_ranges_disjoint`, `range_covers_cell`, `cell_outside`, `atoms_disjoint`, `range_place_hit` renamed): 36
  functions, 18 of them in the e1-e4 union. Not in it, i.e. readers the first four variants missed: `flags_kept_row` 4880,
  `inv_range_chain` 6600, `inv_framing_any` 6750, the function at 8945 (the array-part rows), `site_fields` 9616, `memory_fields`
  12628, `leaf_meets` 13078, **`register_access` 13172**, `range_row_amount` 20446, `written_array_splits` 22274,
  `wblock_part_distinct` 26284, `wblock_rows` 26614, `wblock_splits_of` 26818 (the helpers' own definitions, `cell_outside`,
  `atoms_disjoint`, `range_covers_cell`, `place_disjoint`, `range_place_hit`, also appear: the rename is on them).
- *carriers* (`RangePlace::base`/`count`, `Acc::Atom::count`, `S::range`/`count` renamed): 11 functions, 71 error lines:
  `inv_interval_frame` 6711 (new), `cell_outside` 12976, `atoms_disjoint` 12986, `call_atoms` (39 error lines, 14745-15603),
  `call` 15670 (16061, 16108, 16201: three uses of the memory-call `Acc::Atom`), `rp_slot` 20365, `range_place_hit` 20434,
  `range_row_amount` 20446, `range_marked_rows` 20496, `range_places` 20533, `loop` 22803 (23892, 23893, 24144, 24148).

New consumer rows from e5 (C0 default **E** at the first read of the offset-carrying field; C3 as in L6 and L10):

| id | consumer | line | reads | what it is |
|---|---|---|---|---|
| L21 | **`register_access`** | 13172 | `Acc::Atom` place and count through `cell_outside` 12976, `atoms_disjoint` 12986, `place_disjoint` 13142 | THE interval test of "a call beside an access" (READ: it takes two `Acc` records and emits `obl(..., "unsequenced")` from the disjointness condition). A dropped offset here loses an `unsequenced` row: unsound. C0: **E** at `call` 16061 where the `Acc::Atom` is built (covers it); C3 puts `off` in `Acc::Atom`; a mutation in each of the three conditions fails `e2c0_unsequenced_call_beside_access_offset` |
| L22 | `inv_interval_frame` 6711, `inv_range_chain` 6600, `inv_framing_any` 6750 | | `RangePlace` base and count (the loop's read framing under a carried range) | C0 **E** at `range_places` 20597 covers them; C3: `lo` |
| L23 | `rp_slot` 20365, `range_place_hit` 20434, `range_row_amount` 20446, `range_marked_rows` 20496 | | `RangePlace` | as L10 |
| L24 | `loop` 23892, 23893, 24144, 24148 | 22803 | `RangePlace` base and count in the case splits and entry rows | as L10 and L11 |
| L25 | `site_fields`, `memory_fields` (found by e5, not by e1-e4) | 9616, 12628 | `site_is_range` only: the element type's field set | offset-blind (read: they return the element type's fields) |
| L26 | `flags_kept_row`, the 8945 function, `leaf_meets`, `written_array_splits`, `wblock_*` | | call a helper (array parts of structure sites with a constant count, or loop owner parts) | NOT READ in full. Each passes a null offset at C3 where the compiler (required `off`) lists it; C0 adds nothing for the array-part ones (no range atom's own count reaches them); `written_array_splits` and `wblock_*` take loop places: covered by `range_places`'s E (L10) |

**Walkers' `Atom` arms (read, for Q4: the offset in `Expr::c`).** The explicit `case Expr::Kind::Atom` arms: vir.cpp 1818
(`guard_ok`: an atom is no guard; no descent), 1866 (`walk` builds the `AtomSite`; no descent into `b` or `c`), check.cpp 269
(`pointer_node`: classifies the node), 4288 (`expr`: a range atom goes to `range_atom_operands`, which visits `a` and `b` BY HAND at
2016-2017: **must visit `c` explicitly**), 6191 (`pure_body_rules`: names the node, no descent), 6906 (the Sequencer: "an atom is
contract-only", no descent), lower.cpp 13899 (`lower_node`: in Inv mode reads `e.a`'s heap use, then `atom()`; `b` is lowered
by `range_atom_value`: **must lower `c` there**) and 20064 (`expr_touches`: true, no descent). Walkers WITHOUT an Atom arm
recurse `{a, b, c}` (`reads_heap`, `has_range_atom`, `fq_base_formals`): they visit `c`, which is right for an offset. The other
e3 functions (28 in all) I did NOT read; edg-backend's (`holds_atom`, `index_reads_memory`, `value_reads_memory`,
`atom_parameters`, `clause_has_atom`, `contract_equates_result`, `block_sites_in`) must be checked by edg-backend for explicit
`a`/`b` visits. The column "visits `b` by hand, so must visit `c`" is, in vir, exactly `range_atom_operands` (K1) and
`range_atom_value` (L1). Q4 stands for the vir walkers I read; the unread ones are listed.

**New questions.** Q7 (item 10's root-and-index form against the existing argument-value form, above). Q8: the self-test harness
form for C0's cases: a program that check_program ACCEPTS (an offset atom) and lowering refuses by an internal error with no hook
(UNCLEAR; may need a new `Reject` form, selftest.cpp 591-627).

**Not mine in `git status`:** `git status --short -- src/` shows ` M src/backend/encode.cpp`, edg-backend's own edit in this
shared worktree; `git status --short -- src/vir src/viper` is empty.
