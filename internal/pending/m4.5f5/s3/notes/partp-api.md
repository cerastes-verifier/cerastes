# Part P API note (il-analyst2 -> orchestrator, edg-backend2), 2026-12-09

No code written; `src/` untouched by this note (src has only item 3's two files). [R] = read in code at the working tree (HEAD 517e4d77 + item 3), file:line;
[S] = a Silicon run I did, files under build/m4.5f5/s3/il2-p/; [I] = inferred. Nothing else was built or run.

## 0. Outcome (read first)
1. **The payload clause and its rows are the block site's own, so lowering reuses existing machinery.** The clause of item 2 is exactly
   `block_conj(leaf, pointer-to-pointee, text, BlockMode::Plain, nullptr, false, nullptr, false, /*with_live*/ true)` under `leaf != null ==>` [R: lower.cpp:9020 `block_conj`;
   S59 (p)'s predicate, `s59_p_records.vpr:37`, ends with `((R != null) ==> ((R != null) && wf && offset==0 && acc(tok) && tok && lvloc == slot -2 && acc(lvloc.lv) && lens && cells && flags))`, the
   same conjunct order block_conj writes]. The rows of item 8 are `block_rows(leaf, ..., Plain, dealloc=false, ..., skip_live=false, skip_null=true, ...)` under `a != null ==> leaf != null ==>`
   [R: lower.cpp:9291 `block_rows`; the node's own block rows in `fold_on_demand` pass `skip_live=true, skip_null=true` at 10008-10018; S59's payload rows contain the liveness row, the whole
   allocation row, the offset, token, lens, per-cell write/flag/range]. Item 12 (leaks) needs **no lowering change** (section 6).
2. **Work in `src/vir`/`src/viper`:** `vir.h/.cpp` (two small definitions), `check.cpp` (about 6 sites), `lower.cpp` (the gate, `predicate_decl`, one new helper `payload_rows`, its two callers `fold_on_demand`
   and `fold_stmt`, the three Part-P-naming internal errors), and self-test cases. No new VIR field: `PredicateBody::Payload {member, member_name, loc, pointee}` (vir.h:1010) is enough.
3. **Question 1 (array-of-scalars payload): YES, the clause covers its cells; cost small.** Evidence: [S] `build/m4.5f5/s3/il2-p/qp_spike.vpr` is a node-shaped predicate whose payload clause holds the record's cells
   as quantified permissions over a heap-read receiver, `forall k :: {loc(member(R,1),k)} 0<=k && k<2 ==> acc(loc(member(R,1),k).v_int)` (and `.d_int`, and the flags), `R = loc(member(p,0),0).v_ptr`: method `use` (unfold,
   read the element, write it, fold) **VERIFIES**; its twin `bad` (an element's flag cleared before the fold) fails exactly at the fold on the flag row ("Folding P(p) might fail. Assertion (forall k ...
   d_int) might not hold", qp_spike.out; 3.1 s and 12.9 s on two runs). Code: `block_conj` already writes the array parts (`arr_quant`, lower.cpp:9100-9150); `block_rows` already writes their rows through the sink
   `ArrRowSink` (lower.cpp:9286, 9470-9530), which `fold_on_demand`/`fold_stmt` pass as `nullptr` today (a node has no array member). Cost: **one sink in the new helper (about 25 lines)**, no new mechanism; risk: Silicon time of a
   quantified predicate in a loop [I], found by the real test. Item 1's wording stays: no narrowing is needed. Condition: an array of STRUCTURES or ARRAYS in the payload structure stays refused (the existing
   `pointee_has_aggregate_array` at check.cpp:6950, M4.8 text `kItem15`), which item 1 does not admit anyway ("a block site can cover today").
4. **Existing self-test cases that flip** (the plan names one; I find five at the lift and two more at the lift of the member rule). Pre-approval needed before I touch them (section 8, question 1).
5. Order: VIR side first with the reader's refusal retained (as Part C): steps S1-S4 below, the reader's R2 last.

