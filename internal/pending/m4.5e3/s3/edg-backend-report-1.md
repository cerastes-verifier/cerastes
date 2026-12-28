M4.5e3 session 3, edg-backend, report 1: tools, frozen base, trial merges, the reading for the encoder's gates

I changed nothing in src/, scripts/, tests/ or include/ (the staged src/ in W is the orchestrator's checkout of 67b4675793). No counsel call. No verifier run (every probe used the silicon_timeout hook).

## 1. Tools
S/tools/ is session 2's set re-pointed to build/m4.5e3/s3 (README rewritten last; refs refs/tmp/e3-*, slice cerastes-e3.slice). memrun tried (`memrun true`). Watchdog started (pid 3961416, 14 h).
Not re-pointed on purpose: lint_weaken.py still names lint-owner2/weaken under s3 (fix before use). boxcheck-alone.sh shares the lane ~/cerastes-e3 with what S15's joint check may use: look before use.

## 2. Frozen base: S/frozen/base0 (env.sh, README)
HEAD f4327da6cd; `git diff 4bec32d516 -- src include` is empty; `cmake --build` (under build.lock) had no work and left the three binaries' sha256 unchanged. The binaries are dated 10:07 local, before 4bec32d516's commit (13:01): ninja's mtime test is the evidence that they are its source.
The driver's include directory is compiled in (W/include); base0 reads W's header. include/ is copied beside for reference only.

## 3. Baseline: copied, see "Baseline" below.

## 4. Trial merges (`git merge-tree --write-tree`; output in S/edg-backend/merge/)
| | m5b-keep-written (3ee6c2b8fa) | s18 (61148e34f8) | cxx-library (84d33617e0) |
|---|---|---|---|
| HEAD | handoff, questions, status | handoff | m8.md, questions, status |
| s15 tip (a992af8200) | clean | clean | m8.md, questions, status |
| 67b4675793 (s15's merge of us) | handoff, questions, status | handoff | m8.md, questions, status |
HEAD x s15: scripts/check.sh (the two floors; shell variables) and src/vir/lower.cpp INSIDE a function body (`contract_read`: HEAD's `elem_at` against S15's `ro_chain`/`ro_cells`). 67b4675793 contains HEAD and holds its resolution (both kept). No other code conflict in any pair.

## 5. Reading (lines are 67b4675793's encode.cpp, copy in S/edg-backend/newbase/; the functions below are byte-identical to HEAD's, except place_address's `register_ro_read_through` name)

### (a) Roots of a SCALAR quantified read (probes S/edg-backend/probes/roots, roots.out; base0)
| root | invariant | check |
|---|---|---|
| parameter (owns_range or reads_range), `p + 1` | yes | yes |
| pointer variable `q = p` | yes | yes |
| pointer variable whose address is taken | no ("an argument of a quantifier that reads memory...") | no |
| local array, `&v[1]`, `v + 1` | yes | yes |
| global array, `&g[1]`, `static` local array | yes | yes |
| heap (`malloc(n * sizeof(int))`) | yes | yes |
| `const` local array | yes | yes |
| `const` global array | no ("the `const` array `cg` as an argument of a quantifier") | no |
| member array `s->a` | no (session 4) | no |

Plain (no quantifier) STRUCTURE reads today (probes/plain.out): a `check` accepts `p[0].x` and `p->x` over every root. An invariant accepts `p->x` over every root, and `p[0].x` only over a parameter with owns_range/reads_range, a local array, a global array, a `static` local array; not over a parameter with only owns(*p), a pointer variable (`q = p`, `q = &v[1]`) or a single heap structure. (A counted allocation of structures is refused at the malloc: there is no heap array of structures to quantify over.)

Proposed list for a STRUCTURE element (the scalar list intersected with what the plain read admits at the site):
- check: every scalar "yes" root (forall_base_ok unchanged).
- invariant: named arrays (local, global, static local; through `&a[c]`, `a + c`) and a parameter copy with a struct range atom (through `p + c`). A pointer variable stays refused with the existing struct_range_carried text.
Note for the orchestrator: plan §2 names three roots (a parameter's range, a local array, a global array); record item 2 says "what 0061 item 3 and 0065 item 10 admit for a scalar element", which in a `check` includes a pointer variable and a heap structure. I would follow item 2 (no encoder refusal of its own), provided il-analyst-L's check rows cover such a root; if it should be refused, say so: it is one condition.

### (b) Which gate stops each form for a structure element, in order
Every root that passes the argument gates stops at the same first gate (all 24 struct probes).
1. forall_site_read (30419ff): position, argument form, reject_named_array_in_contract (member arrays), `const` global, "reads memory". All stay.
2. element_base 3019-3027 (indexed reads): `cx_.forall != nullptr` and a structure pointee -> kMemberReadInCodeQuantifierText. (forall_base_ok at 3004 has run.)
3. subscript_address 3091-3115 (invariant only): `!named_local` is true for every ForallArg base, named arrays too -> struct_range_carried(ForallArg) is false -> "a member of an element of a pointer (`p[e].x`) in a loop invariant...".
4. Unindexed `p->x`, `(*p).x`: member_read -> place_address (36528ff) -> expr(p). NO root test on this path at all (neither forall_base_ok nor forall_deref_ok).
5. forall_body_ok 30121: member branch, member_reads_under_binder() false -> the same text.
6. forall_loop_body_ok 30216: `Deref(MemberAddr...)` is no case of its own, recursion reaches the ElemAddr -> "the address of an element used as a value".
7. forall_site_read 30760: the 8-combination limit is `cx_.contract &&` only.
8. Behind the encoder: check.cpp forall_member_read (requires/ensures only), lowering internal errors, lint _leaf_verdicts.

### (c) `cerastes_old(a[k])` in a loop invariant today (probes/old.out; same in C++)
Accepted ONLY under a quantifier's binder in an invariant (outside one: "a conversion to or from a pointer type"; in a `check`: old_outside_ensures). `a`'s argument must be a bare pointer parameter (array syntax `int p[4]` too) that is never assigned, not address-taken, with owns_range or reads_range in `requires`; the operand exactly `a[k]`, `k` the bound variable; `bool` or integer. Refused: `q = p`, a local array, a global, `p + 1`, `a[k + 1]`, `*a`, a member. Two parameters' olds in one body: accepted.

### Edits I will make (encode.cpp only; gates opened LAST, on your word)
| function | accepted (positive identification) | stays refused, text/tag |
|---|---|---|
| member_reads_under_binder | today's contract case, OR `!cx_.contract && (check_clause \|\| (loop_clause && loop_invariant))`; both only with pure_fn == nullptr and fn neither pure nor predicate | pure contexts: today's texts unchanged (so kMemberReadInCodeQuantifierText is not reworded) |
| element_base 3019 | structure pointee under a binder when member_reads_under_binder(); then struct_element_pointee_reason as today | else kMemberReadInCodeQuantifierText, unsupported_expression |
| subscript_address 3091 | for a ForallArg base: take argument_root(cx_.forall->args[arg_index]); AddrOf/GlobalAddr (named array): pass; Local: struct_range_carried(*root); anything else falls into the refusal | today's two texts, unsupported_expression |
| struct_range_carried | no change (receives the resolved argument) | |
| member_read (beside place_address; stale plan name, same function set as the unindexed arm) | under cx_.forall, `vir::member_root(a)` of kind ForallArg must pass forall_deref_ok (root test, and `p->x` of a named array refused like `*a`: write `a[0].x`) | forall_base_ok/forall_deref_ok's existing texts, unsupported_annotation |
| forall_loop_body_ok | a Deref whose address forall_member_address accepts: recurse into the index only; in a `check` the index must name the bound variable | check, `p[r].x`: "(`a[r]`) in a `check`"; check, `p->x`: "(`*p`) in a `check`"; pointer leaf in a check: existing first test; `&p[i].x` as a value: forall_body_ok's "this expression..." |
| forall_body_ok | no change (member branch keys on member_reads_under_binder; `*p[i].q` stays refused by behind_member_load) | |
| forall_site_read 30760 | forall_trigger_sets_ok in every position (drop `cx_.contract &&`; item 3) | unsupported_annotation, existing text |
| old_element_in_quantifier | peel `eok_dot_field` nodes down to a subscript; same base test; build with contract_place_address for a member chain, contract_element_address otherwise; result `Deref(MemberAddr+(ElemAddr(ForallArg, Bound)))` or today's shape; leaf `bool`/integer | pointer leaf, `(p + k)->m`, `p[k].a[0]`, `p[k + 1].m`: other_shape; its wording ("a member, a structure element") must be updated, allowed as text-only for old_loop_forall_reject_*.c (plan §2) |
| reject_named_array_in_contract, loaded_read, forall_base_ok | no change | |
"expr_touches" and the loop's places are lower.cpp's (28915; it recurses into the quantifier's body): il-analyst-L's.

### Checked on the merge's sources (W/build/cerastes after the orchestrator's build of 67b4675793's src, exit 0; probes/const/)
- A `const` GLOBAL, `static` global or `static` local array of structures is refused at the argument ("a read-only block under a quantifier"), before the member gate: stays so, no edit.
- A `const` AUTOMATIC local array of structures, and a pointer variable into a `static const` global one (`const struct P *q = K`), stop only at the member text, so F1b admits them: the same as the scalar today (`const int v[5]` under a quantifier is accepted in both positions). I would leave it as the scalar rule does (ruling 2). For il-analyst-L: through `q` into `K` the rows run over a read-only block, which frames no leaf read (item 4): expected `permission`, to be seen by a run.
- A baseline rejection that reaches `&p[i].x` inside a loop quantifier would change text (member text -> forall_body_ok's "this expression..."). None found in tests/ by grep; the rejection comparison is the proof.

### Phase 2 rulings that concern the gates
1 (which places frame a leaf read): the lowering's; no encoder edit, nothing refused by the encoder for it. 2 (a `check` takes every argument the scalar takes): as the table above, forall_base_ok unchanged; (a)'s note is settled. 6 (`a[r]` below member steps): the forall_loop_body_ok row above (the index of the member branch must name the bound variable in a `check`).

## Baseline (added after the report's first draft, on the orchestrator's message)
S/base/vpr 36,672 files (S15's m1/vpr: its run of 3b542485a7's tests with the join binaries; 3b542485a7 -> 67b4675793 changes scripts/ only among tests, doc, src, include, third_party, scripts); S/base/st 11,734 files, 5867 cases (join/st); S/frozen/base1 = frozen/join, SHA256SUMS OK: cerastes f7a3e9b3..., cerastes-fe 3f0e6a06..., cerastes-vir-selftest 275cf22f....
Rejections: S15's join-rej ran join-wt (d253a86b14's tests), not the merged tree: 6798 files against 6757 runs of the merged tree (tools: edg-backend/rejlist.py over s15/s3/m2-wt: 0 missing, 41 extra = rejections the merge lifts). Copied to S/base/rej-out, the 41 removed, the one rejected test whose source differs (const_arr_ptr_pick_arithmetic.cpp, c++20) rerun with base1. So S/base/rej-out is the merged tree's 6757 runs: tag, line and raw text, exit status. Not rerun: the other 6756 (same source, same binaries).
Paths differ from a run over W: compare with tools/cmpvpr.py (base checkout = .../worktrees/s15) and the new tools/cmprejbase.py; neither has been run against a new build yet.
base1's include (s15/.../join-wt/include) and vlibc (s15/third_party/vlibc) are compiled in; env.sh cannot redirect them. W/include equals join-wt/include today. After S15's cleanup a frozen base has to be built here (mkwt.sh).
When the merge commit lands: its src, include, tests and doc must equal 67b4675793's for this baseline to stand (not checked: no commit yet).

## Ran
git merge-tree (9 pairs); cmake --build (no work); probes/run.sh base0 over probes/{roots,old,plain} plus seven C++ copies; probes/const and two roots with W/build/cerastes (the merge's src). Generators: probes/gen.py, genplain.py.
