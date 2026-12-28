# F3 and F2 in the lowering: table by function (il-analyst-l, phase 1, read only)

Base: `abeeeb3ef8`; lines are `src/vir/lower.cpp` (unmodified). `lowered.h` and `src/viper/emit.cpp` need NO edit (the
emitter prints ghost names as given). VIR shape: `S/il-analyst-v/vir-shape.md` (argument node is the collapsed array
address: `GlobalAddr` for F3, `MemberAddr` chain for F2; `N = type.pointee->count`). Silicon not run; "today's text"
claims are read from mutator-ts's single-read probes `S/mutator-ts/vpr/{k_qa_own,l_qa_own,c_pa_own,k_sa,k_gsa_own}.vpr`.

## 0. New helpers
| helper | meaning | commit |
|---|---|---|
| `bool member_array_arg(const Expr&)` | = `member_array_elem_base` (8996) | 6 |
| `E fq_block(const E& bv)` | `first_slot_block(bv)` if non-null, else `block_of(bv)` (folds `loc(GB_g(),0)` to `GB_g()`; Var unchanged) | 6 |
| `bool fq_from_zero(const E& bv)` | `is_array_global_ref(bv)` (F3) or `first_slot_block(bv)` (F2): slots count from 0, no `offset_of` term | 5 (global), 6 |
| `bool hvq_root_of(const Expr& node, key&)` (replaces `hvq_formal_root`, 17524) | `Formal k` -> root k; `GlobalAddr` array -> `kGlobalKeyBase+id`; (6) `MemberAddr` chain over `Formal`/struct `GlobalAddr` -> root + `root_path` (`member_root` order: outermost first); anything else internal error. Never `->index` of another kind | 5, 6 |
| `E hvq_root_term(key)` (replaces the `formal_var` lambda) | `var(formal_name)` or `global_ref(id)`; `hvq_name` (17508) spells a global root by `viper_name()` (`GB_g__0`) | 5 |