## 1. What `check.cpp` and the definitions must say (positive identification)
### 1.1 vir.h/vir.cpp (S1, behaviour-neutral)
`is_node_payload(const StructType& st, const StructMember& m)` = `m.owning && is_node(st) && !is_node_link(st, m)` and `std::vector<const StructMember*> node_payloads(const StructType&)` (declaration order), beside `node_links`
(vir.cpp:2541 area) [R: vir.cpp:2534-2570 defines `owning_edge`, `is_node`, `is_node_link`]. Note `owning_edge` is null for an integer pointee, so an owning `int *` member of a node is a payload by
this definition (not a link, no edge): correct. Update the comment at vir.h:1008-1009 ("empty until Part P ... refuses a non-empty list").
Answer to plan section 3 item 1 [R: vir.h:1010-1017, lower.cpp:9651-9692]: `Payload::member` indexes `StructType::members`; `links` and `payloads` are each ascending by member, and disjoint (agreement net, 1.3);
`predicate_decl` merges by member index for the body (item 2), the folds list links first, then payloads, then the sibling rows of the payload pairs (item 8).
### 1.2 check.cpp `struct_type`'s owning member (S2; today's refusals at 552-566)
- struct pointee, `!link && is_node(st)`: **admitted iff** the pointee `P` is not a node (implied: `!link` and `is_node(st)`), `!struct_has_marked(P)` (no `owning`/`ref_to_uninit` member at any by-value depth; check.cpp:6980),
  not `pointee_has_aggregate_array` (refused earlier at 543), and no by-value cycle (the existing `owning_reaches` branch). Else the existing text with the home M8; **keep the phrase "makes the struct own itself"** (pinned
  by cases23's `owning_field_cycle_self`).
- a node's owning member with a NON-struct pointee (today the branch at 551 is not entered for it: the reader refuses it at the link): **admitted iff** the pointee `is_bool() || is_int()` (VIR has one Int kind, an
  enumeration is one [I: Kind::Int, vir.h:130]); every other pointee (pointer, array, void, float: the reader refuses them earlier, 35958-35974) is an error here, M8.
