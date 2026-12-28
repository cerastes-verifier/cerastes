# edg-backend report 1 (M4.5e3 session 4, briefing 1)

W = the worktree m4.5e3, S = W/build/m4.5e3/s4. HEAD abeeeb3ef8. Times are UTC, 2026-12-28.

## 1, 2. Tools and build
S/tools/ (session 3's, re-pointed; cut3.sh dropped), watchdog pid 3872733 (14 h). bootstrap --build-only: exit 0 (EDG 27b2162025). Self-test of the built
binary: 5,969 lowering cases, 1,917 rejection cases, 0 problems. Frozen S/frozen/base (from W) and S/frozen/basewt (from S/base-wt, the baseline's checkout).

## The quota (14:25Z to 14:27Z) and what was run again
My regenerations ran with TMPDIR in /tmp then. Base: 306 runs MISSING, the other side: 298 (preprocessor or Silicon could not write /tmp). Both lists were
run again with TMPDIR=S/tmp (S/join/redo.sh, rc 0) and copied over; counts after: 18,856 Viper + 18,856 maps (base), 18,836 + 18,836 (theirs). The raw
rejection texts of both sides were taken again from the start with TMPDIR=S/tmp (all exit 2; base 7,114 runs, theirs 7,110; no empty file). The two
self-tests (13:55Z) ran before the quota. The two empty maps in st/ (sa_literal_true_has_no_guard) are so on both sides.

## 3. Baseline S/base
st (11,938 files), vpr, rej-out: complete. **stlint, vlint and rejections.txt are still running** (S/join/finish.sh base, TMPDIR=S/tmp); their results
are in S/base/steps.txt when done: not run yet as far as this report goes.

## 4. The proof of the join, by ownership: holds
Our merge base with 89aeba1843 is our own Commit 3 (82d0ce86ce), of which no regeneration is kept, so S/join/cmpjoin2.py (cmpjoin.py's normalization) asks:
each joined file is theirs; else ours, and where theirs has it too it is listed. Theirs: the frozen binaries of cxx-library's joined tree 2857ea54c9
(src, include, third_party, scripts, tests equal 89aeba1843's), read only, output in S/join/theirs. Ours: S3's o2-v0. (S/join/cmp-vpr-st.txt, cmp-rej.txt.)

| | joined | = theirs | ours only | ours over theirs | neither |
|---|---|---|---|---|---|
| Viper and maps | 37,712 | 37,672 | 0 | 0 | 40: the 10 test files of Commit 4 and e00310d97d, newer than o2's tree |
| self-test files | 11,938 | 11,894 | 44 (fqm_old, 22 x 2) | 0 | 0 |
| rejection texts | 7,114 | 7,100 | 0 | 10: old_loop_forall_reject_* (Commit 4's texts) | 4: Commit 4's two new reject tests |

In a side and not in the joined tree: 4 Viper files of own_via_limit_unset_link_written_unfold.c (their S18 moved it) and the c++20 run of
reject_guard_defined_before_stdlib.c (their part P made it c-only). The 40 + 4 files of neither are the 12 files (11 of Commit 4, one of e00310d97d)
run through the harness: **44 passed, 0 failed**, native-ok clang 8, GCC 8 (S/edg-backend/commit4-tests.log).

**Not done: the removal of S3's kept worktree.** `git worktree remove` refused it (submodules); with `--force`, together with
`rm -rf s3/o2-v0 s3/frozen/o2`, auto mode's classifier denied the command ("Destructive or Unwanted Actions"). Nothing was removed; I did not retry.
All three are still there under W/build/m4.5e3/s3/.

## 5. Trial merges
m5b-keep-written (9fd3af1a70): clean. s15-part-p (16955b6216): one conflict, internal/notes/m8.md (an append point), none in a function body. s15-part-p
edits no function of the plan's section 1 table (encode.cpp: its read-only and named-address functions, contract_place_address_raw, place_address,
address_of).

## 6. Reading for Parts F3 and F2: the encoder edits (to be made LAST, on briefing 2)

Probes on S/frozen/base, no prover (hook silicon_timeout): S/edg-backend/probes/ (p/ 328 spelling x position, q/ computed constants and contract kinds, ty/ element types,
cxx/ C++; table.txt is the gate matrix; il_*.txt the IL dumps). "Accepted today" below means the front end and lowering take it.

### (a) What stops each spelling today, and what it shall be

Order of gates in a trailing pointer argument (forall_site_read / application): (1) front-end type test; (2) argument_form_node unfolds a folded `ck_address` constant to its
original expression unless it is a global array's own decay; (3) `&x`/`p + c` form tests; (4) reject_named_array_in_contract(use): ANY member decay (all positions, text "M4.5e1e2"),
then in a contract a global array; (5) a decayed named array outside a contract is collapsed (AddrOf / GlobalAddr, const refused); (6) else expr(use) (member_array_decay /
array_decay / row_decay refuse in a contract); (7) forall_base_ok / the application's `bare` test at the read.

| spelling (C probes) | requires, ensures today | invariant, check today | after |
|---|---|---|---|
| g, (g), &*g; gv (structures) | (4) global in a contract | accepted | contract: ACCEPTED (F3), quantifier and application |
| cg (const global), scl | (4) const text | const text | stays, same text |
| &g[0], &g[1], &gv[0] | address of `&p[e]` over a non-parameter | accepted | stays |
| g + 1, gv + 1 | pointer arithmetic over a non-parameter | accepted | stays |
| (int *)g | array_decay in a contract | accepted (forall), application refused | stays |
| 1 ? g : g, sizeof..? g : g2, _Generic, __builtin_choose_expr, (char*) casts, *&gs.a | refused (decay / kind / comma) | refused | stays |
| (0, g), (0, p->a) | comma operator | comma operator | stays |
| gm[0], *gm | row in a contract / not a named array | refused at the read | stays |
| p->a, (*p).a, p->t.a, (p->a) | (4) member | (4) member | ACCEPTED (F2) |
| gs.a, (gs).a, gs.t.a | quantifier: (4) member; application: the constant is read, member_array_decay | (4) member; application: refused at the read | ACCEPTED (F2) |
| s.a, s.t.a (local), q->a, q->t.a, rq->a | (no local in a contract) | (4) member | ACCEPTED in code (F2) |
| &p->a[0], &gs.a[0], p->a + 1, gs.a + 1 | address / arithmetic over a non-parameter | element address over a non-variable | stays |
| p[0].a, p[1].a, p->v[1].a, gs.v[1].a, p->q->a, gs.q->a, (&gs)->a | (4) member (folded application: member_array_decay) | (4) member / refused at the read | stays; new text naming M8 |
| by-value bv.a | (4) member | - | stays (contract) |
| cs.a (const structure), const local t.a | (4) member | (4) member | stays |
| p->b (pointer member) | reads memory | reads memory | stays |
| p->v, gs.v (array of structures), p->m (row array), gs.m[1] | (4) member / row / mismatch | same | stays |
| extern int h[]; | refused at the declaration (zero length) | same | stays |
| S& parameter (C++) | reference parameters are not supported at all | same | - |

IL (il_display): `cerastes_forall` is variadic, so its arguments are NEVER folded: they arrive as `array_to_pointer(var g)` / `array_to_pointer(dot_field|points_to_field)`.
A `pure` application's typed parameter folds: `g` to `ck_address` of g, offset 0, no subobject path, expr = array_to_pointer (is_array_decay_constant: collapsed as today);
`gs.a` to `ck_address` of gs, offset 0, subobject path [field a], implicit_cast, expr = cast(array_to_pointer(dot_field(gs, a))). address_as_written(c, true) holds for that
written form and not for a `?:`, `&p[e]`, `+` or `(&gs)->a` spelling (the written expression is then no decay of a member chain).

### (b) The declared count N
N is `a_type->variant.array.variant.number_of_elements` (il_def.h) of the VIR array type the argument's address points to (prog_.array_of). Each bound is checked where the
array is declared, not at the use: a global's and a static local's by check_array_type_bound (named prologue constant, or kept_constant for a literal), a member's by the same
at struct read (struct_info). So F3/F2 read no constant of their own; the one front-end constant they read is the folded ADDRESS of `gs.a`: kept_constant(c) and
address_as_written(c, true), then offset 0 and a path of field entries equal to the written chain's fields (record 0082 item 6). An unbounded `extern` is refused.

### (c) `pure` contracts and bodies
A quantifier or application in a `pure` function's `requires`/`ensures`/body runs with cx_.contract true (cx_.pure_fn / cx_.pure_body set), so (4) is the one gate
(loaded_read and value_reads_memory skip quantifiers). The lift asks one positive predicate, ordinary_contract(): contract && !annotation && annot is requires/ensures &&
routine != null && no contract type && pure_fn == null && !pure_body && !clause_mode && fn && !fn->pure && !fn->predicate (trusted functions and lemmas are ordinary, as in
Part F1a's member_reads_under_binder). Function-pointer contract types stay refused (no consumer; pin). A pure body cannot read a global at all (0041 item 12).

### The edits (all src/backend/encode.cpp)
1. new `ordinary_contract() const` (above).
2. new `member_argument_admitted(mn)` (IL, emits nothing): walk the member chain; `.m`: base a member (go on), `*ptr` (pointer root), or a structure VARIABLE: a global or
   static local that is not read-only (contract and code), or a non-const automatic local (code only); `->m`: pointer root. Pointer root: contract `enk_param_ref` of
   pointer type; code `enk_variable` of pointer type. Nothing else (no subscript, no member as a pointer operand = no load, no result, no by-value parameter, no `&gs`).
   Element of the member scalar (bool, integer, enumeration, pointer); multi-dimensional and structure member arrays not admitted.
3. new `member_array_base_ok(const Expr* a)` (VIR, second gate): MemberAddr* down to: contract: Formal of pointer type, or GlobalAddr of a non-read-only structure;
   code: Local pointer variable not address-taken, AddrOf a local structure, or GlobalAddr. Any Deref/ElemAddr on the way fails.
4. new `member_array_argument(form_node, folded_c)`: the collapsed MemberAddr. Folded: kept_constant + address_as_written(c, true) + offset 0 + path == field chain.
   Contract: contract_place_address(mn). Code: place_address(mn) with member_array_decay's tests (const_depth, in_own_initializer, ro_struct_address_ok). Then 3.
5. reject_named_array_in_contract(use, form_node, folded_c, what, read_through): member branch passes when 2 holds, the argument is read through, and the position is
   ordinary_contract() or code; else reject. New text for the not-built member forms (names record 0082 item 6 and M8; same tag, same line). A folded constant that is not
   admitted keeps today's road and text (no change of tag for a rejected program). Global branch: passes when not read_only, ordinary_contract(), read through; `const` keeps its
   text; else "in the contract of a `pure` function or predicate, a function-pointer type, or for a parameter the function does not read through (M8, record 0082 item 7)".
6. forall_site_read and application: the collapsed named-global branch also in an ordinary contract (`!cx_.contract` becomes `!cx_.contract || global`); a member branch
   before `expr(use)`; application: `is_array` for the member too, and `bare` accepts is_array in a contract. Application: lift only for a parameter named by an atom or a
   callee quantifier (`named_by_atom`).
7. forall_base_ok: an argument that is MemberAddr passes only if it IS the argument (not ElemAddr over it: `(int *)p->a` stays refused) and 3 holds; in a contract also a
   GlobalAddr to a non-read-only array that IS the argument. offset_argument_ok unchanged (element addresses over a global/member stay refused in contracts).
8. forall_deref_ok: `*a` refused for AddrOf, GlobalAddr, MemberAddr arguments in every position (drop `!cx_.contract`); contract_read's quantifier branch (`x == root &&
   forall_base_ok`) asks forall_deref_ok.
9. reject_marked_read: an argument that is a MemberAddr is marked by its chain's root (record item 4). (A marked pointer to such a structure is refused at its declaration.)
10. count_text / the application's text: the global's name or the member spelling, in a contract only (code text stays `...`: the application's text reaches messages and
    maps, V-0).
element_base/struct_range_carried (structures only), old_element_in_quantifier (check.cpp's old_in_invariant accepts a Local parameter only) and forall_body_ok need no edit.

### Questions for the orchestrator (recommendation built unless told otherwise)
- `p->a` through `const struct S *p`: the object is not declared const; scalar `const int *` parameters are accepted today and the natural consumer (`reads(*p)`) is written
  so. Recommend ACCEPT; "member array of a `const` structure" = a structure OBJECT declared const (global read-only or a const local), which stays refused.
- Function-pointer contract types: keep refused (no consumer).

Read and approved by the orchestrator (14:25Z): `const struct S *p` accepted; function-pointer types stay refused; a `const` member of a mutable structure
refused for F2. **Answer to (3), from the probes:** such a structure does not get that far today: `struct C { const int a[4]; int n; };` is refused at its
declaration (unsupported_declaration, "a `const` array member ...: const objects belong to S15, decision 0063 item 2"), every use of it with it
(S/edg-backend/probes/qgrouped.txt and the first run in probes/qout). F2 needs no refusal of its own; a pin of that declaration row is enough.

## Commit 5's encoder edits (after report's point 6; in W, not cut)
ENCODER F3 READY. See S/edg-backend-state.md. Deviations from the design: `*p` of a whole-array argument is refused in forall_body_ok (not in
forall_deref_ok, which stays as it was, so `p->x` over a global struct array passes the encoder in a contract); item 10's two shapes are refused by
quantified_parameter_bare_and_indexed ((i) cannot be written: a `pure` function's own `requires` refuses `a + 1` and `&a[1]`).

No counsel call.