## 1. Commit 5 (F3, global arrays; every member root still refused: internal error in `hvq_root_of`, `trigger_of`)
| function (line) | today | edit | unmet condition |
|---|---|---|---|
| `forall_expr` args (17590-17630) | `GlobalAddr` already lowers to `array_global_ref` (`loc(GB_g(),0)` in contract modes, `ga_` local in code) | none | - |
| `forall_expr` `trigger_of` (17690-17705) | wants a `Var` base | admit `is_array_global_ref(base)`; `leaf_slot` already prints `loc(GB_g(), q)` and the leaf receiver | else internal error (as now) |
| `fq_ival` 17463, `fq_slot_from` 17481 | `q - offset_of(base)` | `fq_from_zero`: omit the offset (`i = q - c`, `q_j == i + c_j`). Code-mode `ga_` text unchanged | - |
| `fq_loop_read`, `fq_check_rows`, `apply_inv`, `apply_check`, loop places | named global arrays work today | none | - |
| `contract_read` class branch (18675-18690) | `elem_at = loc(block_of(bv), slot)` | none (`block_of` folds) | - |
| `contract_read` `leaf_st` (18629) | `Formal` only, else internal error | `fq_elem_struct(arg_root)` (takes a global array of structures) | internal error |
| `contract_read` unindexed `p[r].m` (18758) and `p->m` (18660) | under a quantifier a `Formal` base only; leaf table notes `Formal` only | also `array_global_of`; note `fq_elem_struct(*base)`; else `gv[r].x` in a quantifier is an internal error on a legal program | - |
| `contract_read` sites | `owns(g)`/`reads(g)` are RANGE atoms: `in_range(p, loc(GB_g(),0), N)` scalar; `fq_leaf_site` range branch for structures (item 4's "no code of its own": reached now, NEEDS A TEST: read, write-only-other-leaf twin) | none | unframed -> `permission` |
| `contract_read` Wf branch (19070-19115) | `hvq_formal_root` | `hvq_root_of` | - |
| `wf` ghost facts (a) (42598-42630) | `leaf_struct` indexes `f.params[key.root]` (out of range for a global) | global root: element struct of the array | no fact |
| (b) ties (42635-42695) | skips `GlobalAddr` element reads (42663), `r=-1` for a global leaf read | scalar `g[e]` -> slot `e`; `gv[e].x` -> `{g,{}, {x}}`, slot `e`; `gv->x` (kr = global key, path) -> slot 0; `*g` -> slot 0; only where `wf_hvq_` has the key; `Sub` form: no tie | no tie (false alarm) |
| (c) | `formal_root` already excludes keys >= params.size() | none | - |
| (d) (42725-42775) | `formal_var`, ground form `offset_of(p)` | global root: root term; range atom `reads(g)`: `0 <= s < 0+N` written from literal 0 (not `lo_raw`); via/marker tests unchanged | no fact |
| `apply_frame` 40412 | a global array's range site already frames a global argument | none (verify with a fixture) | `permission` |
| `apply_conjuncts`, `wf_keep_facts` | keep fact written only where the argument lowers to a `Var`: `loc(GB_g(),0)` gets none | none | - |
| call binding (23721) | globals have no formal | none | - |

## 2. Commit 6 (F2, member arrays of scalars)
Block term `T = member(X,k)` = `first_slot_block(bv)`, `bv = loc(T, 0)`; slots 0..N-1; trigger `loc(T, q_j)`.
| function (line) | today | edit | unmet |
|---|---|---|---|
| argument lowering (`forall_expr`, `apply_node`) | `member_addr` 21087: in a `check` it emits the root's null/in-block row and liveness (`ptr_use`); none in contracts and invariants; local/global struct: none | none: those are the root's rows. Text is "forms ..., but `q` may be null ..." (value form); a single read says "dereferences `q`" (tell me if T-S wants that) | - |
| `trigger_of` | `Var` base | admit a member first slot whose chain ends in a `Var` or a global ref; print `loc(T, q)` (not `leaf_slot`, which writes `loc(block_of(bv), q)`) | internal error |
| `fq_ival`/`fq_slot_from` | - | `fq_from_zero` | - |
| `contract_read` class `elem_at` | `loc(block_of(bv), slot)` | `loc(fq_block(bv), slot)` | - |
| `contract_read` framing | `site_takes_cell`: cells then array parts (`leaf_meets` over `al.first`, N): `owns(*p)`, `reads(*p)`, `(p->t)`, `(p->a)`, `gs` already do it | none; a RANGE over structures stays skipped for a binder read (18854) and array parts of structures (18909) | `permission` |
| `contract_read` unindexed `a[r]` | `fq_resolve` gives `ElemAddr(MemberAddr, r)`: today's single read (`elem_slot` folds to `loc(T, r)`) | none | - |
| `fq_loop_read` (18180; 18266) | non-named path: no bound row | member arg: `out-of-bounds` obligation first (`!(off < 0 || N <= off)`, literal N as `inv_elem`'s member branch 7322), then `inv_read_at(..., guard && in)`: flag, framing over places, value chain, as the single read `q->a[e]` prints today | heap struct's array: framing row `permission` |
| `fq_check_rows` (18394) | `!array`: null and liveness of `r.base` (`lvloc(member(..))` is never held) | `FqRead` gets the count; member: no null/liveness (the argument's own rows), bound `!(q < 0 || len(T) <= q)` (the check-mode single read uses `len(T)`), marked and flag rows over `loc(T, q)`; marked text "the object it points to may have ended" through a pointer, "a callee may have kept its object" for `s.a`, `gs.a` | - |
| `old_in_invariant`, entry path | `entry && !entry_root(arg)` internal error | none: check.cpp MUST refuse `cerastes_old(a[k])` over a member argument (il-analyst-v: a case) | internal error |
| `inv_framing_any` (8073), scalar branch | cells, `ArrayPlace` of `s.a` / `gs.a` in `main`, part `RangePlace` of a held `*p`/`gs` | none (empty leaf path; places are tested on the slot by `block_of`) | `permission` |
| `fq_base_formals` (17188) | `root->kind == Formal` only | walk a `MemberAddr` chain to its `Formal` (else `&v[1]`, a global pointer read etc. put arithmetic or a heap read into the trigger; a non-`Var` actual is then bound to `t__N` by the existing code at 23721). `&s` is already a `Var` | - |
| `apply_frame` (40412; skips at 40430, 40438) | skips every path and aggregate site | NEW branch first, only when the application's ARGUMENT node is `member_array_arg` (pass it from `apply_conjuncts`; never by lowered shape: a row decay is also `loc(member(..),0)`): for each unmarked, `via`-free CELL site with array parts (any path: `owns(*p)`, `(p->t)`, `(p->a)`, `gs`), each scalar part of field `sfx`: `guard && block_of(root)==block_of(al.first) && offset_of(al.first) <= offset_of(root) && offset_of(root)+count <= offset_of(al.first)+al.count`. Range and `owns_block` sites: nothing | `permission` |
| `apply_inv` (40999), `apply_check` (41215) | `base->kind != Var` internal error; `named` | admit a member first slot; slot `loc(T, q)`, offset `q`; inv: bound literal N, check: `len(T)`; check: no null/liveness (argument's rows); `place` = `arg_spelling` (`named_array_name` reads `a.var->name`: never call it here) | internal error |
| `inv_interval_frame` | arrays and leafless range places by block and offset | none | `permission` |
| `apply_site_forall` | substitutes the actual node | none: a member or global argument lowers as a written one (item 10) | - |
| `wf_keep_facts` 41595 | argument not a `Var` -> no fact | none (record item 10) | - |
| Wf branch and facts | - | key `{root, root_path, {}, state}`; (a) `has_atom_field`: a site on the root with the field AND, for a member root, holding the member; (b) `p->a[e]`, `p->t.a[e]`, `gs.a[e]` (address: `ElemAddr(MemberAddr chain over Formal/global, e)`, no `Sub`) -> slot `e`; (d) replaces the internal error at 42730: only an `AtomKind::Reads` cell site, key's root, no `via`, unmarked, `path` a prefix of `root_path`, with a part whose `first` is `same_expr` with `chain_ref(root term, root_path)`: `forall s :: {post} {pre} 0 <= s && s < N ==> post == pre` under both guards. No fact from a range atom | no fact |

## 3. Ghost key and facts: what each condition guards
Key `(root, root_path, leaf_path, post)`; only source of name and type; two types -> internal error.
Keys exist ONLY for a class read, so for a legal program: no key -> no fact. (b) scalar reads with NO key (no branch
matches): `p[1].a[e]`, `gv[1].a[e]` (chain meets `ElemAddr`), a load (`Deref` in chain), `Result`, a by-value
parameter, rows, `Sub` form, `*p->a` (its path is `[a]` as a LEAF path, which no key has). (c) formals with empty
root path only. (d) as in the tables. Facts left out are false alarms only.

## 4. Framing by place of use (item 3 of the briefing)
| place | scalar member class | global scalar class | global struct-leaf class |
|---|---|---|---|
| `f__wf` | array part of a cell atom; slot `loc(T, q0)` | `owns/reads(g)` range: `in_range` over `loc(GB_g(),0)` | `fq_leaf_site` range branch |
| clause, call, return | same chain `(D ? read : dummy)` | same | same |
| loop | part / array place (`inv_framing_any` finds: `s.a`, held `p->a`, `gs.a`, `q->a` into one; NOT a heap struct's array) | named places (today) | today (F1b) |
| `check` | marked wildcard rows | today | today |
A class read's disjunct list keeps today's cell disjuncts of the same field (`loc(member(p,0),0) == loc(member(p,1),q0)`,
false by injectivity or a true alias with permission): no change of rule, but lint-owner must parse `loc(member(..), q)`.

## 5. Calls (briefing 5)
Root actual `&s`, `q`: a `Var`, no binding. `&v[1]`, a pointer value read from memory, `&gs`: bound to `t__N` by the
existing code once `fq_base_formals` returns the member's formal. A global in the callee's contract: `loc(GB_g(),0)`
in Call/Ret mode (`array_global_ref`), no binding. Encoder's `forall_parameters` makes a `pure` APPLICATION with
`p->a` inside a callee's quantifier need a bare `p` (`&s` refused there): a pin, not mine.

## 6. Assumptions "the argument is a formal or a local" (all named above)
17188 (`fq_base_formals`), 17524 (`hvq_formal_root`), 17508 (`formal_name` in `hvq_name`), 17700 (`trigger_of` Var),
18266 (slot), 18407 and null/liveness rows (`fq_check_rows`), 18629 (`leaf_st`), 18660/18758 (unindexed leaf),
18684 (`elem_at`), 40430/40438 (`apply_frame`), 40999/41215 (`apply_*` Var), `is_named_array`/`named_array_name`
16850-16857, 42561 (`leaf_struct`), 42647/42663 (ties), 42730 (member root), `entry_root` 18067 (a refusal to keep).
Folded constants: the lowering takes N from the member's TYPE and reads no address constant.

## 7. Refused or internal error, never a fall-back
Internal error: a root of any other kind in `hvq_root_of` / `trigger_of` / `apply_*`; a member array whose element is
a structure or an array; `old` in an invariant over a member/global argument; a class read through members of a member
argument. Refusals are il-analyst-v's and edg-backend's.

## 8. Limits (record does not name them; each frames nothing or loses a fact: fail closed)
1. A member array under `owns_range(p, n)` of structures (a class read, and an application, over `p->a`): `permission`.
2. An application over a member array held only by `owns_block`: `permission` (the quantifier there is framed).
3. `*p->a` beside a quantifier over `p->a` is not tied to the ghost.
4. `main`'s `__wf` method assumes no global facts (42814, `&f != prog_.entry()`): an application over a global
   array in `main`'s CONTRACT may fail its count line. Read, not probed.
5. A `static` local array or structure in code is a global with an owner: framed where its places exist, as today.

## 9. Target text I would write (for mutator-ts and lint-owner; a fixture wins where it verifies and lints)
- `forall q0 :: { loc(GB_g__0(), q0) } range(q0) ==> ...` (i = q0, no `offset_of`); member: `{ loc(member(X, k), q0) }`.
- ghost names `hvq_<m>__GB_g__0_pre`, `hvq_<m>__p_p__0_r1_pre`, `..._r0_r1_post`, `hvq_<m>__GB_gs__0_r1_pre`
  (S50 d1's `g_g__0` is hand-made: the Viper name is `GB_g__0`).
- loop over a member array: bound row (literal 4), framing over the loop's places, flag chain, value
  `ite(place, read, 0)` (not S50 c1's `ite(in bounds, read, 0)`).
- `check`: the argument's own rows, then bound `len(member(X,k))`, marked `v`/`d`, flag, fact.