- `list_node(st)` (check.cpp:1314) accepts an owning member that is a link OR an admitted payload (the two tests above, factored as one `payload_refusal(st, m)` returning the text or empty, used by both).
### 1.3 check.cpp the agreement (S2; `list_predicate_rules` at 1340-1388, replace the refusal at 1361-1365)
For a node predicate, `pbody.payloads` must equal `node_payloads(*node)` exactly: same count, ascending, each `payloads[k].member` indexes `&node->members[member] == node_payloads[k]`, its `member_name` and `pointee`
equal the member's. Any difference is an error naming the payload ("the node predicate 'x' does not list the payload 'rec' of its node (record 0073 item 2)"); this is the VIR half of edg-backend2's net, so a reader that drops
a payload is an `lib_internal_error` there and a `check_program` error here: never an unowned block. `predicate_rules` (1493-1497, a user's predicate with payloads) keeps its text and the substring "has a payload"
(pinned by `nodepl_payload_on_a_user_predicate`), only "in Part P" is dropped. `shaped`'s count test stays about links.
### 1.4 check.cpp backstop for item 4 (M4.8): a block site over a node with a payload
The reader refuses it (plan section 4). A VIR backstop in `list_site_rules` (check.cpp:2240-2300, the loop over `st.members` that today skips an owning member that is not a node link leaf): an owning member of a
STRUCTURE `st` that `is_node_payload` under a block atom on a formal/result is an error "a block site over a node with a payload (record 0073 item 4: M4.8; hand the node over folded)". Twin: the same without the
payload is the existing site (accepted). [I: the rule is not reachable from the reader once it refuses; it stands so a reader defect is not a silent weakening.]

## 2. Lowering: the gate, the clause, the rows
### 2.1 The gate (`node_predicate_gate`, lower.cpp:9651-9700)
The `!f.pbody.payloads.empty() ||` disjunct goes; instead each payload is checked: `member` in range, the member is an owning pointer, `*member.type.pointee == payload.pointee`, not a link, ascending, else the
SAME internal error with its text prefix kept: "the node predicate 'x' has N links and M payloads, which this step does not lower (...)". The three self-test pins of that prefix (`nodepl_lower_link_to_another_predicate`,
`nodepl_lower_list_predicate_link_to_another_predicate`, `partc_lower_link_to_the_wrong_node_predicate`, and `nodepl_lower_payload`'s "has 1 links and 1 payloads, which this step does not lower") stay
unchanged and green (`nodepl_lower_payload`'s data is a payload on member 0, a scalar: malformed, so it keeps being refused by the gate: now as a fail-closed shape check, which is what the case tests).
### 2.2 `predicate_decl` (item 2)
After `block_conj(...)`, iterate the owning members in MEMBER order: a link -> `instance_unit(*l.callee, link_leaf(f, l, p))` as today; a payload -> `low::implies(ne(leaf, null), block_conj(leaf, member.type, "p->" + name, BlockMode::Plain, nullptr, false, nullptr, false, true))`.
`link_leaf` (9625) is generalised to `member_leaf(pred, member_index, loc, p)` (the loop over `block_cells(p, pt, "p")` with `c.path.size() == 1 && c.path[0] == member`; a payload's cell has the same path form). Output for S59's
entry: byte-for-byte line 37 of s59_p_records.vpr, modulo names [I: to be proven by the lc case below].
### 2.3 The rows (item 8): one helper, two callers
New `payload_rows(const Function& pred, const E& a, const std::string& arg, const E& outer_guard, const std::string& who_needs, bool at_return, const std::string& value_stem, const std::string& whole_message,
std::vector<low::LStmt>& out, const std::function<low::Meta(const char* category, const std::string& message)>& meta_of)`: per payload in member order, `block_rows(leaf, member.type, arg + "->" + name, Plain, false, add, who_needs, at_return,
Allocator::Platform, "", &adda, false, /*skip_live*/ false, /*skip_null*/ true, value_stem, whole_message)` where `add(cat, cond, msg)` is `emit_assert(out, implies(outer_guard, implies(leaf != null, cond)), meta_of(cat, msg))`
(the two-level implies matches S59: `(res != null) ==> (R != null ==> (...))`) and `adda` is the array sink: `name = new_temp(Ref); assign_guarded(out, outer_guard && leaf != null, name, first); t = var(name);` unmarked: `emit_assert(out, implies(g, rowf(t)),
meta_of(...))`; marked: `emit_marked_row(rows, rowf(t), meta_of(...)); out += guarded_stmts(g, rows)` (the same shape as the sinks at lower.cpp:10848 and 22451). Then per pair of payloads of ONE pointee type (`*pointee_x == *pointee_y`): the sibling row
`emit_assert(out, implies(outer_guard, (vx == null) || (vx != vy)), "... while `a->m1` and `a->m2` point to the same object")` (the link version at 10077-10104 is the model; S59 `two_payloads.vpr` is the target, the row stands after every payload's rows).
Callers: **`fold_on_demand`** (10035-10040: replace the `payloads.empty()` internal error; call after the links' loop and sibling rows, before the `Fold`, with its `row`'s guard/meta/note) and **`fold_stmt`** (10641-10647: the same, after the links' rows, before the link sibling rows or after
them: item 8 says links' rows, link siblings, payloads, payload siblings: after). Types: pairs of one pointee type only (a payload and a link, or two payloads of different types, never share a block: a typed block [I]; if the owner prefers every pair, one more condition).
### 2.4 What does NOT change [R]
`inserted_unfold` (its guard is the node's first link cell: lower.cpp:10560-10570), `null_instance_fold`, `instance_unit`, the pair rows (`instance_rows`), `separation_rows`, `leaf_value_rule` (it keys on the POINTEE's predicate: `list_predicate_of(ptr_type)`, lower.cpp:5454-5470: a payload leaf takes
the plain 0055 rule, as S59's `entry_push` does), `exempt_owned_fields`, the loops' rows (they call `fold_on_demand`).

## 3. The leak rows (item 12) [R]
`predicate_leak_rows` (lower.cpp:22134-22260) writes one `forperm x [PL_<node>(x)]` row per node predicate and `leak_row` the `forperm t [t.tok]` row: neither enumerates a predicate's members. A payload's token **inside** an instance is invisible to `forperm t [t.tok]` and counted by the instance's row;
an **open** node's payload (after an unfold) is a top-level token, caught by `forperm t [t.tok] :: false` unless an `ensures` block site hands it back, exactly as any owned field. This is S59's twin `pop_leaks_record_fail` (the token row at the method end) and
`record_not_freed_fail` (the loop's back edge). So: **no code**, but the self-test pins it (a case whose Viper has exactly one `PL_` row and the token row: with and without the payload the rows are identical text).

## 4. The M4.8 refusal and the reader (what I need from edg-backend2)
1. Payload data per node predicate: `payloads` ascending by member index, `member` = index in `StructType::members`, `member_name` = the member's name, `pointee` = a copy of the member's pointee type, `loc` = **the member's declaration**
   (my choice, your default: it is the line a user's refusal points at; links keep the structure's `l`). Answers your plan section 8 question 4.
2. The reader refuses what 1.2 refuses, first (positive identification, its homes); VIR's rules are the backstop and their texts say M8/M4.8 as the record's "Not built".
3. **Array payload (your Question 1): admit.** A pointee structure with an array-of-SCALARS member is covered (section 0.3). Refuse at the member, as today, an array of structures or arrays (kItem15).
4. Order: I do S1-S4; the reader's R1 may go any time (behaviour-neutral); R2 (lifting the refusal) only after my "VIR SIDE DONE" with the self-test and Silicon evidence; the Part-P-naming texts in `lower.cpp`/`check.cpp` are mine and are gone by S4.
5. A marked structure payload reported once (your question 3): VIR's `list_shape`/`struct_type` report it once at the member (1.2): the reader's choice stands.
6. The lint (lint-owner): the payload clause is `p.leaf != null ==> <block clause>`, which for an array-of-scalars payload holds `forall k ...` conjuncts (qp_spike.vpr); tell the lint-owner (item 16).

## 5. Steps, in order, each with its proof (VIR self-test = `build/cerastes-vir-selftest <dir>`; baseline = i3/selftest)
- **S1** definitions (vir.h/.cpp). Proof: self-test byte-identical to i3 (`diff -rq` empty), counts unchanged; format.
- **S2** check.cpp 1.2-1.4 + gate 2.1. Flips (section 8): `nodepl_payload_on_a_node_predicate`, `listpl_predicate_not_over_a_list_node` (rewritten data), `owning_field_cycle_self` (rewritten data), `partc_payload_of_a_node_refused` -> a positive.
  New rc twins (each one cause): payload struct with an owning member (M8); with a `ref_to_uninit` member; `owning int *` pointee `int **` (pointer pointee); payload not in the predicate (the agreement); payload listed that is no owning member; payloads out of order; a user's predicate with a payload (existing);
  a block site over a node with a payload (1.4) and its positive twin (a site over a node without a payload). Proof: self-test: only the flips and the new rc cases differ; no lowering file changes (no payload program lowers yet).
- **S3** lowering 2.2-2.4. New lc positives (each pins its text and verifies when run): `partp_predicate_payload_clause` (S59's `entry`: clause text, link then payload), `partp_predicate_payload_before_link` (member order: payload first), `partp_predicate_int_payload`
  (`owning int *`, `bool *`), `partp_fold_on_demand_payload_rows` (a function that returns the node: the rows in S59's order), `partp_written_fold_payload_rows`, `partp_two_payloads_sibling_row` (same type: the row once) with its twin
  `partp_two_payloads_of_two_types_no_sibling_row` (the row absent), `partp_array_payload_clause_and_rows` (array-of-scalars record: `forall` in the clause, the sink rows in the fold), `partp_leak_rows_same_with_a_payload` (3). Raw-lowering `ru`: the three existing
  `nodepl_lower_*payload*` cases stay (malformed payload data on member 0: still internal errors, texts kept) + one new (payload member that is a link). Proof: self-test: the new cases only; then **Silicon on every new lc** (share 3, `xargs -P 3`): all must verify
  (the hand-built programs are correct); a deliberately wrong twin per row kind is the test-mutator's C-level work (record not freed / never written / shared / two payloads sharing a block, S59's five `*_fail.vpr`, whose `expect:` lines are the targets: `assertion.false` at the token row, the cell-value row, the second hand-over's token row, the sibling row).
- **S4** the Part-P-naming texts lifted (the three internal errors keep their prefixes), comments, `internal/encoding.md` sentence is the orchestrator's. Proof: `scripts/format.sh --check`, the self-test, my freeze `i4/bin`.
- **Then** "VIR SIDE DONE" to you: the reader's R2, the regeneration (vprdiff: only new tests), and the probes P1-P12 on the full build. Silicon-expensive risk to watch in P10/P11: loops over a payload node (the loop's cell framing after the inserted unfold; S59's loop is hand-written, the real loop lowering has not met a payload).

## 6. Compared with S59 (p)'s hand-written Viper [R: tests/viper-smoke/memory/s59_p_*.vpr]
| S59 text | lowering (after S3) |
|---|---|
| predicate `PL_entry__1`: block atom, link unit, then `(R != null) ==> block clause` | `predicate_decl` 2.2 (merge by member index) |
| fold on demand: block rows, empty-instance fold, held row, liveness row of the link, then the payload's rows under `res != null ==> R != null ==>`, then `fold` | `fold_on_demand` + `payload_rows` 2.3 |
| two payloads: after both payloads' rows `res != null ==> (R1 == null \|\| R1 != R2)` then `fold` (two_payloads.vpr:~236) | the sibling rows 2.3 |
| `entry_push` stores `e->rec = rec` with `(R != null) ==> (offset==0 && token)` | `leaf_value_rule` unchanged (no list predicate for a record) |
| ends with `forperm t [t.tok] :: false` and `forperm x [PL_entry(x)] :: x == null \|\| x == res` | the leak rows unchanged |
| `_nosib_fail`: without the sibling row Viper's own fold fails (`fold:insufficient.permission`, internal) | the audit's contrast (Audit AL): `viper_mutate.py` removes the row |
Differences I expect and will report: the names of locals (`t__N`), the guards' spelling, the messages (S59 has none).

## 7. Risks (honest list)
1. The loop (P10/P11) is the one place the real lowering has no evidence for a payload: `entries_dispose` is a predicate loop whose body unfolds `e` and frees `e->rec`; the loop's entry/back-edge rows are `fold_on_demand` (covered), the framing of the rec cells after the unfold is the loop's own machinery [I].
2. Silicon time: a payload clause adds one block clause per payload to every unfold/fold; a quantified clause (array payload) more; measure at S3 (the spike: 3.1 s).
3. `block_rows`' `whole` text for a payload reads "<who> to own the whole allocation `e->rec` points to ..." (it was written for a node's own block): I will pass a `whole_message` naming the payload; the wording is for the audit.
4. The sibling rule for payloads is per pointee type, as the record says; a payload type is a structure or integer type, so two members of different types cannot name one typed block [I]. If the auditor wants every pair, it is one condition.

## 8. Questions for the orchestrator
1. **Pre-approve the self-test flips (invariant 1: existing cases)**: (a) `nodepl_payload_on_a_node_predicate` (selftest_cases56.inc:136, expects "a payload is built in Part P": text becomes false; new expectation "does not list the payload"); (b) `listpl_predicate_not_over_a_list_node`
   (cases53.inc:51, expects "is not over a list node"; its data is a payload `prev` to `other {int v}`, a valid payload after Part P: I rewrite the data (the payload structure gets an owning member: M8) keeping the expectation); (c) `owning_field_cycle_self` (cases23.inc:195, expects "makes the struct own itself"; data = a payload `data` to `payload {int v}`: same rewrite,
   expectation kept); (d) `partc_payload_of_a_node_refused` (cases59.inc:782, expects "payload of a node": becomes a positive lc + a twin rc for a payload with an owning member). The three ru cases `nodepl_lower_payload`, `nodepl_lower_fold_on_demand_payload`,
   `nodepl_lower_written_fold_payload` and the other `ru` pins keep their expectations (2.1). Default if you do not answer: I change none of them and stop at S2.
2. Array-of-scalars payload: **admit** (section 0.3; evidence qp_spike). No owner nod is needed (item 1 as written admits it); say if you want it refused anyway.
3. `loc` of a payload: the member's declaration (4.1). Say if you prefer the structure's.
