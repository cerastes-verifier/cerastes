# il-analyst-L report 2: Part K in the lowering (M4.5e3 session 1, record 0082 items 3 and 5)

Base ca6caecaf8. Only `src/vir/lower.cpp` changed (`lowered.h` and `src/viper/emit.cpp` untouched: emit prints ghost names as given).
No commit, no counsel call, no UNSOUND finding.

## What is in (names in src/vir/lower.cpp)
- **K1.** `struct HvqKey {root, root_path, leaf_path, post}`; `std::map<HvqKey, Type> wf_hvq_`; `hvq_name(f, key)` writes
  `hvq_<m>__<root>{_r<k>}{_m<k>}_<pre|post>`; `formal_var`, `app`, `has_atom_field` take the key.  Map order with empty paths is the old
  (formal, post) order.  Two reads that give one key two types: internal error (writer in `contract_read`), first write kept.
  Facts: (a) by key and its type; (b) looks up `{root, {}, {}, post}` (the scalar skips unchanged); (c) as item 5 words it: two different
  formal roots (`formal_root`: within the parameters, root path empty), equal leaf paths, one state, equal cell field, and for non-empty
  leaf paths one `StructType` (`leaf_struct`); (d) a key with a root or leaf path is an internal error, by name.
  `has_atom_field` asks for the leaf: with a non-empty leaf path also `site_holds_leaf` (a range over structures: the element's scalar
  leaf of that path and field; a cell atom: a cell whose member path from the root is the leaf path).
- **K2.** `hvq_formal_root(root node, f, loc)`: a `Formal` within the parameters, else internal error; used by the writer and by fact (b)'s
  element branch.  No other read of `Expr::index` for a ghost's root.
- **K3.** `fq_binder_dependent(address)` (`vir::bound_read_at` answers neither None nor Unindexed): internal error in the unindexed arm of
  `fq_loop_read` (trap 9) and, record item 3, in `contract_read` too.  Trap 12: `fq_cls >= 0 ||` at both "very place read" drops
  (`owns`/`reads` cells and `owns_block` cells).
- **K4.** `FqClass::leaves` (`FqLeaf {path, ghosts}`) replaces `ghosts`.  `fq_collect` and `fq_binder_class` (now returns `FqAt {cls, leaf}`)
  go through `vir::bound_read` / `bound_read_at`; `fq_index_form` is deleted.  BadIndex and Unmatched are internal errors.  The ghost's key
  takes the leaf's path, the ghost is filed on the leaf.  Internal error on a non-empty leaf path, by name: `forall_expr` (before any
  trigger or row), `old_in_invariant`, `fq_loop_read`, `contract_read`.

## BadIndex and Unmatched: every consumer of the matcher in lower.cpp (il-analyst-V's note)
A class is taken only from `Class` (`fq_collect`; `fq_binder_class` answers no class otherwise).
- `fq_collect` (walks the whole body first): BadIndex and Unmatched are each an internal error.
- `old_in_invariant`: no class -> its `cls < 0` internal error.
- `fq_loop_read` (every Deref under a binder in a loop invariant or a `check`): no class -> `fq_binder_dependent` internal error (in a
  `check` an Unindexed read is an internal error too, as before).
- `contract_read` (every Deref under a binder in the other modes): no class -> `fq_binder_dependent` internal error, before `fq_resolve`.
- `forall_expr`, `fq_check_rows` and the ghost writer see only what those admitted.  `deref()` sends every Deref under a quantifier to
  `fq_loop_read` or `contract_read`; `fq_resolve` is called only in the two guarded unindexed arms.
A `Class` with an empty path is an `ElemAddr` address (`member_root` strips `MemberAddr` only), so the `e.a->b` of the class arms stays safe.

## One change of behaviour, hand-built VIR only
An element address of the `p - i` form under a binder was a class read (`fq_binder_class` ignored `elem_form`); `bound_read` answers
BadIndex, so it is now an internal error.  The encoder refuses that form; no self-test case or corpus file holds it (proofs below).

## The probe (two leaves of one element)
Not reachable before Commit 2, so not run: `check_program` admits no `MemberAddr` in a quantifier's function body (check.cpp, the body's
`switch` under `cur_forall_`, message at 9716), and the lowering stops in `forall_expr` / `contract_read` before the writer.  A probe needs
those guards removed, which is session 2's work.

## Unexercised until session 2 (dead code today: session 2 must test each)
The `_r`/`_m` parts of the name; fact (c)'s structure-type test; `site_holds_leaf`; every member-path internal error.

## Not a class-key walker, left as is
`fq_base_formals` keeps its own `ElemAddr(ForallArg)` match: it only collects the formals a call binds to locals (T-A does not list it).

## Proofs
| Step | -Werror build | format --check | self-test (5615 / 1792, 0 problems) vs S/base/st |
|---|---|---|---|
| K1 | ok | ok after formatting | 11230 files, 0 differ |
| K2 | ok | 175 conform | 11230 files, 0 differ |
| K3 | ok | 175 conform | 11230 files, 0 differ |
| K4 (final) | ok | 175 conform | 11230 files, 0 differ |

K1 was built by il-analyst-V's build (mine found nothing to do); all four builds hold the others' uncommitted files of the moment.
**Regeneration: not completed; left to V-0** (the coordinator's order: edg-backend's encoder part is in, so the final sources differ from my
k4 binary, and V-0 runs on a snapshot of the final tree).  My k4 run had started and was stopped part way: the 2070 files it had written
(1035 `.vpr` and their maps, of 17738) are byte-identical to S/base/vpr, 75 of those `.vpr` with a user quantifier.  That is a partial look,
not a proof.  My K1, K2 and K3 regenerations were stopped earlier on the coordinator's word and give no result.

Not run: a complete regeneration, run_tests.py, Silicon, any lint (the self-test files are the base's bytes).
Scripts and logs: S/il-analyst-l/ (k1.py..k4.py, st.sh, regen.sh, build-k*.log, k*/).

## After Audit K, finding 1 (fixed)
`forall_expr`, after the joint view: in `f__wf`, if a class's leaf has no ghost function, return as the other internal errors do; if nothing was
recorded, record one.  No abort in `low::forall_`.  Proof: `il-analyst-l/fix-k/` (`h2.cpp` = the auditor's case, copied; `build.sh`; `h2.txt`).
Before: `getter_forall_result THROWN: a quantifier has at least one trigger`.  After: check_program now refuses it (il-analyst-V's fix); lowered
past the checker (`skip_check`) it ends `INTERNAL 1: the root of a quantified read's ghost function of f is not one of its parameters`.  Every
refused case of h2 lowered past the checker, plus six added "class read beside an unmatched read" cases (both orders; `requires`, `check`, loop
invariant) that reach the early returns of `contract_read` and `fq_loop_read`: recorded internal errors, none thrown, h2 rc 0.  No other early return
needed a change: in the loop modes a trigger is a `loc` term, not a ghost.  -Werror, format (175 conform), self-test 5615 / 1795, 0 problems, 11230
files identical to S/base/st (on the tree with the others' current files).  No regeneration, no Silicon.
