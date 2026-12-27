# Survey for MA A1: building the builtins from existing VIR

Main checkout, `7992343d2d`, with the EDG sources vendored there (the pin before the move). Nothing was built or run.
Paths: `E` = `/home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp`; `V`, `C`, `L` = `vir.h`, `check.cpp`, `lower.cpp` in `/home/matt/Documents/cerastes/cerastes/src/vir/`; `LV` = `/home/matt/Documents/cerastes/cerastes/scripts/lint_viper.py`.

**Verdict**
- **(a)** Can be built today, if `c` must be a constant.
- **(b)** Cannot be built as designed. `check_program` refuses an application of a pure function in code, and so does the lint.
- **(c)** Can be built today from `Cond`, `Comma` and `StoreE`, with no temporary, if arguments with side effects are refused.

## 1. Synthesized pure functions

- **Representation** [read]: `Function::pure` and `pure_body` (V:1290-1295), with `requires_`, `ensures_`, `decreases_`. The body is written over `Formal`s and has no statement `body`.
- **Created from IL** [read]: `pure_reading_` (E:12565, 15660) makes `function_of` set `f->pure` (E:10348).
- **Precedent without an IL body** [read]: yes, `direct_form` (E:17689-17706). It calls `prog_.add_function(name, type, l, l)`, sets `pure = true`, adds parameters, assigns `pure_body`, and caches the result in `direct_forms_`. Every position is the use site.
- **Applied** [read]: `b_.apply(f, args, text, loc)` (vir.cpp:1115).
- **Blocker 1, the checker** [read]: `apply` (C:13830-13843) accepts only a `check`, an invariant, a contract, a pure body or a getter measure. Its error says "a guard and code never". The self-test pins the loop-condition refusal for a getter (`selftest_cases49.inc:679`).
- **Blocker 2, the lint** [read]: `lint_pf_applications` (LV:20416) refuses `pf_` on any line that is not `requires`, `ensures`, `invariant` or `assert`. So `v := pf_ctz(x)` fails. Record 0067 item 1 lists "`pf_` function shapes" as a G rule.
- **Lowering** [read]: it would mostly work. In code `apply_node` falls to `apply_check` (L:38204-38210). A value `requires` becomes a `precondition` row, but `apply_who()` words it "this `check` calls …" (L:38013-38018).
- **Emission** [read]: `pure_function` (L:38767) and `function` (emit.cpp:597) print a Viper `function` with body, `ensures` and `decreases`. A `__wf` method follows (L:1015-1022).
- **Is the `ensures` proved?** Yes, by Silicon from the body. The row is `postcondition.violated` at `pure_body->loc`, else `f.loc`, with a note at the clause (L:38790, 38837-38842) [read]. A prover miss would therefore reach the user as `postcondition` at their own line [inferred].
- **What `check.cpp` demands** [read]:
  - `f.loc` is known (C:6189); `end_loc` only with a statement body (C:6193).
  - The body's type equals the result type, which is an integer, bool or sequence (C:6238-6249).
  - The body holds no `Old`, atom, quantifier, write or call (`pure_body_rules`, C:14511).
  - `Cond`, `Rem`, `Div`, comparisons and 128-bit constants are allowed. Constants are decimal strings (`literal_fits`, C:6404).
  - Names need not be unique: the Viper name is `pf_<name>__<id>` (L:71-99).
- **Order and neutrality** [read]:
  - Functions print in creation order; nothing is emitted unconditionally.
  - Ids are the index (vir.cpp:875), so a synthesized function shifts later names only in programs that use the builtin.
  - A program with any `pf_` function also prints an empty `decreases` on every prelude function (emit.cpp:697-698).

## 2. The prelude alternative

- **Mechanism** [read]: `use(name)` (L:3726) fills `prelude_used`. `prelude_closure` and `prelude_text` print only those functions. `Shl`, `Shr`, `Div`, `Rem` and the bitwise operators lower to prelude calls.
- **Precedents** [read]: `c_pow2` is a 128-deep conditional chain (prelude.cpp:16). The bit functions carry one range `ensures`, proved by Silicon.

What a new operator (`UnaryOp::Ctz`, …) touches:

| Place | Change |
|---|---|
| `vir.h:402`, `vir.cpp:1033` | enumerators; `Builder::unary` gives the operand's type, but these return `int` |
| C:9980 | typing ("unary arithmetic changes the type") |
| C:108-123 | the arm that evaluates closed expressions |
| L:18996 | one case, with its own obligation, category and message |
| `prelude.cpp` | the text |
| LV:19499, 899, 25906 | the closed name list, the unmapped-`ensures` exemption, the operator regex |
| `selftest*.inc`, `encoding.md` | cases and text |

**Comparison**
- The prelude form already works in statements, contracts, invariants, prologues, `same_pure_expr` and `reads_heap`.
- `Apply` fails or is pessimistic in each of those: `reads_heap` is true for it (vir.cpp:2488), and `closed_expr` makes it an internal error in a prologue (L:36012).
- I judge the prelude form cheaper and safer.
- Both forms break `ma.md`'s lane rule 1: no change to `vir.h`, `lower.cpp` or `check.cpp` before A3's spike.

