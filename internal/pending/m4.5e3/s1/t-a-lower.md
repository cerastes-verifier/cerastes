# T-A for the lowering (il-analyst-L, briefing 1), base 104d615009

Read only: nothing was built or run. All lines are `src/vir/lower.cpp` of the base unless a file is named.
`lowered.h` and `src/viper/emit.cpp` are unchanged since c29229d6fd (`git diff --stat` empty). emit.cpp 469-484 prints ghost names as given.

## Outcomes of the plan's T-A table
- A reader/writer of the key that §1 and the surveys do not name: **none found** (section 2).
- A root/place kind whose single read is not framed today: heap structure's array part in a loop; a pointer variable into one (section 7).
- Item 5's key as the only source: **yes** (section 3). No stop.
- No UNSOUND finding. One rule-text question for the orchestrator (section 3, fact (c)); one gap for later parts (section 6, places carry no struct type).

## 1. The functions of §1's lower.cpp row (today's lines)
"S15" = changed by the diff c29229d6fd..104d615009. "K" = Part K. Later: s2 = F1a, s3 = F1b/A2, s4 = F3/F2, s5 = A1.
The survey's description holds for every row unless noted.

| Function | Line | S15 | Part K | Later |
|---|---|---|---|---|
| FqClass | 15790-15799 | no | per-leaf list (path, ghosts) | s2 uses it |
| FqRead | 15804-15814 | no | leaf index/path | s3 check rows |
| Fq | 15815-15828 | no | none | s4 (collapsed arg) |
| wf_hvq_ | 15834 (clear 39860) | no | key struct | facts per key |
| fq_base_formals | 15921-15968 (called 21709) | no | none | s4: member chain's root (trap 13; 15945 takes Formal only) |
| fq_collect | 16017-16058 | no | member chain -> (class, leaf) | gates open s2 |
| fq_binder_class | 16060-16080 | no | returns class and leaf | s2 |
| fq_ival / fq_slot_from / fq_slot | 16130 / 16148 / 16162 | no | none | s4: offset_of of a member/global arg is 0 |
| hvq_name | 16174-16178 | no | takes the key | s4 root path, global root |
| forall_expr | 16195-16460 (trigger_of 16264, states_of 16282, sets 16287, apps 16314, rows ~16334, quantify_reads 16396) | no | reads leaf 0 only | s2 product over leaves; s4 block-term base |
| old_in_invariant | 16476-16500 | no | refuse non-empty leaf path | s3 (A2) |
| entry_range_places | 16506-16545 (struct ranges skipped ~16528) | no | none | s3: per leaf |
| inv_entry_read | 16551-16582 | no | none | s3 |
| fq_loop_read | 16584-16688 (cls<0 16598, slot 16632) | no | trap 9; refuse non-empty leaf | s3, s4, s5 |
| fq_check_rows | 16690-16787 (slot 16702) | no | none | s3 leaf receiver; s4; s5 bound local |
| contract_read | 16789-17320 (class 16819-16847, struct elem 16857-16906, range skip 16982, part skip 17036, drops 17024/17095, wf branch 17196-17232) | YES: ro_read is a string, ro disjuncts 17110-17180; none reaches a class read | root from node, key, trap 12 | s2 framing; s4; s5 |
| inv_range_chain | 7476-7506 (skips agg/leaf under binder) | no | none | s3 |
| inv_read_at | 7508-7563 | no | none | s3 |
| inv_interval_frame | 7589-7639 | no | none | s4 (applications) |
| inv_framing_any | 7641-7720 (skips 7683, 7694) | no | none | s3 |
| is_named_array / named_array_name | 15614 / 15619 | no | none | s4: named_array_name reads a.var->name (null for a member decay: survey trap 6 holds) |
| apply_frame | 38358-38415 (agg skip ~38390) | no | none | s4 |
| apply_inv | 38908-39100 (base must be Var ~38940) | no | none | s4 |
| apply_check | 39121-39300 (same Var rule) | no | none | s4 |
| wf_keep_facts | 39539-39638 | no | none | s4 |
| wf_method ghost facts | 40476-40635 (domain 40489, ghost_fns 40505, (a) 40510, (b) 40526, (c) 40564, (d) 40585) | S15 changed wf_method only above it (40283-40455: scalar-ghost facts of read-only blocks) | key | s2 (b),(d) per leaf; s4 |
| params_witness | 37156 | no | none | only by T-L's third outcome |
Other S15 changes in lower.cpp: inv_elem 7040-7056, inv_deref 7332-7360 (read-only named reads, before the elem branches), held groups 14489-15102, call_atoms, loop(). None touches the key.

