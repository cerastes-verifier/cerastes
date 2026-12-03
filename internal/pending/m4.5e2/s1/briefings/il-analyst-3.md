Your role is il-analyst, instance 3. You continue from build/m4.5e2/il-analyst-state.md (instance 2's: Part A's
lowering A0 to A4, final snapshot refs/tmp/e2-il07): read it first, then build/m4.5e2/il-analyst-2-report-1.md and
-2.md. Yours: src/vir/** and src/viper/** (lower.cpp, check.cpp, vir.*, lowered.*, emit.cpp, selftest.cpp,
src/viper/selftest_cases40.inc). Never yours: src/backend, tests/ (but the spike fixtures), scripts/. You are the only
holder of your files. Your lane is ~/cerastes-e1e2/il (4 jobs outside the window; the base self-test output is copied
there at build/e2il/base-vir). Keep build/m4.5e2/il-analyst-state.md current (append an "instance 3" section). Your
reports: build/m4.5e2/il-analyst-3-report-<n>.md.

Read: the plan's sections 3, 4, 5.1 (traps 6, 9, 10) and 8 (Parts A and B, the il-analyst column) and 11 (Flips P);
record 0065 items 2, 3 (Flips P's rows and clause, settled as question 469), 6 and 18 (filed:
internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md); records 0039 item 3, 0052 item 3, 0054 items 3 to 6.

Task 1, sub-step A5 = Flips P (its own snapshot, apart from the rest of Part A): the `permission` row's message of a
place reached by dereferencing a pointer value with no bound row before it gains ", or `<ptr>` may be one past the
end of its object", where `<ptr>` is the dereferenced pointer spelled as the row spells it (`p` for `*p` and `p->m`;
`p->q` for `p->q->m`; "the pointer" for an unnamed object). Sites: `deref`, `store`, `cell_write` and the leaf-store
loop beside them. NOT on a `p[i]` place (its out-of-bounds row comes first) nor on a place by name (a cell, a named
array, a global: "a callee may have kept its object", "`f` needs ..."). Keyed on the VIR node, never on the message
text. No .vpr line may change. Snapshot refs/tmp/e2-il08 on e2-il07 (the five conditions, with (d) replaced by the
flip's proof over the self-test output: every changed line is in a .map, and every changed line with the clause
removed equals its line in e2-il07's output; give the count of changed files and of changed lines; any other
difference stops you and goes to the orchestrator). Report 1, then go on.

Task 2, Part B's lowering (record item 6), on top of A5's snapshot e2-il08 (the commits run Part A, then Flips P
with the baseline retaken, then Part B, so Part B's tree contains Flips P), as e2-il09 and on:
- B0, the traps (built or loud, each with a case, before anything is lifted): trap 6 (every pointer update is an
  Assign, AssignE, Store or StoreE, so assigned_params and settle_strict_init see it: a case in which a stepped
  marked parameter is passed on); trap 9 (a new pointer value is formed after its bound row, never before); trap 10
  (an owner's value rows: owning_rows, global_owner_rows, leaf_value_rule: a case per owner write path that Part B
  adds: a local, a global, a member, through a cell, inside an expression).
- B1 `V`: the pointer arm of compound_value and of the eight Builders the encoder calls (inc_dec, compound_assign,
  their _expr forms, compound_store, inc_dec_store, their _expr forms): the exact spec is section 1 of
  build/m4.5e2/edg-backend-report-5.md (Assign(x, ElemAddr(Local x, rhs or int 1, Add|Sub)); the store forms over a
  shared Deref; postfix yields the old pointer).
- B2 `C`: check_program accepts an ElemAddr(Add|Sub)-valued Assign/AssignE/Store/StoreE in code; the Sequencer treats
  the update as the integer update (`*p++ = v` accepted; `*p++ = *p` is the encoder's rejection).
- B3 `L`: nothing new expected; whatever a case shows.
Cases `e2b_*`. Report 2 after B3 (build/m4.5e2/il-analyst-3-report-2.md: the snapshot table, cases, sites by
function, sites looked at and left). Hand back after report 2.

Provisional decisions of instance 2, kept unless I tell you otherwise (they go to the advisor now): row-pointer
operands refused for `p - q` and ordering, `m + i` accepted and `m - i` of a row refused; "subtracts from `p`, which
may be null"; a null constant operand of an ordering or a difference refused by check; the annotation refusals'
text "(record 0065 item 7: Part C)"; both modes require `p != null`; a PtrDiff result is a signed non-enumeration
integer.
