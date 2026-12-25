**Verdict:** two findings need a change to §3 item 2 before code: a jump past a declaration, and an exit before one. Four of the plan's "known" flips look wrong. "Verified" means read in the code. I ran nothing.

## BLOCKING

**1. A `goto` past a `const` array or structure local skips the freeze, so the object stays at `write`.** Verified by reading; not run.

```c
int f(int n)
{
  if (n > 0) { goto in; }
  const int a[2] = {1, 2};
  return a[0];
in:;
  int *p = (int *)a;
  p[0] = 3;          /* writes a const object: undefined */
  return p[0];
}
```

- `goto_problems` refuses a skipped `Decl` only when `c->expr != nullptr` (W/src/vir/check.cpp:14462-14465).
- An array or structure is always declared with a null expression, its initializer being separate stores (W/src/backend/encode.cpp, `declaration()`, `b_.decl(var, nullptr, ...)`).
- The front end's #546 is suppressed on the belief that cerastes refuses every such jump (W/src/driver/verify_main.cpp:586-596).
- Cells are allocated at block entry (W/src/vir/lower.cpp, `stmt()`, `Block`), so on the `goto` path `a` holds `write`.
- The exit does not catch it. An array's rows are `acc(..., write/2)`, which pass when more is held, and liveness is `write`.
- A structure's scalar leaves are caught by the exact `==` at the exit, but not if the path ends in `exit(1)`.
- Not affected: scalars (their `Decl` has the expression) and `switch` (encode.cpp:47555-47563 tests the IL initializer).

*Fix:* `goto_problems` also refuses a skipped `Decl` whose variable is `frozen`. Pin it in both modes, and name it in item 2, `frozen_rules` and T-P. T-P's expected answer, "a jump as for today's cells", is the wrong one.

**2. An exit before the declaration fails falsely.** Verified by reading.

```c
int f(int n)
{
  if (n < 0) { return -1; }   /* c is allocated, not frozen: perm == write */
  const int c = 5;
  return get(&c);             /* get: reads(*p), given back */
}
```

- `ret` and `leave_to` emit `scope_end` for every cell of every open block, declared yet or not (lower.cpp:23986 on, 23595-23608).
- Item 2's exit is `perm == write / 2` exactly, so `return -1` reports `lifetime`.
- This is an ordinary program and it verifies today. The test corpus barely has the shape (`const_pointer.c` has no early exit), so T-L will not show it.

*Fix:* the lowering uses the const share only for locals whose `freezes` statement it has already lowered in that block, and `write` otherwise, in `scope_exit` and `ap_perm`. Backward gotos are already refused (encode.cpp:46609), so with fix 1 text order is path order. Add a positive with `return`, `break` and `goto out` before the declaration.

## SHOULD-FIX

**3. A local `const` table of function pointers is accepted today at `write`, and Part L does not list it.**
- `const_array_gate` returns `ok` for `fn_table` at `ConstSite::Local` (encode.cpp:950-1021).
- §2's row L says "integers or characters", and Audit C's list counts "`const` tables of function pointers" as already below `write`. That holds only for static ones.
- If it is not frozen, Commit 2's `K *const *` to `K **` verifies this: `unop const t[2] = {inc, dec}; unop *q = (unop *)t; q[0] = dec;`
- Item 2's default deny would save soundness, but it would newly refuse a form accepted today, which is a stop rule. I found no test with a local one.

*Fix:* add the form to Part L, T-I and Audit C's list.

**4. Item 2's test, "declared type is `const`", misses `constexpr`.** The encoder's own predicates add `|| v->is_constexpr` (encode.cpp:19362-19377), while the structure gate at 42325 tests only `TQ_CONST`. Whether EDG sets `TQ_CONST` on a C23 `constexpr` object I only suspect it may not.

*Fix:* define "frozen" by `is_const_object` / `is_const_array_object`, with a C23 `constexpr` twin.

**5. Flips I think are wrong.**

| Pin | Plan | What I expect |
|---|---|---|
| `reject_contract_qualifier_cond.c` | `permission @ L15` | Still refused at L9 |
| `reject_contract_qualifier_cond_cell.c` | `permission @ L18` | Still refused at L10 |
| `ptr_spec_reject_diff_qualifiers.c` | `verified` | `pointer-comparison @ L11`, perhaps also `lifetime @ L16` |
| `const_array_reject_cast_away_c.c`, `const_array_reject_const_cast.cpp` | `verified` | Still refused at L12, unless a site the plan does not name changes |

- **The two `cond` pins:** `TrustedPointerEq` runs on every bodiless contract (check.cpp:6032). `role()` of a `?:` falls to `input()`, which needs a `clean` condition. `r != NULL` holds a result, and `*pp != NULL` reads an owned cell. So the operand is `Unknown`: "an operand of no accepted form".
- **The difference pin:** its contract has no `p <= r`. The existing twin `ptr_spec_diff_no_order.c` pins exactly that row, and its header records the caller's `lifetime` for the result form.
- **The two `K` pins:** `ro_site_key` peels only compiler-generated casts (encode.cpp:5563-5579, 44858-44868). A written cast leaves `K` unregistered, and `ro_address_site_ok` refuses it.

