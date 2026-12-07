# M4.5f4 planning survey: the predicate code as built (2026-12-07)

Verbatim report of a read-only survey agent (Opus) at commit `c67516cc`, saved by the planning of M4.5f4
(`.claude/plans/m4-5f4-recursive-owning-fields.md`). Nothing was built or run. The planner read in the source the
claims the plan rests on (the reader's atom-beside-instance check and its order before the closure, `close_leaf`,
`instance_call_rows`' silent skip, the duplicate keys by `index`, `predicate_loop_ok`, the holder code and the
carrier backstop of `loop()`, `stmt_holds_fold`). What the plan does with it: section 12's traps 1 to 9 and 11 are
Part A1's list; trap 4 is why the inserted `unfold` is a VIR statement and why a call of a function that holds a
list instance, and a loop whose invariants hold one, count as holding a `fold` (the plan's items 6 and 8); section
9 corrects record 0070's "As built" text (`loop_used_locals` is `collect_local_uses`).

---

# Predicate code as built, surveyed for M4.5f4 "recursive owning fields" (at c67516cc)

Everything here was read only; nothing was run. Each claim is tagged [read] or [inferred]. Where I comment on feasibility, it is marked as inference.

**Path aliases** (all under `/home/mborland/Documents/cerastes/cerastes/`):
- E = `src/backend/encode.cpp`
- L = `src/vir/lower.cpp`
- C = `src/vir/check.cpp`
- H = `src/vir/vir.h`
- V = `src/vir/vir.cpp`
- LH = `src/vir/lowered.h`
- EM = `src/viper/emit.cpp`
- LV = `scripts/lint_viper.py`
- FX = `tests/viper-smoke/memory/s57_d_popn.vpr`

## 1. VIR data

- **`PredicateBody`** (H:984-1024) [read]:
  - `shaped`: set only by the reader's step 2. The checker and the lowering refuse a predicate without it.
  - `nullable`.
  - `Nested {callee, member (an index into the pointee's members), member_name, loc, text}`.
  - `clauses`, a vector of `ValueClause {op, lhs, rhs, loc, text}`.
  - Helpers `has_nested()` and `plain()`.
- **On `Function`** [read]:
  - `predicate` (H:1054) and `pbody` (H:1057).
  - The body's block atom is `requires_[0]`, an `OwnsBlock` atom on `Formal 0` (H:1050-1053). It is read through `predicate_block_atom` and `predicate_block_pointer` (V:2667-2686).
  - `verified()` excludes predicates (H:1082-1085).
  - `id` is the function's index in the `functions_` deque (V:719-727).
- **How a predicate is identified and named** [read]:
  - It is identified only by `f.predicate`.
  - The Viper name is `P_<sanitize(c_name)>__<id>` (`method_name`, L:67-78). `is_predicate_name` requires that form (LH:157-161), and so does the lint's `PRED_ID` (LV:4912).
- **How the reader builds the shell** (E:8766-8790) [read]:
  - `add_function(rname(r), ret, loc_of(decl), end)`, then `predicate = true`, `add_param`, and the `OwnsBlock(Formal 0)` clause.
  - Step 2 then fills `pbody`: `shaped`, `nullable` and `nested` (E:8822-8834).
- **A predicate with no C function behind it already exists in the self-test.** `pred_make` (`src/viper/selftest_cases48.inc:7-15`) builds `k.fn(name, bool, {{"p", ptr}})`, sets `predicate = true` and `pbody.shaped = true`, and adds the `OwnsBlock` atom on `Formal 0` as its `requires` [read].
- **What a synthesized predicate must provide** [read, from the consumers]:
  - a `c_name` that reads well in messages;
  - `loc`, the position of every checker error (C:1271-1315);
  - one pointer parameter with a `loc` (C:1295);
  - `ret = bool`;
  - the atom clause with a `loc`;
  - `pbody`, including `nested.loc`, used by C:1333 and L:9631;
  - membership in `prog_.functions()`, which the checker's `functions_` set (C:1336, 1594), `predicate_decl` (L:944-950) and the leak rows (L:21439) all rely on;
  - a pointee structure in the checker's `structs_` (C:1246).
- **Who reads the name or the position in messages** [read]:
  - `instance_text` = `callee->c_name(arg)` (L:9524-9527).
  - The fold rows build "folds `P(a)` without holding `Q(a->m)`" from `q.c_name` and `member_name` (L:10069-10083).
  - The value-clause note is placed at `c.loc` and reads "this is a value clause of `<c_name>`" (L:10086-10095).
  - The leak messages use `pf.c_name` (L:21462-21541).
  - The comment above the Viper predicate is "C/C++ predicate `<c_name>`" (L:9658).
  - The encoder's refusals stand at the routine's position (`predicate_refused`, E:8512-8518). Every reader step needs an IL routine (`a_routine_ptr`).
  - `nested.text` is never read by the lowering [read: grep].

## 2. The reader (E)

- **Step 1, the signature:** `predicate_signature` and `judge_signature` (8599-8791) [read].
  - A predicate over a structure with an `owning` or `ref_to_uninit` member is refused (8733-8737).
  - Links are admitted (8739-8748).
- **Step 2, the shape:** `predicate_shape` and `judge_shape` (8797-8978), plus `read_nested_instance` (8983-9058) [read].
- **The graph:** `check_predicate_graph` (9064-9117) and `refuse_nesters_of_refused` (9120-9144) [read].
- **Step 3, the value clauses:** `predicate_clauses` (9360-9406) [read].
- **The driver:** `finish_predicates` (9148-9178) [read].
- **State:** the maps `pred_sig_`, `pred_shape_` and `pred_order_`, and the re-entry guard `pred_stepping_` (8487-8507). `predicate_function` is at 9472-9479 [read].
- **Predicate loops:**
  - `predicate_loop_ok` (26444-26506) is called at 31512, 31547 and 31613.
  - `settle_predicate_loops_of` (26520-26564) is called per function at 31810.
  - `settle_predicate_loops` (26566-26600) is called at 35128 [read].
- **Discovery is on demand; the reader never enumerates predicates.** `predicate_signature` runs from:
  - `predicate_use` (9538);
  - `fold_statement` (26195);
  - `finish_getter_measure` (8290);
  - the getter sites (10939, 10958, 11218, 11592);
  - the nested read (9019).

  [read]
- **Order in `run` (34912)** [read]:
  1. `declaration_level_checks` (34916) reads every structure: the loop over `ents.types` at 34759, `struct_info(u)` at 34875.
  2. Routines are encoded, then every body (35119-35122).
  3. `add_static_local_atoms`, `finish_predicates` (35125), the cycle checks, `settle_predicate_loops`, `check_dropped_clauses` (35123-35130).
- **So structures are complete before any predicate is met.** The cyclic `owning` field is refused inside `struct_info` (34685-34703) [read].

## 3. Instances

- **The node:** `Expr::Kind::Instance` with `callee` and `a` (H:605-612), built by `Builder::instance` (V:1413-1420) [read].
- **Argument forms the reader admits** [read]:
  - In a contract, `predicate_use` encodes the argument and then keeps only a `Formal`, or the `Result` in an `ensures` (E:9560-9578): "over something that is not a pointer parameter or, in an `ensures`, the result (a loaded pointer or an offset: M8)". The duplicate key is `arg->index` (9565-9583).
  - In a `fold` or `unfold`: a variable accepted by `instance_call_argument_ok` that is a `Local`, or the null constant for a `fold` (E:26208-26242).
  - In an invariant: a bare `Local` of the parameter's type, once per loop (E:9608-9632).
  - As an argument of a call to an instance holder: a constant or an unmarked variable (E:9722-9731).
  - As the nested instance: only `p->m` (E:9002-9008).
  - A global fails at E:9661-9665 (no local found) or at 9574.
- **Argument forms the checker admits** [read]:
  - `instance_node` (C:1592-1631) accepts only nodes in `instance_ok_`, which is filled for a `fold`/`unfold` (C:4353) and for loop conjuncts (C:4503-4507).
  - `instance_argument` (C:1526-1589): a `Local` for a statement or an invariant (1539-1557); `null` only for a `fold` (1535-1538); in a contract, `Formal` or `Result`, otherwise "neither a pointer parameter nor … the result" (1577-1581).
  - `instance_call_rules` (C:1897-1925).
- **The lowering:** `instance_node` (L:9682-9709) [read]:
  - Method: the unit.
  - `Wf`: `a != null`, or `true` when nullable.
  - Call/Ret: `true`.
  - Any other mode is an internal error.
- **What the lowering does if a loaded argument reaches it** [read the code; outcome inferred]:
  - The unit lowers `*e.a` through `contract_read` (L:13414), a heap read guarded by a chain.
  - `instance_call_rows` silently skips any non-`Formal` argument (L:9850-9853).
  - `instance_returns` raises an internal error (L:9912-9916), as do `predicate_leak_rows` (L:21495-21500) and `getter_frame_rows` (L:9995-10001).
  - `pf_lines` reads `part->a->index` without checking the kind (L:30943).
  - A `fold`/`unfold` would lower `full_expr(*inst.a)` as code (L:10028) and work structurally.
  - In an invariant, `loop_holders` skips a non-`Local` argument (V:2488), and the variable then hits the internal error at L:23511-23517.
- **The body's own link** is never an `Expr`; it is `pbody.nested` (V:2344-2346) [read].
  - It is lowered by `link_leaf` (L:9621-9635) as the pointer leaf `loc(member(p,m),0).v_ptr_…`, in `predicate_decl` (L:9662-9671) and in the fold rows (L:10065-10083).
  - Getters match it as `Deref(MemberAddr(Formal,m))` (`is_nested_link_read`, V:2717-2727).
- **After `unfold stack(s)` the lowering tracks nothing.** There is no held-instance set [read: grep]. Silicon's heap holds `P_nodes(loc(member(s,0),0).v_ptr…)`; each later row is only a query. FX:238-247 [read]:

  ```
  unfold acc(P_stack__1(v_s__0), write)
  assert v_s__0 != null; assert perm(<s.head cell>) > none; assert <s.head flag>
  t__0 := <s.head>; assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)
  v_head__1 := t__0
  assert perm(P_nodes__0(v_head__1)) >= write
  ```

  A later `f(h)` gets `instance_call_rows` over `cenv.formals[k]`, the value of `h` [read L:9854-9872]; Silicon proves it from the heap [inferred].

## 4. "No atom beside an instance"

- **Reader:** E:8109-8129. Its comment: "an atom beside an instance on the same block gives the liveness cell twice: an infeasible state in which everything verifies, S56 (a)". The getter variant is at 8131-8145. `holds_atom` treats an `Instance` as a leaf on purpose (7877-7906) [read].
- **Order matters:** this check runs **before** `apply_owning`, `apply_owning_globals` and `apply_owning_closure` (8146-8148). Closure atoms (`L == NULL || owns_block(L)`, built at 7391-7560) are never seen by it [read].
- **Checker:** `instance_rules` (C:1959-1968) refuses `contract_atoms` and `contract_block_atoms` beside any instance. The duplicate key is `i.a->index` (C:1992) [read].
- **Lint:** LV:5585-5621. Every `.lv` conjunct must be exactly one unit's own; any other `acc` is "an atom beside an instance" [read].
- **What the lowering relies on** [read the code; consequences inferred]:
  1. Each liveness cell is inhaled once: the unit's `acc(lv, write)` (L:9609-9618) is never beside a block atom's `acc(lv)`.
  2. Block separation rows are built only between atom sites (L:10151-10187). An instance's block is never separated from an atom's.
  3. `contract_atoms` skips instances by design (V:1946-1949), so `held_keys`, places, ghost amounts and `blocks_of` never see an instance.
  4. `instance_in_view` lowers the instance's argument inside the getter guard `G` (L:31147-31149). A loaded argument would put a heap read in `G`, while the lint requires a heap-free prior (LV:5496).
  5. The call, return and leak rows assume a `Formal`/`Result` argument (item 3).
  6. Predicate loops refuse any `requires` atom (E:26464-26471, C:7739-7756).
- **Would a block atom on `s` plus `nodes(s->head)` in one `requires` break these?** The blocks differ unless `s->head` points into `s`'s block. Inhaling both then assumes distinct liveness cells, not an infeasible state, so S56's same-pointer reason does not apply directly. But assumptions 2, 4 and 5 and every refusal above break [inferred].

## 5. The unit and the rows

- **The unit** (`instance_unit`, L:9609-9618) [read]:
  - not nullable: `a != null && acc(P(a), write) && acc(lvloc(block_of(a)).lv, write)`
  - nullable: `acc(P(a), write) && (a != null ==> acc(…lv, write))`
- **`instance_rows`** (L:9787-9841) writes, per instance [read]:
  - held: `perm(P_x(a)) >= write`;
  - non-null, except for a nullable predicate;
  - `perm(lv) == write`, guarded for a nullable predicate;
  - then `a != b` per pair.

  Its users:
  - calls: `instance_call_rows` (L:9844-9888), called from `call` at L:17321;
  - returns: `instance_returns` (L:9891-9954), called from `postconditions` at L:21766.
- **`f__wf`:** `instance_node`'s `Wf` branch (L:9701-9706); a `true` instance clause is skipped in the prior (L:32779-32784) [read].
- **Leak rows** [read]:
  - `leak_row` (L:21420-21432) writes `forperm t [t.tok]`, then `predicate_leak_rows` (L:21436-21543) writes, per predicate `pf` in `prog_.functions()`, `perm(P(a)) <= write` for each nullable `ensures` instance (21509-21520), then `forperm x: Ref [P(x)] :: x == a…` or `false`.
  - At a back edge: the token row (L:26831-26841) and the predicate rows (L:26842-26848), with an exemption over the invariant's instances (21447-21474).
- **Viper as emitted:** FX:148 (held), 384 (guarded liveness), 420-422 (back-edge leak rows) [read].

## 6. Lowering of `fold` and `unfold`

- **`fold_stmt`** (L:10015-10109), dispatched at L:19535-19538 [read]:
  - `unfold`: "unfolds `P(a)`, which this function does not hold".
  - `fold`:
    - `block_rows(…, "folds `P(a)`, which needs", …, skip_live=true, skip_null=nullable)` (L:10057-10064; signature at L:9287-9291);
    - the nested held row "folds `P(a)` without holding `Q(a->m)`";
    - the non-null row "…while `a->m` may be null…";
    - the liveness row;
    - one row per value clause, category `fold`.

    Every row is under `a != null ==>` when the predicate is nullable.
  - Then `fold`/`unfold acc(P(a), write)` with an `internal` map entry.
- **No conditional form around a `fold`/`unfold` exists** [read: grep].
- **What would make one possible:**
  - `guarded_stmts` emits `if (g) { rows }` (L:19315-19328), and `emit_ending_assert` emits `if (!c) { assert false }` (L:18387-18398).
  - An `If` whose condition reads `perm` already exists, for a field: `if (known && perm(c.d_x) > none) { wef := flag }` (L:4916-4920, 4939-4950).
  - `PermOfPred` is an ordinary `LExpr` (LH:99-104), and `If` prints any condition (EM:305-313). So `if (q != null && perm(P(q)) >= write) { unfold … }` is representable [inferred].
  - `PermOfPred` is built today only at L:9813, 10005, 10043, 10072, 21463, 21514 and 31666, always inside an assert [read].
- **Held ghosts:** `held_updates` (L:4335-4375) writes `held_o := held_o && holds_token(v)`; `holds_token` (L:4309-4315) reads `perm(tok) > none`. Exemption snapshots: `exm_n := held && perm(cell) > none` (L:21394-21397) [read].
- **Lowered statement kinds** (LH:226-243) [read]:
  - Assign, Assert, Call, If, While, Goto, Label, Block, Comment, FieldAssign, Exhale, CaseSplit, Fold, Unfold.
  - There is **no** Inhale or Assume, and the token list forbids both (`scripts/viper_tokens/allowed.txt:5-6`).

## 7. Access sites (candidates for an inserted `unfold`)

There is no central routine: at least ten emit rows [read]:

| Access | Routine | Line |
|---|---|---|
| Code read (`*q`, `q->m`) | `deref` | L:7173-7231 |
| Null row of the place `q->m`, and `&q->m` as a value | `member_addr` | L:15512-15569 (`&q->m`: 15551-15566) |
| Member write | `store` | L:7851-7925 |
| Structure copy | `struct_store` | L:7451 |
| Write inside an expression | `cell_write` | L:14955 |
| Memory read after the rows | `mem_read` | L:14761 |
| Read in a contract | `contract_read` | L:13414 |
| Read in an invariant | `inv_deref` | L:6661 |
| Read under a quantifier | `fq_loop_read` | L:13209 |
| Callee needs `owns(*q)` | `call_atoms` | L:16168 |
| Callee needs a block atom, or `free` | `block_call_rows` | L:10111 (the `free` rows come from `block_rows` with `dealloc`) |

How the rows land [read]:
- Rows inside expressions go through `obl(full, …)` (L:3511) and are flushed per full expression (`full_exprs` → `flush`, L:19303).
- `store` emits its own rows after `full_exprs` (L:7881-7918).

**Inference:** an `unfold` can only stand at statement level, before `full_exprs`. A chain such as `p->next->v` needs its intermediate pointer evaluated first.

## 8. Hand-over sites (candidates for an inserted `fold`)

All four sites share `instance_rows(is, InstMode, callee_name, row)` (L:9801) [read]:
- **A call:** `call` (L:17262-17321). The rows are obligations in `Full`, flushed before the call.
- **A return:** `postconditions` → `instance_returns` (L:21760-21766).
- **A loop entry and a back edge:** `void loop_unit_rows(const std::vector<LoopInstance>&, const std::vector<InstRow>&, InstMode, std::vector<low::LStmt>& out, const SrcLoc& edge = {})` (L:31056-31091). It is called at L:26565 (entry) and L:26823 (back edge).

## 9. Predicate loops as built

- **The accessors:** `loop_instances` (H:1334/V:2425), `stmt_holds_fold` (H:1336/V:2440), `is_predicate_loop` (H:1339/V:2467), `loop_holders` (H:1342/V:2483), `instance_before` (H:1345/V:2528), and `met_before` (V:2496) [read].
- **`loop_used_locals` does not exist** (record 0070:318 names it). The shared accessor is `collect_local_uses` / `collect_local_uses_expr` (H:1348-1351, V:2581-2629) [read].
- **The checker's refusals** (`predicate_loop_rules`, C:7684-7831) [read]:
  - a `do` loop (7686-7690);
  - two instances of one variable (7695-7699);
  - an unheld pointer variable (7727-7737);
  - a `requires` permission atom (7739-7746) or block atom (7748-7755);
  - an atom in the invariant (7783-7789);
  - any address-taken local (7795-7804);
  - the entry function of a program with globals (7806-7812);
  - an `owning` local or global, or a structure with an `owning` member (7813-7830).
- **The encoder's mirrors:** E:26460-26503 and 26520-26600 [read].
- **The lowering's backstops** (internal errors): L:23509-23518 and 25368-25389 [read].
- **What a holder is:**
  - It goes into `heap_holders_` with no place and no snapshot (L:23459-23529). Its only Viper of its own is the `WF_S` invariant (L:25561-25581): FX:387 `invariant ((v_n__1 == null) || (WF…))`.
  - Case splits against holders are `if (lvloc(block_of(X)) == lvloc(block_of(v_h))) { }`, `if (block_of(X) == block_of(v_h)) { }` and `if (<cell> == <recv>) { }` (L:25811-25832, 25625-25640). They need places, which a predicate loop refuses, so it emits none [read code; inferred].
- **A measure `(G ? pg(a) : 0)`:** `apply_inv_getter` (L:31649-31683), with `G` from `instance_in_view`'s loop branch (L:31102-31118). It is lowered at L:26471-26499: FX:389 `decreases (((v_n__1 == v_n__1)) ? pg_nodes_count__2(v_n__1) : 0)` [read].
- **Where a `decreases` is read** [read]:
  - Loops: `encode_loop_clauses` → `encode_measure` (E:26319-26334, 8316-8365).
  - Functions: `encode_contract` (E:7987-7998), with `getter_measure` for getters (E:8213-8256). `finish_getter_measure` builds an `Instance` clause (E:8309).
  - Forms: integer expressions, and a getter application alone as a component (E:8331-8350, 10526-10532).
- **A predicate in a `decreases` is refused** as `call_in_annotation` with "(a predicate in a `decreases`: M8, record 0070 item 12 applies a getter alone)" (E:9420-9423, reached through `predicate_use`, 9504-9521). The checker also refuses it (C:1604-1609) [read].
- **`decreases P_x(p)` is emitted only for a getter's Viper function** (L:32087-32102; FX:47) [read]. If an instance reached a measure elsewhere [read the code; outcome inferred]:
  - a method's measure (L:30528-30543) would lower to the unit, an `acc`, which is wrong for a measure;
  - a loop's would hit an internal error (L:9684-9689);
  - `explicit_termination` (L:17928-17943) and the `__wf` measure skip (L:32861-32866) need care.
- **Silicon on a predicate as a loop measure:** S57 (b) tested one only on a function (0070:221). I found no spike for loops [read].

## 10. Null instances

- **A `fold` of `NULL`** [read]:
  - The reader admits it (E:26210-26220) and refuses an `unfold` of it (26214-26217).
  - The checker admits it (C:1535-1538).
  - The lowering guards every row as `(null != null) ==>` (L:10050-10064; FX:95).
- **Leaks:** `perm(P(a)) <= write` "(an instance of a null pointer too: unfold it)" at a return (L:21509-21520) and at a back edge (L:21460-21468) [read].
- **The pair row** `a != b` is a false alarm for two null instances (L:9828-9840; a listed limit) [read].
- **The lint** refuses `unfold … null` (LV:5524-5525), admits `fold … null` (5526), and checks the guarded nested row (5477-5480) [read].

## 11. The lint (default deny)

- **Recognition** [read]:
  - A predicate is the head `predicate P_<name>__<id>(p: Ref) {`, a one-line body and `}` (LV:5363-5395, `PRED_HEAD_RE` 4915).
  - `pred_body_problem` checks the body, and the cycle rule is at 5385-5393.
  - Every line that names a `P_` and is unclassified is refused (5676-5681).
- **(i) A predicate with no user definition:** nothing refuses it. The lint reads only the Viper text, and `predicate_shapes` (6336) treats it as declared, which brings the per-predicate `forperm` rows at every end and back edge (6261-6265) [read; inferred].
- **(ii) `if (… perm(P_x(q)) >= write) { unfold … }`:** the `if` line names `P_` and matches no shape, so it is **refused** (5676-5681). The inner `unfold` line passes `PRED_FOLD_RE` (5521-5534). `loop_has_fold` (6006-6007) would treat the enclosing `while` as a predicate loop and require its back-edge rows [read; inferred].
- **(iii) A unit over a loaded leaf beside a block atom in a `requires`:**
  - `PRED_ACC_RE` needs an identifier argument (4920), so it gets "a predicate name that is no `acc(P(x), write)` conjunct" (5457-5458);
  - the block atom's `acc` gets "an atom beside an instance" (5616-5617).

  **Refused** [read].
- **(iv) `decreases P_x(n)` on a `while`:** `_GETTER_DECREASES_RE` is classified only inside `pg_` functions (5403-5408), so this is **refused** (5676-5681) [read].
- **Tokens:** `if`, `perm`, `unfold` and `decreases` are all allowed keywords (`scripts/viper_tokens/allowed.txt`). The token check is context-free, so the token level does not block (ii) [read].
- **Size:**
  - Predicate rules in the lint run from about LV:4906 to 6753 and 6822 to 7059, about 2,100 of its 15,835 lines.
  - In `scripts/test_lint_viper.py`, the classes `PredicateRuleTests` (21893) through `RecursiveGetterTests` (to 24808) make about 2,900 lines [read: section bounds].

## 12. Silent traps

1. **Predicates are enumerated from `prog_.functions()` filtered on `predicate`** in `predicate_decl` (L:944-950), `predicate_leak_rows` (L:21439-21443) and `is_heap_program` (L:8623-8628). A synthesized predicate that is not a `Function` there gets no Viper declaration and no leak rows [read; inferred].
2. **`instance_call_rows` skips non-`Formal` arguments with no error** (L:9850-9853). A callee instance over `s->head` would get no held, non-null or liveness rows at a call [read].
3. **Duplicate keys use `index` without checking the kind** (C:1992, E:9565). A non-`Formal` argument reads `index` 0 and collides with parameter 0's instance; `pf_lines` does the same (L:30943) [read; inferred].
4. **An inserted `fold`/`unfold` is invisible to everything keyed on VIR statements:**
   - `stmt_holds_fold` and `is_predicate_loop` (V:2440-2481), so the reader, checker and lowering treat the loop as ordinary, with heap places and entry snapshots;
   - `predicate_loop_ok` and `predicate_loops_` (E:26444-26504);
   - the checker's `fold` rules (C:4341-4359);
   - the `drop_clause` backstop (E:26199, 26234; 7952-7961).
   - With an inserted `fold` and no allocating callee, an ordinary loop emits no predicate back-edge row (L:26842, `loop_may_allocate` L:28061-28085). A token folded into an instance would be dropped by the invariant's exhale with no row. Only the lint's text-level `loop_has_fold` would catch it [read; inferred].
5. **`writes_in` records nothing for a `Fold`/`Unfold`** (L:22808-22812), while `stmt_touches` reports `true` for them (L:21959-21962). An inserted one is seen by neither [read].
6. **The encoder's IL enumeration `contract_instances_of` (E:11021-11064) reads C attributes.** It misses synthesized instances in `old_value`, getter and measure rules (10879, 10956, 11071, 11522; 7989, 8055) [read; inferred].
7. **`contract_atoms` skips instances** (V:1946-1949), so separation rows, places and `held_keys` never see an instance's block [read].
8. **`holds_token` reads only top-level tokens** (L:4309-4315). A block folded into an instance reads as "not held" to owner ghosts [read].
9. **The checker's `predicate_pointee_ok` (C:1240-1262) does not refuse `owning` members;** only the encoder does (E:8733-8737). A predicate built outside the reader over a node with an `owning` link passes the checker [read].
10. **Making a contract hold an instance changes its callers:** `vir::holds_instance` makes every call stand alone with variable arguments (E:20784, C:1897-1925), and a marked or `owning` parameter is refused beside it (E:9543-9547) [read].
11. **Function ids are deque positions** (V:722). Adding a predicate shifts the ids, and so the Viper names, of every later function [read; inferred].

## 13. Corrections to `code.md` and `loops.md`

- **The reader:** `read_predicate`/`judge_predicate` and their placeholder memo are gone. There are three steps with re-entry guards (E:8456-8507), and cycle checks now exist in the encoder (E:9064), the checker (C:1470) and the lint (LV:5385).
- **Fold and declaration rows:** `fold_stmt` and `predicate_decl` derive the rows from `predicate_block_pointer`, not from the argument's type (L:10058, 9659).
- **`writes_in`** records nothing for a fold; it is no longer an internal error (L:22808-22812).
- **Loops:**
  - A `fold`/`unfold` in a function with loops is admitted (`predicate_loop_ok`).
  - Instances, `pg_` applications and `old_value` in invariants are admitted.
  - The predicate back-edge row stands when `loop_may_allocate || pred_loop` (L:26842).
- **Getters:** an `ensures` on a getter is admitted (E:8055-8063), and a recursive getter gets `decreases P(p)` (L:32089-32101).
- **Holders** moved from "lower.cpp:23125" to L:23496-23529.
- **New line numbers:**
  - `instance_node` L:9682
  - `instance_rows` L:9801
  - `instance_call_rows` L:9844
  - `instance_returns` L:9891
  - `fold_stmt` L:10015
  - `leak_row` L:21420
  - `predicate_leak_rows` L:21436
  - `loop_may_allocate` L:28061
- **Record 0070's accessor `loop_used_locals`** is `collect_local_uses` in the code.