## 2. Every reader and writer of the key
- wf_hvq_: decl 15834; clear 39860; writer 17203; readers 40476, 40503-40506, 40556, 40565-40581, 40586-40617.
- hvq_name: def 16174; calls 17202, 40482 (lambda `app`), 40505.
- has_atom_field: def 40492; calls 40506, 40558, 40571. formal_var: def 40485; uses 40548, 40554, 40577-40578, 40609.
- FqClass: built 16043; read 16037, 16266, 16624, 16843, 17204; `.ghosts` 16269, 16284, 16379-16384, 17205-17207. (`k.ghosts` 23825, 24165 is KeepsClause: unrelated.)
- fq_collect: called 16236. fq_binder_class: called 16481, 16589, 16819.
- roots[..]: 15819 decl, 16591, 16626, 17201 (the one `->index`).
- Names by prefix only: 16323 (`hvq_` application with one arg), 39727 (keeps unused hvq_ functions). A path in the name is safe for both.
- Not readers of the key, but readers of Fq not in §1 or the surveys: lower()'s Bound case 18947-18952 (class of the view, 0 in the joint view) and ForallArg case 18954-18960 (returns vals[k]). No change for Part K; ForallArg matters to s4.
- apply_inv/apply_check make their own binders "q<n>" (39012, 39180): not FqClass.

## 3. Item 5's key: it can be the only source
Today: writer 17201-17203 (`formal = roots[..]->index; wf_hvq_[{formal,post}] = t`), name 16174-16177:
`"hvq_" + method_name(f) + "__" + formal_name(f, formal) + "_pre|_post"`.

    struct HvqKey { int root; std::vector<int> rpath, lpath; bool post; };   // ordered by std::tie(root, rpath, lpath, post)
    std::map<HvqKey, Type> wf_hvq_;                                          // value: the leaf's type
root = the formal index (< kGlobalKeyBase) or kGlobalKeyBase + global->id (the existing key space, key_is_global).
formal_var(key) = global ? global_ref(id) : var(formal_name(f, root)).

Name grammar:  hvq_ M __ ROOT {_r<k>} {_m<k>} _(pre|post)
  M    = method_name(f);  ROOT = formal_name(f,k) `p_<s>__<k>`  |  Global::viper_name() `GB_[<owner>__]<s>__<id>` (vir.cpp 698-711)
  _r = root-path member steps (outermost first); _m = leaf-path steps.
Empty paths over a formal = today's name byte for byte.
Injective within one method's domain: strip the state; strip `_m<d>` groups, then `_r<d>` groups from the right. ROOT ends `__<d>` (an empty
segment before the digits), so the stripping never enters it whatever the identifier holds (`x_m2` -> `p_x_m2__0`). Formals differ by k,
globals by id, the two by `p_`/`GB_`. `__` after M: across methods an identifier that itself holds `__<d>__p_` could in principle collide, as
with today's names; a duplicate domain function is a Viper consistency error (fail closed; comment 16167-16169; not run).
Map order: empty vectors compare equal, so (root, [], [], post) orders as today's (formal, post); globals sort after formals.
Order of facts (b) follows wf_ghosts_, unchanged.
Type: one per key (arguments must equal the parameter's type; a class read is through the function's own parameter).
Facts: (a) per key, from the map's value. (b) looks up {root, [], lpath, post}; today's skip of a non-empty scalar path (40533-40553) keeps
Part K's text; s2 needs it lifted for `p[e].x` and `p->x`. (c) both formals, rpath empty, lpath equal, cell field equal. (d) Part K: keys
with empty paths only (skip others: a lost fact is a false alarm only).

**Question for the orchestrator (rule text, fact (c)).** Item 5 (c) and 1956 say "two formals of one pointer type". Today's test (40567-40573)
is `cell_suffix` alone, so `long* p, long long* q` (both "long", 3815-3848) get fact (c). Adding a type test for empty leaf paths narrows
today's text and can break V-0 for such a program (corpus not searched). Today's fact is sound in the model (one location, one field).
I would do: empty leaf paths keep today's test; the pointer-type test applies when lpath is non-empty; the record says so.

## 4. The root from the root node
Today 17201: `const int formal {fq_->roots[static_cast<size_t>(fq_->classes[static_cast<size_t>(fq_cls)].arg)]->index};`
Replacement: `const Expr& r {*fq_->roots[...]}; if (r.kind != Expr::Kind::Formal || r.index < 0 || size_t(r.index) >= cf_->params.size())
internal_error(e.loc, ...)`; key.root = r.index. Part K: anything else (GlobalAddr, member decay, Result, Old) is an internal error; s4 adds the
global and member-chain cases by name.
Non-formal roots reaching it today: none found. check.cpp ~8209: in a contract an element read under a binder needs `root->kind == Formal`;
application arguments a callee's quantified clause names in a contract are formals (check.cpp 14343-14344, Result only for getters);
quantified_callee_offset refuses `p + c`. Backstop only, so no program's text changes. (By reading; not probed.)