*Fix:* move these five to "survey", and name `ro_site_key` as a Part C site (initializer, assignment, call argument).

I agree with the other "known" flips, lines included: `_cast`, `_result`, `_const_cast`, `_static_cast` at L15; `_cast_cell`, `_pointer_pointer` at L18; `_cast_levels`, `_levels` at L17; `lit_reject_cast_away_const.c` at L12; the four `reject_owns_const_*`; and Part L's two. Each has one error, because the failing row ends the path.

**6. "The rejection corpus differs by the flips and by nothing else, raw texts compared" contradicts "each refusal's text gone or narrowed".**
- The contract refusal in `pointer_conversion` fires on any `tq != fq`, so `volatile` too, and its text speaks of `const`.
- A pin that stays refused by a later rule (finding 5) also changes its text.

*Fix:* allow a listed set of text changes, each with its pin.

**7. The initialization does not end in `declaration()`.**
- `declaration()` emits only the `Decl` and constant initializers. Dynamic ones are put in `cx_.pending` and emitted later by `init_statement` (encode.cpp:44688 on), through `struct_initializer` (44313), `array_initializer` or `initializer` (42681).
- §1 and §4 name only `declaration()`. S14 touches none of these.
- T-I's "a kind with none stays refused" also conflicts with item 2's "the declaration itself where there is none". `const int a[3];` passes the gate for a local, which has no initializer test there.

*Fix:* name the four functions as owned by edg-backend, and settle the no-initializer case.

**8. `lint_scope_exits` does not cover what Part L needs.** It skips every allocation without `member(` (W/scripts/lint_viper.py:11784 on), so it checks only arrays of aggregates. Exits of scalars and of integer arrays are not its rows.

*Fix:* `lint_freezes` owns both the freeze and the half exits for session 1's shapes. The mutation class "an exit at `write` after a freeze" must be killed there.

**9. Records missing from the "Amends" and reading lists.**
- 0065 item 7 has its own "Across qualifiers" rule, quoted by the pin in finding 5. Item 3 lifts it but does not list it as amended.
- 0045 item 13 is what the `inner` and `cell_inner` pins cite.
- 0037 item 12 (trusted pointer equality) decides which bodiless contracts across `const` are accepted at all.

*Fix:* add 0065 item 7 and 0045 item 13 to "Amends", and all three to §0's reading list.

## NOTE

**10. The freeze's `exhale` has no mapped row before it.** At the scope exits, a marked row or assert always precedes the `exhale`. I found no program that makes the freeze fail, since an aggregate's use in its own initializer is refused.

*Fix:* give it an `internal` check, as `alloc_cell` has, and say so in item 13.

**11. The collision claim holds.** No function S14 has edited is on S15's session 1 list. §1's second column is incomplete, though. By nearest function header, S14 has also edited:
- `lower.cpp`: `escapes_in_stmt` (about 5369), a hunk after `seq_node` (17934), `stmt_touches` (26584), `collect_global_uses` (32232).
- `check.cpp`: `application_graph` (14204).
- `encode.cpp`: `settle_predicate_loops` (42166-42173, just above `declaration()`).
- `selftest_cases101.inc`.

Fix 1's `goto_problems` (check.cpp:14414) is free of S14's hunks.

**12. The `encode_body` claim is right.** The signature's reader already collects the parameter variables' own qualifiers (`var_quals`, encode.cpp:7278-7285), so `Param::frozen` can be set there. Take it from `var_quals`, not from the parameter type alone, so that `void f(int); void f(const int x) {...}` freezes `x`.

**13. A trusted contract that mints permission** is newly writable across `const`: `requires(live(v)) ensures(r, r == v && owns(*r))`. The caller then holds more than `write`, which I expect to be a contradiction. The same contract over `int *v` has that problem today, so it is not new. Say so in the record, so that Audit C does not spend time on it.

## Attacks that found nothing

- **Sums.** A lend is `perm / (n + 1)` with `n >= 1` (lower.cpp:20132, 20238), so at most a quarter of a frozen cell leaves in one call. The callee's amount is a formal bounded only by `none < a < write`. A frozen half plus a literal's half (`L = 1`) reaches `write` only in a branch that equates two distinct objects, as 0075 item 11 (e) argues.
- **Regaining the half.** Scalar loop places use `perm` snapshots, and I saw no `write` literal on them. A loop before the declaration that carries an array at the half gets it back.
- **T-C.** `TrustedPointerEq` and `pure_compares` do not rely on `const`. `may_write_through` counts `owns` atoms, so it stays right once they are allowed over `const`.
- **Other `const` objects at Commit 2.** By their gates, `const` or `volatile` members, `const` compound literals, matrices, arrays of structures or pointers, typedef'd arrays and static scalars are still refused.
- **`free` and `owning` over `const`.** `free` asks for write permission, which a frozen local does not give. I expect the same of `owning`, but did not read its rows.

**Not examined, for time:** G1 to M beyond their text, references and lambdas in C++, and the "value kept" rows of the loop rule in detail.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/src/vir/vir.h
