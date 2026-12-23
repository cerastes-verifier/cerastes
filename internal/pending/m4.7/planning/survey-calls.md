<!-- The planning of M4.7 (2026-12-21). A read-only survey: how direct calls, the call graph and termination work today. Tree: cerastes `main` at `6e27aaf7`, the fork at `f60b5cabed`. Nothing was built or run. Kept as the agent wrote it, for the briefings (`.claude/plans/m4-7-function-pointers.md`, section 0). -->

# Direct-call handling in cerastes today (read-only survey for M4.7)

Abbreviations: `enc` = src/backend/encode.cpp, `low` = src/vir/lower.cpp, `chk` = src/vir/check.cpp, `inv` = internal/il-inventory.md. Nothing was built or run.

## 1. Reading a call

- **Dispatch:** `eok_call` goes to `call(e)` (enc:29531), defined at enc:25437.
- **Callee:** found by `direct_callee` (il_query.cpp:37), which returns the routine only if operand 0 is an `enk_routine`.
- **Call through a pointer:** rejected at enc:25446-25450 as `unsupported_expression`: "a call that does not name a function (through a pointer, or a member)". Arguments are not read first.
- **Order after that:**
  - spec, `pure` and predicate cases
  - heap routines (`heap_call`, enc:32420)
  - `callee_for_call` (enc:~32962)
  - argument count check, then arguments
- **Main:** `callee_for_call` rejects "a call of \"main\"" (enc:32968). `chk`:9680 is the backstop.
- **VIR node:** `Expr` with `Kind::Call` (vir.h:506). Fields:
  - `const Function* callee` (vir.h:724), a direct pointer
  - `args`, "already converted to the parameter types" (vir.h:725)
  - `type`, the return type
  - `str_args`, for string parameters
- **Program membership:** "The callee of a Call must be a function of this Program, added before the call is built" (vir.h:~1340). Enforced in `chk`:9659.
- **VIR types:** `Type::Kind` is Void, Bool, Int, Ptr, Struct, Array, Seq (vir.h:89-100). There is no function type.

## 2. Where function pointers are refused

**The type.** There is no dedicated check in `vtype` (enc:6177). A `tk_routine` pointee fails through `vtype_object` (enc:634) and gets " (a pointer to a type other than bool, an integer, an enumeration or a verified struct)" (enc:6351).

| Position | Path | Tag |
|---|---|---|
| Parameter, result | `check_signature` → `routine_vtype` (enc:6119) → `signature_vtype` (enc:647); result read at enc:7128 | `unsupported_type` |
| Local | `vtype_object`, enc:~35226 | `unsupported_type` |
| Global | `global_vtype` (enc:778), called at enc:16739 | `unsupported_type` |
| Field | enc:43779, "a pointer-to-function member (…; function pointers come with M4.7, decision 0043 item 2)" | `unsupported_declaration` (per the test reject_struct_function_pointer_member.c) |
| Markers on one | enc:7635, 26162, 43607, 43657 ("M4.7") | `unsupported_annotation` (tests pin the parameter case) |
| Arithmetic on one | `pointer_pointee_ok`, enc:3053 | `unsupported_expression` |

**Trap:** a pointer to a function taking one `struct cerastes_seq_tag_ *` is a ghost *sequence*, not a function pointer (enc:5947-5986). `vtype` tests `seq_shape` first.

**A designator as a value**
- **Bare `f`:** `expr_node` has no `enk_routine` case. The default gives "an expression of kind …" (enc:19599-19602).
- **`&f`:** `address_of` gives "taking the address of anything but a local variable or a member of a struct" (enc:28104-28108). Contracts are refused earlier (enc:28050).
- **`&main`:** no special case. Decision 0041:317 says "M4.7 keeps `&main` rejected, so `program_start` stays reached once".
- **Folded address constant:** "a constant that is not an integer or a bool" (enc:15512). As a global's initial value: "the address of a function (M4.7)" (enc:17034). For a function-pointer global the type is refused first, so that text is not reached [inferred].
- **`int (*q)(int) = f;`:** only the type is reported. The local is skipped before its initializer is read.
- **`apply(f, 3)`:** `apply`'s signature is refused, `function_of` returns null (enc:10093), and the call is dropped without reading `f`.
- **Spec functions:** naming one in code, address included, is `spec_call_in_code` (annotation_checks.cpp:2903-2912).

