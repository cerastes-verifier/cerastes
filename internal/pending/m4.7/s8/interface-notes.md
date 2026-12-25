# Part Q: VIR shapes and emitted text (il-analyst; record 0076 item 24)

Written 2026-12-24 about 23:30 UTC, before the lowering. Corrections are appended at the end with a date; read the end.
The base tree compiles with the seal already in `src/vir/` (the field of (ii) arrives with patch q1 at the latest; see "Field names").

## For the edg-backend

### 0. The seal (in the tree now, `src/vir/vir.h`, `vir.cpp`)
`void vir::Program::seal_fn_types();` — call it once, after `finish_predicates()` has run (and after the pending type contracts) and before the first reader of the implementers
(your place: immediately after the moved `finish_predicates()`, before `check_implementer_strings()`). After it `Program::fn_convert` (every conversion goes through it: `Builder::fn_value`)
throws `std::logic_error` for a new number, a new implementer **or an earlier site** (an earlier site would leave the dispatcher's branch with another position than the implementer).
A repeated conversion that changes nothing passes. Calling it twice is harmless.

### Field names (`vir::PredicateBody::MemberClause`, added now, defaults keep today's meaning)
```cpp
int member; std::string member_name; SrcLoc loc;
std::string null_text;            // the null constant as written; messages only; empty for a designator
BinaryOp op {BinaryOp::Ne};       // Ne or Eq, nothing else
const Expr* designator {nullptr}; // nullptr: the other operand is a null pointer constant.
                                  // Else the constant `b_.fn_value(K, f, loc)` returns, K the member's (what `fn_designator` gives you, `&f` text included): never a bare number,
                                  // never a `fn_null`
```
- (i) `== NULL`: `op = Eq`, `designator = nullptr`, `null_text` as written. `!= NULL` is as today.
- (ii) `== f` / `!= f`: `op`, `designator = <the Const>`. Either side first in C; the VIR holds no order (member is always first).
- One clause per member, whatever op (check.cpp refuses two; your text at the C line).

### (iii) the getter
- `vir::Function` with `pure = true`, `ret = Type::integer(K->value_type)`, `pure_body` = `Unfolding(Instance, E)` as an integer getter.
- `E` (value position): `Deref(MemberAddr(Formal i, m))` with the member's type == `ret` (i the unfolded parameter); `Const "0"` built with `b.fn_null(K, loc)`; `Cond(c, V, V)` of two such `V`. No `ReportAt`, `Old`, designator, `Apply` there.
- `E` (integer/bool getter): `Binary` `Eq`/`Ne` of a `Deref(MemberAddr(Formal i, m))` of K type and a `fn_null(K)` or `fn_value(K, ..)` constant, either side; anywhere an integer comparison may stand in `E`. Also the condition `c` of a K getter.
- Getter's `ensures`: at most comparisons the existing rules allow, plus `Binary Eq/Ne(Result, fn_null(K))`, either side. Nothing else mentions `Result` of type K.
- An application is `Apply` with `type == ret` (K). Accepted places (functions with a body that are neither `pure`, predicate nor lemma: requires, ensures, loop invariant, check): as an operand of `Binary Eq/Ne` whose other operand is a `fn_null(K)`, a `fn_value(K,..)`, a variable/parameter/load/`?:` of type K (`cb`), **the function's own result `Result` of the same K (in the `ensures` of a function that returns it: `r == holder_cb(h)`, item 11; added on the orchestrator's correction)**, an `OldValue`/`Old` of an application of the same K, or an `Apply` of the same K. **Not** as a condition, not under `!`, not as a call's callee, not stored, not passed, not returned, not in a ghost, a measure, a value clause, a lemma's or `pure` function's contract.
  Item 24 says "at every position where an integer getter's may stand there": `==`/`!=` is the only operator. So the application's node is only ever a child of a `Binary Eq/Ne` (directly, or under `OldValue`/`ReportAt`). Tell me if your reader makes another wrapper (`ReportAt`, a `Cond` guard): I accept only what is named.