## 5. Traps 9 and 12
Trap 9, place: fq_loop_read's `if (cls < 0)` (16598), Inv arm, before fq_resolve. Internal error if the ORIGINAL address e.a, walked down
MemberAddr / ElemAddr / ReportAt links only (never through a Deref), meets an ElemAddr whose base is a ForallArg of fq_->node->bound_id and
whose index mentions the bound variable. No existing program: the encoder refuses every such form (encode.cpp 2134 "a second index or a row
under a binder", 2184-2193 element of a structure pointer in f, 2820ff), and `a[b[i]]` is already fq_collect's internal error (16028-16033).
contract_read (16898) and a `check` (16601-16606) are already loud for these.
Trap 12: a class read has k = kNoPlaceKey and an empty `path` (16833-16847), so the drop at 17024 `if (!(site_key(s) == k && full_path == path))`
and 17095 cannot fire today. Harden: `fq_cls >= 0 || !(...)` at both (text unchanged). Never give a class read k or path.

## 6. Item 4: places that can frame a leaf read, by mode
S = the slot loc(block_of(X), q). Test: block_of(S) == block_of(B_site) && interval(q), struct type and leaf static. No parent_of anywhere.

Contract modes (Method, Wf, Call, Ret: all contract_read)
| Site | B_site | interval | today under a binder |
| range atom over a structure (owns/reads_range) | site_ref(s,true,env) | [offset_of(ref)+k, +n) | skipped 16982; else range_covers_cell (parent_of: not usable) |
| owns(g)/reads(g) of a global array of structures (a range atom) | loc(GB_g(),0) | [0,N) | skipped 16982 |
| cell atom's cell (owns(*p), reads(*p), owns(p->t)) | object = site_ref + the steps of full_path before the leaf path | q == offset_of(B) | 17010-17027 writes `c.recv == p`: a computed term for a leaf; needs the slot form |
| cell atom's array part of structures (owns(*s), owns(s->v), gs) | al.first = loc(member(X,k),0) | [0,al.count) | skipped 17036 (leaf_meets uses parent_of) |
| owns_block cells | block_ptr(s) | q == offset_of(B) | 17088-17099 `c.recv == p`, same as cell atom |
| owns_block array parts | al.first | [0,al.count) | 17101-17108: scalar parts only (scalar_part internal-errors on a structure part) |
| read-only blocks (S15, 17110-17180) | n/a | | base must be GlobalAddr, or a named member: a class read (base ForallArg, root null) matches none; const arrays refused as arguments |
| marked sites | | | never frame a pre-state read (16947, 17000, 17081): keep |
Not confirmed: whether an array-allocated (counted) block's `owns_block` gives any interval of slots here.

Loop invariant (Inv; InvRead -> inv_framing_any 7641)
| Place | B_site | interval | today |
| cell Place (params', struct locals', globals' cell leaves) | pl.lroot (with pl.mpath == leaf path) | q == offset_of(B) | 7659-7670 `q == pl.recv` (computed for a leaf) |
| ArrayPlace agg (locals, main's globals, member parts) | ap_ref(ap) | [0,ap.count), ap.leaf | excluded 7683, 7516 chain |
| RangePlace with leaf (held atoms, ranges) | rp.base (part places: the bound t = loc(member(..),0)) | [rp.lo,rp.hi), rp.leaf | excluded 7694 |
| HeapArr | - | - | whole scalar arrays only (7705): frames no leaf |
| entry places (old) | site_root | | entry_range_places skips structure ranges (A2) |
Lost to the plan: ArrayPlace and RangePlace store the LEAF type (`element`), not the structure; "its structure type ... being the read's" needs a
new field (set at 28723-28800 and 31542-31758), or ap.var/global's type where present. Cell Places need the object's struct type too.
`check` (None): no places; Silicon's own permission. Rows in fq_check_rows over S then chain_ref(S, leaf). No B_site.

## 7. F2's roots (single read `X.a[e]` today). By reading the lowering (+ encode.cpp 2103-2131 for contracts); not probed
| root | contract | loop invariant | check | block term |
| parameter p->a | yes: owns/reads(*p) or owns(p->a) array part (17031-17062) | yes if p never assigned: part range place over bound local (28711-28762) | yes (permission) | member(p, k) |
| local struct s.a | none (contract names no local) | yes: array places of struct locals (31618-31661) | yes | member(v_s, k) |
| pointer variable q->a | none | only when the slot lies in one of those places (q = &s, q = p; block equality), else `permission` | yes if held | member(v_q, k) |
| global struct gs.a | yes: `g.a[e]` accepted (encode.cpp 2103), framed by owns(gs)/reads(gs) parts | yes: main 31671-31710; a holder's part place (28711-28713 key_is_global) | yes | member(loc(GB_g(),0), k) |
| heap structure's array (q into make'd object) | under owns_block/owns(*q) of a parameter, as row 1 | NO (only whole heap arrays frame: 7705) | yes if held | - |
| by-value parameter's s.a | value view only, no place (encode.cpp 2114-2130) | (a local copy: as row 2, not confirmed) | as row 2 | - |
| r->a of result | contract single read accepted (2103); plan leaves it out | - | - | - |
gs.a is framed in all three modes, so §2's "unless T-A finds its single read framed" is met: **the orchestrator should decide whether gs.a is
built** (§2's table does not name it as built; item 6 says roots from a bare pointer parameter in a contract).
Bound local: not needed for the trigger (S50 (c), hand-built, code modes). forall_expr 16272-16279 requires a `Var` base today, so a block-term
base needs a branch; so do the slots at 16632, 16702, 16845 (`block_of(bv)` of `loc(member(..),0)` must be written as the block term) and
apply_inv/apply_check's Var rule. A loop's places use a bound t; block_of(t) reaches member(..) by the loc axiom (not run).

## 8. A pointer leaf and the value rules
Passes as a pointer element does. f__wf: the class-read branch gives a `Ref` ghost (ltype), fact (a) `wf_expr(app, &t)` (40512-40515; wf_expr
12516, which adds struct_lens for a pointer to a structure). At a call/return: the read is the chain over cell_value, with no value rule
(contract_read 17225-17320 has no wf_expr); range atoms state element_range (wf_expr) of each leaf slot under its flag (13940-13945, 6564).
Today's pointer ELEMENT under a binder: tests/memory/forall_pointer_elements.c (`expect: verified`, not run by me). Excluded leaves: owning /
ref_to_uninit members (encode.cpp 2521-2525). A pointer to a function is an integer type with no range (no fact (a)).

## 9. Item 3's trigger sets
16282-16301: `sets = {{}}; for j: binders.push(q_j); next = sets x { trigger_of(j,g) : g < states_of(j) }`; trigger_of (16264-16280) is
`fn(k.ghosts[g], binder)` in f__wf, else `loc(block_of(base), binder)`.
Product over leaves: `terms_of(j) = [ trigger_of(j, leaf, g) : leaf in the class's leaves (first-read order), g < states of that leaf ]` and the
same loop over terms_of(j). Non-wf term = chain_ref(loc(block_of(base), q), leaf path) = leaf_slot (3515); chain_ref (4051) with an empty path
returns its base unchanged, so one empty leaf gives today's sets in today's order: byte for byte. The 8 limit counts leaves, not states.
Rows (16373-16389) take `q.classes[view].ghosts` as states: they become the leaf's states. A row of one leaf needs the leaf on the obligation /
InvRead (today only fq_class: 3755, 7518, 16573, 16682); f__wf rows already carry fq_trigger (17224).

## 10. Part K in lower.cpp (each step: build -Werror, format --check, self-test 0 problems, regeneration byte-identical)
K1 HvqKey, hvq_name(f, key), the map, writer and every reader of section 2, facts (a)-(d) on the key: ~80 lines changed.
K2 root from the root node with the internal error (section 4): ~12.
K3 traps: the spine test in fq_loop_read and `fq_cls >= 0 ||` at the two drops (section 5): ~22.
K4 FqClass::leaves (path, ghosts) replacing `ghosts`; fq_collect / fq_binder_class match `Deref(MemberAddr* (ElemAddr(ForallArg, i±c)))` and
   give (class, leaf); every consumer (old_in_invariant, fq_loop_read, contract_read) internal-errors on a non-empty path, by name; forall_expr
   reads leaf 0: ~60.  Gate stays shut: encoder and check.cpp refuse the chain before lowering.
Total ~175 (survey: 150-260).  No trigger-set product in Part K (session 2 by §4).

## Not confirmed by reading
Silicon on anything; that K4's text is byte-identical (the regeneration must show it); the corpus's aliases for fact (c); section 7 by probes;
check.cpp's acceptance of each F2 root's single read; counted blocks under owns_block; the cross-method name collision's Viper error.