**Two forms that need no VIR change** [inferred]
- **An inline `Cond` chain** over an effect-free argument. The text grows with each use.
- **A synthesized `vir::Function` that is called**, as `heap_view` does (E:38144-38176). The chain stands in its `ensures`, or in a verified body. Its cost: calls are fixed points, so `a[ctz(x)] + b[ctz(y)]` can draw `unsequenced_calls` (record 0021).

## 3. Precondition checks at an expression

- **No builder form exists** for "check this here with category C and message M" [read: the `Kind` list, V:505-711]. Rows come from lowering specific nodes through `obl(full, guard, …, meta(category, loc, text))` (L:3735):
  - `shift` L:19254; `division-by-zero` L:19230; `conversion` L:19347; `overflow` L:19213.
  - `ReportAt` only moves a position.
- **Best category: `precondition`** ("a call may not satisfy a `requires` of the callee", at the call). A `Call` with a `requires` gives it today: "the precondition of `X` may not hold" (L:21310), with a note at the clause. For a builtin that note can only point at the use site.
- **Cost of a new category** [read]:
  - `DRIVER_CATEGORIES` (run_tests.py:452).
  - The pinned set and the count of 23 (test_run_tests.py:14366, 14397), and a second list at 3152.
  - The tables in `tests/README.md` (from 493) and record 0011 item 10 (line 600).
  - A `== <category>` section with a must-fail example (check_doc_examples.py:1276-1292).
  - `MAP_CATEGORIES` in the lint follows by itself (LV:554). I found no closed list in `src/driver`.

## 4. A store inside an expression

- **Nodes** [read]: `StoreE` (V:576) through `b_.store_expr(addr, value, loc)` (vir.cpp:2291), `AssignE` (2251), `Comma` (2323). `assignment_value` (E:45724) builds them.
- **The `*p = v` path** [read]: `assign_target` sets the address to `expr(pointer operand)`. So `b_.store_expr(expr(ops[3]), v, l)` gives the same null, permission and initialization rules. Also set `cx_.assign_positions[r] = e->position`, or a sequencing report falls back to the statement.
- **Trap: old values.** In the usual `__builtin_add_overflow(sum, x, &sum)`, a flag computed after the store reads the new `sum`. A shape that avoids this without a temporary:

```
Cond(fits(a op b),
     Comma(StoreE(p, Convert(R, exact)), false),
     Comma(StoreE(p, wrap(exact)),       true))
```

- **Why it works:**
  - Effects in arms are allowed (`branch_cond`, L:22283) [read].
  - `wrap` is `BitAnd(exact, 2^N-1)`, which lowers to Viper's `% 2^N` with no obligation (`mask_rewrite`, from L:599) [read]. A signed result then subtracts `2^N` when needed.
- **Trap: sequencing.** Call arguments are unsequenced, but `Cond` and `Comma` count as sequenced (V:1595-1613). So `add_overflow(i++, 1, &a[i])`, undefined in C, would be accepted silently.
  - Refuse any argument with `first_effect(ops[i]) != nullptr` (E:47189).
  - The same trap applies to dropping `c` in `__builtin_expect(x, x = 1)`.
  - A node with an effect also cannot be encoded twice (E:23250) or be reachable twice (C:11550).
- **Argument encoding in `call_arguments`** [read]: `allow_enum_conversion(ops[i])`, then `expr(ops[i])` (E:31850, 31913).

## 5. `heap_call` and the gates of `call`

Gates in order [read]:

| Line | Gate |
|---|---|
| 31566 | sequence callee |
| 31571 | function pointer |
| 31577 | no named callee |
| 31584 | `const_depth > 0` |
| 31603 | library file |
| 31607-31673 | specification functions |
| 31674-31703 | permission atoms |
| 31704 | any other call in a contract or annotation, refused at 31714 |
| 31717 | lemma |
| 31724 | specification routine in code |
| 31729 | heap |

- **`heap_call`** (E:38996) receives `(e, callee, shape, ops)`, with `ops[0]` the routine. It returns an `Expr*`, or null after a report.
- **The hook** goes between 31728 and 31729, given `(e, callee, ops)`. Null already means "rejected", so return `std::optional<const Expr*>`, or test a table first as `heap_shape_of` does.

What an early return skips:

| Skipped step | Right for a builtin? |
|---|---|
| `callee_for_call` | yes |
| instance and struct-result tests (31738, 31742) | yes |
| `edges_`, `atom_edges_` (31751-31760) | yes, no contract and no recursion |
| argument count (31769) | **do it yourself** |
| `allow_enum_conversion` (31850) | **do it yourself** |
| literal and read-only registration | yes, integer arguments; for the pointer, refuse a `const` pointee |
| strict-init, strict-owner | yes |
| result type (31988) | **do it yourself**: `case eok_call: return call(e)` (E:35717) has no `finish` |