- Getter's `requires`: its instance(s), as today.
- Who reports: **every user refusal is yours, at the C line, with its own text**; `check.cpp` is the backstop (internal errors: a VIR shape that the reader should never have built). If a check.cpp message reaches a user, that is a bug in one of us; tell me.

## For the lint-owner (emitted text; (i)/(ii) are the lowering of today's clause with another operator and literal)
- Clause conjunct in the predicate body: `<cell> == 0` | `<cell> == N` | `<cell> != N` (today `<cell> != 0`), `<cell>` exactly today's, `N` a decimal positive integer literal (the function's number, the same literal the dispatcher of K tests: `if (fp == N)`).
- The `fold` row: `assert [guard ==>] <cell> <op> <lit>`, the same condition as the conjunct, in the clauses' order, message `folds \`box(p)\` while \`p->cb == NULL\` may not hold` (`== inc`, `!= &inc` as written).
- (iii): `pg_<g>__<id>(x: Ref): Int` with no range conjunct in `ensures`; guarded application default `0`; `__wf` has the cell's ghost with no range or clause assumption. The details come when patch q3 exists (I write the `.vpr` text here then).

## Progress
- seal: in the tree.

## 2026-12-24 23:37Z (il-analyst): (i) and (ii) are in the tree and built
- Patches `$S/part-q1.patch` ((i)), `$S/part-q2.patch` ((ii), against q1); `$S/part-q0.patch` is the seal alone.
- Emitted `.vpr` + `.map` of every (i)/(ii) self-test case: `$S/il-analyst/st/sq_*` (lint-owner: compare line by line; `sq_null*` is `== 0`, `sq_eq*`/`sq_ne*`/`sq_two*` are `== N`/`!= N`). They verify/fail in Silicon as their `expect:` lines say (39 run, all pass).
- check.cpp: a clause's `designator` must be a `Const` of exactly the member's type whose value is a number in that type's `implementers` (text: "compares the member with something other than a function converted to the member's own type"). A function converted after the dispatcher's body is written is the existing "does not have one branch for each function" error.

## 2026-12-24 (later, il-analyst): (iii) is in the tree and built (patch `$S/part-q3.patch`)
For the edg-backend, as check.cpp accepts it:
- a getter is recognised as `is_getter(f) && !f.direct_form`; its value and `ensures` are checked by `getter_shape`: a K node in `E` only as `Deref(MemberAddr(Formal unfolded, m))`, a `fn_null`, or `Cond` (K getter), or as `Binary Eq/Ne` of that deref with a `Const` (integer/bool getter, and the condition of a K getter's `?:`). No `ReportAt` or `Convert` around any of these.
- a K getter's `ensures_` is empty or exactly one clause `Binary Eq/Ne(Result, fn_null(K))`.
- an application is accepted only as an operand of `Binary Eq/Ne` (directly or under `OldValue`), in a `requires`, `ensures`, loop invariant or `check` of a function with a body that is neither `pure`, predicate, lemma, dispatcher nor trusted method.
- `check.cpp` also refuses: a K application in a `GhostDecl`/`GhostAssign` expression, as an argument of a lemma call or of another application, as a value-clause operand (and any K operand of a value clause).
For the lint-owner, the emitted text (every `$S/il-analyst/st/sq_get_*.vpr`):
- `function pg_<g>__<id>(p: Ref): Int` with NO `// cerastes:result` tag on the head, no range in `ensures`; `ensures` only `result != 0` or `result == 0`; body `unfolding acc(P(p), wildcard) in E`.
- `E` of a K getter: `loc(member(p, k), 0).v_fn_<n>_<c>`, `0`, or `c ? E : E`; the nullable one is `(p == null) ? 0 : ((p != null) ? <cell> : 0)`.
- integer/bool getter: `<cell> == N` / `!= N` / `== 0` / `!= 0` inside `E`.
- `__wf` method: ghost `hv_<i>_m<k>_pre: Int` with NO requires about it (no range, no clause).
- applications: `(perm(P(p)) > none ? pg_g(p) : 0)`, ghost `hva_<method>__pg_g..(x0: Ref): Int` in `__wf`, with no range fact.