**The `cerastes_forall` precedent**
- `forall_site_read` (enc:24108-24123) accepts exactly `enk_routine`, or `eok_address_of` over one `enk_routine`.
- Anything else is `forall_function`: "write `f` or `&f` for a `pure` function `f` (a lambda, a cast, a function pointer, `*f`, … are not read)" (enc:24129).
- `read_forall_function` (enc:23645) then checks the function.
- The IL keeps the designator as `enk_routine`, typed as the function pointer, with no conversion node (`inv`:4762, 8591-8592). This was probed through `cerastes_forall(...)`, which is variadic. An ordinary prototyped argument should be probed.
- C++ `cerastes::forall` instead yields a folded `ck_address`/`abk_routine` constant (`inv`:8604).

## 3. Termination

**Graph in the encoder**
- `edges_` (enc:487) gets caller → callee at enc:25620, only if `verified_body(callee) != nullptr`. Lemma calls do the same at enc:34040.
- `calls_reach` (enc:44734) is plain reachability, not SCCs.

**Graph in lowering**
- `calls_in_expr`/`calls_in_stmt` (vir.cpp:~3802, 3822) collect every Call node, dead code included.
- `strongly_connected` is Tarjan (vir.cpp:4075). `call_cycles` is at vir.cpp:4125.
- `compute_cycles` (low:~2551) builds the components.
- `check_cycles` (low:~2609) recomputes them from the emitted `Call` statements. A difference is an internal error.

**At a call (low:~19883)**
- If the callee has a body and a measure, the call statement carries a `termination.failed` map entry. Its category is `termination`, with a note at the callee's measure.
- If the callee is also in the caller's component, `explicit_termination` (low:20356) adds an assert of the lexicographic decrease. It is printed only when another call outside PRE(c) comes first (0021 item 4).
- Otherwise Silicon's own check at the call is the only one.
- Every method prints a `decreases` line, empty when there is no measure (0013 item 4).

**Cycle with no measure**
- This is a rejection, not a verification error: `missing_decreases`, from `require_measures_in_cycles` (enc:44897-44928).
- If one reaches lowering, it is an internal error (low:~19918).
- `settle_instance_measures` runs just before and may supply an implied instance measure (enc:44678, 44773).

**Bodiless callees (declared or library)**
- They get no encoder edge, no outgoing edges in lowering, and no termination check.
- They are emitted with `decreases _` (low:~33655; 0013 item 5).
- 0013 item 5 names the limit: a cycle through another unit "is not detected". It relies on "there are no function pointers". 0015:~104 makes the same assumption for `atexit`.

**Consequence [inferred]:** an indirect call lowered to a bodiless `decreases _` method would hide recursion through the pointer. The same graphs feed other analyses that would also miss callees:
- implicit atoms for `static` locals, which use reversed `edges_` (enc:19021)
- `held_blocks`, the literal and read-only holders (vir.cpp:~3954-4009)
- loop analyses using `calls_in_stmt` (low:4953, 5058, 5360, 30518, 31069, 31094, 32082)

## 4. No contract, or declared only

- **Rule (0011 item 5):** "The callee needs a body in a verified file, or a contract (at least one `requires` or `ensures`) on a visible declaration; otherwise the call is rejected (`call_without_contract`)". Code: enc:33008.
- **What counts as a contract:** `routine_has_contract` (enc:32834) also accepts a user-declared `noreturn` and an `owning` parameter. `decreases` alone does not count.
- **Body but no contract:** callable. Its contract is "parameters and result are in their types' ranges".
- **Bodiless with a contract:** trusted. `trusted_reason` is set at enc:10226-10236, for example "declared here, defined in another unit".
- **vlibc routines:** go through `lib_trust`.

## 5. Lowering a call

- **Methods:** each ordinary C function is one Viper method, made by `function()` (low:33416) and named by `method_name` (low:67). A function with a contract or measure also gets `<name>__wf` from `wf_method` (low:35899). `pure` functions become Viper functions. Predicates become Viper predicates.
- **`call()` (low:19624-~20303), in order:**
  1. Lower the arguments; compute PRE(c); build `cenv`, the callee's formals bound to argument values.
  2. `struct_pointer_rows` (low:19535): well-formedness of structure pointers passed.
  3. `held_group_call_rows` (low:18028).
  4. `call_atoms` (low:18075): permission rows, separation, and the ghost amounts lent.
  5. `block_call_rows` (low:11235): free and ownership rows.
  6. `instance_call_rows` (low:10709): predicate instances.
  7. `ptr_use`: lifetime of each pointer argument.
  8. One `precondition` assert per `requires` clause, with a note at the clause.
  9. `CallItem`: user arguments, then ghost lengths, then ghost amounts. Silicon's own precondition check is mapped as `internal`.
  10. Termination (section 3).
  11. Result temporaries, `result_splits`, `given_result_splits` (low:22578), `held_updates`.
  12. `register_access`: sequencing against other memory accesses.