Inserted unfolds still work: `list_derefs` walks the VIR and handles `StoreE`'s address [read].

## 6. Types

- **`__builtin_expect`** is `long (long,long)` in the clang configuration (builtin_defs.h:58699) [read].
  - P22 shows `eok_cast[long](eok_not[int](…))`; C++ wraps the call in `eok_bool_cast` (il-inventory.md:1630, 1637).
  - Returning the first argument's VIR (type `long`) is enough; the caller's `as_bool` makes the truth value.
  - An `unsigned long` argument draws a `conversion` row.
- **`__builtin_add_overflow`** is `__edg_bool_type__ (...)` (builtin_defs.h:59832) [read].
  - EDG casts ellipsis arguments to their promoted type (exprutil.c:11576) [read]. I did not trace whether this builtin is exempt, so take types from `ops[i]->type`, never from the written operand.
  - The promotion does not change the mathematical result.
- **Mapping** [read]: `vtype` (E:6322) and `value_type` give a `VType`; bounds are `vir::dec::range_of(*int_type)`. 128-bit is `IntType{bits = 128}`, up to the limit in `vtype`.
- **Exact type:** `__int128` holds every 64-bit case except unsigned × unsigned multiplication, which needs `unsigned __int128`. Refuse 128-bit operands or results.
- **Signed parameters:** `ffs` takes a signed argument (`int (int)`, 59122). Do not convert it to unsigned: that draws `conversion` for negatives.

## 7. Constant folding

- **What EDG folds** [read]: the bit counts and `bswap16/32/64` with constant arguments (folding.c:11694, 11961). The call is kept as `constant.expr` only when constant expressions are being recorded (expr.c, `fold_gnu_call_if_possible`).
- **`__builtin_expect(1, 1)`** is probably not folded at top level (interpret.c, the `bfk_expect` comment) [inferred]. An overflow call that stores to a local is not foldable [inferred].
- **Today** [read]: `constant_value` raises `const_depth` and encodes the original (E:18407). `call` then refuses at 31584, so nothing is taken silently. `lit_reject_builtin_strlen.c` pins that for `strlen`.
- **The hole:** a constant with neither `expr` nor `orig_type` is trusted as a literal (E, end of `constant_value`). A spike should confirm that every folded builtin keeps `expr`.
- **EDG folds `ctz(0)` and `clz(0)` to the width** (folding.c, bit-count loop) [read]. Never use EDG's value.
- **What the branch must do:** run before 31584, encode the arguments, compute the value itself when they are `Const`, and refuse 0 for `ctz` and `clz`. An `Apply` here would hit the prologue error of item 2.
- **Static assertions** that call a builtin are skipped without a word (record 0024 item 3; E:18774).

## 8. Everything else

- **Self-test:** the pin above, plus new cases.
- **Lint:** I found no rule on body depth. `%` and `\` need power-of-two literals (`lint_remainders`), which masks satisfy.
- **`viper_mutate.py`:** no prelude or `pf_` name in it, so nothing to change [read].
- **`encoding.md`:** section 8, "The encoder" (line 1827), as an "as built" subsection; section 4 for a prelude function.
- **CMake:** the explicit source list in `src/backend/CMakeLists.txt`, lines 34-37.
- **`format.sh`** reads `git ls-files`, so an untracked `builtins.cpp` is silently not formatted.
- **`Encoder`** is one class with private state in an anonymous namespace (E:52, 208, 227). No second file reaches into it, and a `friend` from another file is impossible.
- **Smallest interface:** `builtins.cpp` works on VIR only.
  - `vir::Builder` holds only a `Program&` (V:2274), so it can make its own.
  - The encoder keeps a hook of about 40 lines: gates, `expr()`, `finish()`.

```cpp
const BuiltinShape* builtin_shape_of(a_routine_ptr);
const vir::Expr* build_builtin(vir::Program&, const BuiltinShape&, const std::vector<const vir::Expr*>& args,
                               const vir::Type& result, const vir::SrcLoc&, std::string* refusal);
```

## Surprises and silent traps

1. `Apply` in code is refused by the checker and by a G rule of the lint.
2. `Comma` and `Cond` hide unsequenced arguments; refuse effects.
3. A flag computed after the store reads the new value when the target is also an operand.
4. EDG folds `ctz(0)` and `clz(0)` to the width.
5. The `const_depth` gate stands before the proposed hook.
6. Contracts refuse the call at 31714, so `ensures(r == __builtin_ctz(x))` stays impossible with this hook.
7. No type check follows `call`.
8. **Corpus flips:** `reject_builtin_expect.c`, and `reject_assert_shape_callee.c` (not limited to macOS), which would probably verify [inferred]. The three macOS shape tests probably keep their tag through `__assert_rtn` [inferred].
9. Record 0015 item 6 says any other use of `__builtin_expect` is rejected. A1 amends it, as well as 0046 item 10.
10. The exact 128-bit `+` draws an `overflow` row. It should always prove, but a prover miss would read as the user's error.