- **Emission:** the flush writes the call statement at low:~21342. `ensures` are not asserted by cerastes; Viper's call rule supplies them.
- **Leak rows:** I found them at exits and loop back edges (e.g. `predicate_leak_rows`, low:24069), not at calls.

**How much is keyed on `vir::Function`: essentially all of it.** `call()` starts with `const Function& callee {*e.callee}`. Every helper above takes a `Function` or its atoms, and `atoms_of`/`blocks_of` cache by `Function*` (low:8682, 8732). By line count, 94 of about 680 lines in `call()` mention the callee.

What the path reads is contract data: `params`, `ret`, `requires_`, `ensures_`, `decreases_`, `body`, `deallocates`, `c_name`, `loc`. So one synthesized bodiless `vir::Function` per contracted function type could reuse the path largely unchanged [inferred].

## 6. Methods that are not C functions

**`program_start`** (`program_start_method`, low:1906)
- Emitted when the unit has a global, a literal or entry arguments (`has_start`, low:13388).
- Built directly as an `LMethod` with no `vir::Function`: `trusted_reason`, `decreases_assumed`, and one `ensures` per row whose checks are category `internal`.
- Runs after all functions, `check_cycles` and `alloc_methods`.
- Called once, as the first statement of the entry's body (low:~33735). `lint_viper.py`:2895-2915 pins this.

**Others**
- **Typed heap views: the closest precedent.** `heap_view` (enc:31627) synthesizes a bodiless trusted `vir::Function` per (routine, pointee type, counted), cached in `heap_views_`. Calls to it use the ordinary path.
- `alloc_<t>` methods (low:1142), trusted and pinned by the lint.
- `__wf` methods.
- Lemma methods: spec-only routines, but with a verified body.
- Viper predicates `P_`/`PL_` and functions `pf_`/`pg_`. Some have no C source, such as list predicates and `pg_unf` getters.
- I found no "vlibc twin" Viper method. `scripts/vlibc_contracts.py` exists; I did not read it.

**Lint rule:** any bodyless method needs `// cerastes:trusted-contract <reason>` (lint_viper.py:17-19), and only such methods may carry `decreases _`.

## 7. diagnostics.def

**No message mentions function pointers, pointers to functions or indirect calls.** There is no `unsupported_call`. Function-pointer wording lives in arguments passed from encode.cpp. Messages that mention a call:

| Tag (line) | Message |
|---|---|
| `fold_argument_not_call` (20) | the argument of "cerastes::%s" must be a direct call of a predicate function |
| `fold_callee_not_predicate` (22) | function "%s" is called in "cerastes::%s" but is not marked [[cerastes::predicate]] |
| `spec_call_in_code` (46) | specification function "%s" cannot be called from ordinary code |
| `generic_lambda_in_annotation` (50) | a generic lambda (auto or template parameters) is not allowed in an annotation: its call operator is never checked |
| `contract_on_main` (152) | "main" cannot have "cerastes::requires": nothing calls it, so the precondition would be assumed and never checked (decision 0011 item 7) |
| `call_without_contract` (155) | the call to "%s" cannot be verified: the function has no body in a verified file and no contract ("cerastes::requires" or "cerastes::ensures") on a visible declaration |
| `call_in_annotation` (158) | a call to "%s" is not allowed in an annotation: only "cerastes::old" and "pure" functions can be called here%s |
| `unsequenced_calls` (222) | %s: C may call either of them first, and something this expression checks, or evaluates on one path only, depends on only one of them, so a call that does not return could keep it from being checked; write the calls as separate statements (decision 0021) |

Generic carriers used above: `unsupported_expression` (95), `unsupported_declaration` (101), `unsupported_type` (103), `unsupported_annotation` (107), `missing_decreases` (192), `forall_function` (318).

**Also relevant to the plan**
- 0006:68 says `requires`/`ensures` "are not allowed on function pointers, typedefs or lambdas". EDG enforces this for a function-pointer variable with `wrong_entity_for_attribute` (tests/annotations/negative/requires_on_function_pointer.cpp).
- 0006:403 leaves spec functions reached through a function pointer to M4.7.
- 0042 item 4 notes that a marker in a function-pointer typedef "reaches no function before M4.7".
