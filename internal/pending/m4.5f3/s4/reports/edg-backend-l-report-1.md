# edg-backend-l report 1 (M4.5f3 session 4, Part L, Task 1): the IL of lemmas and the reader's design

Written 2026-12-14. **No file under `src/`, `include/`, `tests/`, `scripts/` or `doc/` was touched; nothing was built; nothing of mine is running.**
Probes: `build/m4.5f3/s4/edg-backend-l/probes/` (the `.il` files are full `--il_display` dumps; `*.compact` the same without the noise lines; `owed/`, `pr/` the
refusal probes, C and C++ twins), helpers `il.sh`, `routine.sh`, `tab.sh` in `build/m4.5f3/s4/edg-backend-l/`. Binaries used: the tree's `build/cerastes-fe`
and `build/cerastes` (the baseline; `cerastes verify` was run on a dozen probes and rejects before Silicon: no `java`, no `z3`).
Marks: [R] read in code or output produced this session (file:line or the probe), [I] inferred.

## Outcome

- **Every shape the reader needs is in the IL as ordinary nodes; no fork change and no new IL field is needed.** [R: sections 1.1 to 1.6]. A lemma is a routine whose
  `source_corresp.attributes` carries one copy of the registered `cerastes::ghost` attribute (`routine_is_spec_only`); its body is an ordinary function body whose
  statements are **unmarked** (a lemma's local, its `if`, its calls of lemmas, are indistinguishable by mark from real code: the reader must key on the enclosing routine);
  a lemma call is a `stmk_expr` carrying the mark, whose expression is an ordinary `eok_call`.
- **Recommended reader (section 2):** keep a lemma **out of `is_spec_routine`** (it has a body that is encoded, unlike `pure`/`predicate`), read its body with a new,
  closed statement reader (`lemma_statement`, every expression in annotation mode, as Part G's `ghost_value`), read the call in `ghost_marked_statement`'s existing call
  branch with a new `lemma_call_statement`, and let **three nets** refuse every other use of a lemma: EDG's name rule (fork, 14 (iv)), a front-end net that is independent of
  the encoder (`check_ghost_references` extended: a spec-only routine named anywhere but as the callee of a read lemma call, also under a contract or `check`), and the encoder's
  default-deny (`reject_call_in_annotation`, a new third branch in `call()` for code mode). The plan's phrase "`is_spec_routine` without the exemption in contracts" is met
  without touching `is_spec_routine` (section 2.6; **needs the orchestrator's yes**, a deviation from the plan's letter, not from record 0074).
- **Two findings that change the owed list's wording** (section 1.7): (1) in C (C23 mode, the cerastes default) a call of a lemma defined **later** is not an error: EDG declares
  `int b()` implicitly (a warning), so there are two routines named `b`; the call reaches the implicit real one. The name-uniqueness rule (a lemma's name declared nowhere else) is therefore
  load-bearing in C, not only B5 hygiene. (2) `auto` locals cannot be told from `int` locals in the IL (no deduced marker): the owed "auto in locals" refusal cannot be built; harmless
  (the type is `int`): reported as a deviation.
- **Machine-shaped answers** for the briefing's list: prototype (section 1.7: EDG #3617/#3618/#3629 refuse all three spellings; the reader adds a second net), loop that holds a lemma
  call over an instance (VIR decides: `stmt_holds_fold`, section 2.7), `edges_` (section 2.5), sweep (section 2.8), placement of a lemma body's statements (section 2.9).
- **Questions to the orchestrator:** Q1 to Q5 in section 5.

## 1. The IL shapes (each with its evidence)

Programs: `probes/p1.c` (lemma over an integer with a `check`, called in a function), `p2.c` (a lemma with a `CERASTES_GHOST` local, `if`/`else`, `return;`), `p3.c` (over sequences),
`p4.c` (over a user predicate: `unfold`, a pointer local `m = n->next`, a self call with `CERASTES_DECREASES(nodes(n))`, `fold`; a second lemma calling the first twice; a call in a
function body and in a `while` body). C23 and C++20 give the same shapes except where stated.

### 1.1 The spec-only routine (the lemma)
- **Mark.** `routine.source_corresp.attributes` is a chain `requires -> ensures -> ghost` (the contract attributes first, in source order, then the fork's copy): the ghost node is
  `kind: registered`, `family: std`, `syntactic_location: prefix`, `name: "ghost"`, `namespace_name: "cerastes"`, `arguments:` an attribute-arg of `kind: empty` (`probes/p1.il:2590-2615`,
  routine record `p1.il:2745`). `routine_is_spec_only(r)` (EDG `il.h:877`) is the predicate; the walker prints it as `attr [[cerastes::ghost]] on routine @ L4:1` [R: `--cerastes_walk p1.c`,
  `p2.c`, `p4.c`].
- **Scope and body.** An ordinary function: `parent_scope` = the file scope (`sck_file`), `storage_class: sc_unspecified`, `declared_storage_class: sc_unspecified`, `defined: TRUE`, own memory region
  (`Intermediate language for memory region 2 (function "lem")`, `p1.il:14912`), a `sck_function` scope with `parameters` and `assoc_block` = the body's `stmk_block`; the contract attributes' arguments are
  scoped expressions (`local-expr-node-ref`, `expr_node_refs`) of that region exactly as for a real function. The function type is `void (int)` and carries no ghost mark of its own.
- **Contract.** `CERASTES_REQUIRES/ENSURES/DECREASES` are the same `registered` attributes on the routine (`syntactic_location: post func`), `check_routine_level` and `check_attribute` see them as for any
  routine [R: `p1.il`, the walker's `attr [[cerastes::requires]] on routine` lines of `p4.c`].
- **Marks inside the body.** None except on a `CERASTES_GHOST` local (a copy on the variable, `p2.compact`: `variable y ... attributes: file-scope attribute@...`), which Part G's `ghost_variables` already collects;
  the lemma's plain locals have `attributes: NULL` and only `enclosing_routine` (the lemma) tells them from a real function's [R: `p3.compact` variables `n`, `c`: `attributes: NULL`].
- **Implicit end.** The compiler's `return` at the end of a `void` body is `stmk_return`, `compiler_generated: TRUE`, `expr: NULL` (`p1.il`, region 2); an explicit `return;` is `stmk_return`, `expr: NULL`, not
  compiler-generated (`p2.compact` L246).

### 1.2 The statements of a lemma's body (kinds seen; all unmarked unless stated)
| Source | IL | Evidence |
|---|---|---|
| `{ ... }` | `stmk_block` (the body's own, `parent: NULL`) | p1/p2 |
| `T x = e;` | `stmk_decl` (`entities` = the variable) then `stmk_init` (`dynamic_init`, `dik_expression`; `dik_constant` for `int n = 3`) | `p2.compact` L161/167, `p3.compact` |
| `if (c) A else B` | `stmk_if` (`expr`, `then_statement`, `else_statement`); **C** wraps it in a `compiler_generated` `stmk_block`, C++ does not | `p2.compact` (C) L236-237 vs `p2cpp.compact` L228 |
| `CERASTES_CHECK(e)`, `CERASTES_FOLD(p(x))`, `CERASTES_UNFOLD(p(x))` | `stmk_empty` with the registered attribute (`check`/`fold`/`unfold`), argument a scoped expression | walker lines of `p2.c`, `p4.c` |
| `lem2(a);` (a lemma call) | `stmk_expr`, `attributes: NULL` (**unmarked**), `expr` an `eok_call` | `p4.compact` L936, L1102, L1127 |
| `return;` | `stmk_return`, `expr: NULL` | above |
| `;` | `stmk_empty`, no attributes | `pr/r28` (EDG accepts) |
| anything else the language allows | `stmk_while`/`end_test_while`/`for`/`range_based_for`, `goto`/label, `switch`/`case`, `try_block`, `constexpr_if`, `stmk_asm`, `stmk_decl` of a typedef/local class/local function/`static_assert`, `stmk_expr` of any other expression | `pr/q19`-`q21`, `pr/t01`-`t12` (all accepted by EDG in a lemma) |

C++ extras: `if (int y = x)` is an `stmk_if` whose `expr` is an `enk_condition` (`pr/t01`); `if (int y = 3; y > 2)` is a compiler-generated block with an `stmk_decl` and the `stmk_if` (`pr/t02`); a local class
makes **implicit routines** (`L::operator=` ... `plain implicit nobody`) appear in the file's routine list, and a block-scope function declaration `void g(int);` makes a real bodiless routine `g` (`pr/t03`, `t11`).

### 1.3 A lemma's locals
`stmk_decl` + `stmk_init`; the variable has `parent_scope` the function scope, `enclosing_routine` the lemma, `storage_class: sc_auto` (`sc_static` for `static int y = 1`, accepted by EDG, `pr/q37`),
`init_kind: initk_dynamic` or `initk_constant`, `attributes: NULL`. A local of a type EDG accepts and the reader must refuse is visible by its `type`: array (`int a[2] = {..}`: `tk_array`),
reference (C++: `tk_pointer` with `is_reference`), `volatile` (a qualifier), struct/union/class, `float`/`double`, `bool`, an enumeration, a function pointer. **`auto v = 1;` is plain `int v`** with
`dik_constant`: no deduced-type marker in the IL (`pr/` `o21_local_auto.cpp`: the variable record is that of `int v`) [R].

### 1.4 The lemma call (`CERASTES_GHOST(lem(a1, ..., am));`)
- A `stmk_expr` with `attributes` = **one copy of the ghost attribute with no argument** (`kind: empty`), `has_associated_pragma: TRUE`, `parent` the enclosing block (the body block, or the loop/`if` block),
  `expr` an `eok_call` (`operation.type_kind: tk_unknown`, `type: void`, `result_is_not_used: TRUE`) [R: `p1.il:15290-15340`, region 3]. Walker: `stmt stmk_expr @ L8:18 attr [[cerastes::ghost]] @ L8:3` (the
  statement's position is the first token of the call, the attribute's the macro's) and **nothing else**: the walker prints neither the callee nor the arguments of a marked expression statement [R: walker output of
  `p1.c`, `p4.c`; `walker.cpp:513-520`].
- `operands` of the call: first an `enk_routine` node (`routine: lem`, type `void (*)(int)` in C **and** C++), then the arguments chained through `next`; an implicit conversion of an argument is an `eok_cast`
  with `compiler_generated` (as for any call). C accepts a pointer for an `int` parameter with a **warning only** (`pr/u04`): the argument keeps its type, so the reader must compare the argument's VIR type with the
  parameter's (it does not today: `call()` leaves it to `check.cpp`).
- The same shape stands in a `while` body (`p4.c` L53: `stmt stmk_expr @ L53:20 attr [[cerastes::ghost]] @ L53:5`) and an `if` branch (`pr/q31`); the same call **inside a lemma** is the unmarked `stmk_expr` of 1.2.
- A forbidden spelling reaches the reader as: a comma expression (`CERASTES_GHOST(lem(1), lem(2))`: `stmk_expr` marked, `eok_comma`), `(void)lem(1)` (`eok_cast`): both accepted by EDG and refused by today's
  `ghost_marked_statement` ("not a simple assignment", `pr/q12`, `q13`).

### 1.5 What `--cerastes_walk` prints
`routine <name> plain body @ L:C`, `returns void`, `param k name: type`, then per attribute `attr [[cerastes::requires|ensures|decreases|ghost]] on routine @ ...` with the contract arguments as an expression tree, then
one `stmt <kind> @ L:C attr [[cerastes::...]]` line per **attribute-bearing** statement (`check`, `fold`, `unfold`, the marked call) and `attr [[cerastes::ghost]] on variable y` for a `CERASTES_GHOST` local; the
lemma's plain locals, `if`s and unmarked calls are **not listed**. The walk mode refuses every placed ghost statement today ("ghost code is read only by `cerastes verify`"); the listing is still printed after the errors
[R: `p2.c`, `p4.c`]. No walker change is needed; a walk golden of a lemma would show the contract and the annotation statements only.

### 1.6 What EDG itself already refuses (so the reader never meets it)
All with the tag numbers `cerastes verify` prints [R: `cerastes verify pr/q*`]:
| Form | EDG |
|---|---|
| plain prototype before the lemma | #3618 "function was declared before: spec-only code cannot redeclare it" (`q01`) |
| a lemma prototype `CERASTES_LEMMA(void f(int));` | #3617 "spec-only code must be a declaration of variables, an expression or a function definition", then #3618 at the definition (`q02`) |
| plain declaration or definition after the lemma | #3629 "function is spec-only: it cannot be declared again in code"; a second definition "already been defined" (`q03`-`q06`) |
| a real call of a lemma | #3628 "its name can only be used in spec-only code" (`q07`) |
| `CERASTES_GHOST` as an unbraced `if` body | #3621 (`q29`) |
| a call of a later lemma, **C++** | #20 "identifier is undefined" (`s01`); **C: no error** (see 1.7) |
| leading attribute (`[[noreturn]]`, `__attribute__((...))` before the declaration) | "spec-only code cannot start with an attribute" (`o07`, `r01`-`r06`) |
| `constexpr`/`consteval` in **C** (parse error), `noexcept`, `= 3` default, `try` body, `&`, `auto` parameter, trailing return type in **C** | parse errors in C mode (`o04`, `o05`, `o09`, `o10`, `o12`, `o15`, `o17`, `o08`) |
| statement expression in a lemma | #3623 (`r31`: "a statement expression cannot be in spec-only code") |
| `namespace`/`template`/`class` member in **C** | not C |

### 1.7 What EDG accepts that item 16's owed list names (and the field that tells it), C23 / C++20 [R: `owed/o*`, `tab.sh`]
Accepted by EDG in **both**: `static` (`storage_class == sc_static`, `declared_storage_class`), `inline` (`is_inline`), `_Noreturn` (type supplement `does_not_return`), variadic (`has_ellipsis`, `il_def.h:7427`),
`main` as a lemma name (`pr/r08`, `r24`; `is_main`), array parameter (`declared_type` `tk_array`; the type decays to a pointer), `volatile` parameter (qualifier), array/`volatile`/`auto` locals, an `extern` lemma
(`declared_storage_class == sc_extern`, `pr/r09`), a returned `int` (`pr/o22`), a struct/`double`/function-pointer/enum parameter (`pr/r11`-`r15`). Accepted by EDG in **C++ only**: `= delete`
(`is_deleted`, `il_def.h:12999`; also `is_inline`, `defined: TRUE` with no body), `constexpr` (`is_declared_constexpr`, `is_constexpr`, `is_inline`), `consteval` (`is_consteval`), `noexcept`
(`never_throws`, type supplement `exception_specification`), a default argument (`has_default_arg` on the `a_param_type`, `il_def.h:6419`), function-try-block (`contains_try_block`), trailing return type
(`trailing_return_type` in the type supplement), a reference parameter or local (`is_reference`), a lemma in a namespace (`pr/o23`: `parent_scope` kind `sck_namespace`). Accepted but not on the list:
a trailing `__attribute__((unused))` (`pr/r04`: an extra attribute node on the routine), `void`-returning `main`.
**The call of a later lemma in C** (`pr/s01`, `pr/u01`): `CERASTES_LEMMA(void a(int x) { b(x); })` then `CERASTES_LEMMA(void b(int x) { })` gives only warnings (*function "b" declared
implicitly*, *declaration is incompatible with previous "b" (declared implicitly)*): the file has **two routines named `b`**, `routine b plain implicit nobody` (real, returns `int`, unmarked) and the lemma; the call in
`a`'s body names the **implicit real one**. The same for a real function calling `lem(1)` before the lemma's definition (`pr/u01`). Neither is a soundness hole by itself (the call in a lemma body is a call of a
non-lemma and is refused, section 3 B7; the name rule refuses the lemma), but it shows why "a name nothing else declares" must be checked over **every routine of the IL, implicit ones included**.

## 2. The reader

### 2.1 Where the lemma is read
`Encoder::run`'s per-routine loop (`encode.cpp:38100-38290`) today sends a spec-only routine through the ordinary path (it is not `is_spec_routine`): `check_attributes`, `check_signature`,
`function_of(r, true, decl)`, `to_verify_`, `encode_body(r)` [R]. Part L keeps that path (so contract, leak rows, `edges_`, `fns_`, `decreases` are the ordinary ones) and adds, in this order:
1. **`lemma_routine_rules(r)`** before `check_signature` (all of the owed list that the IL shows; section 3 R1 to R15): positive identification of the routine record; a failure is one `ghost` report at the lemma's
   line and the routine is skipped (not `to_verify_`), and `ghost_routines_read_.insert(r)` is done first either way (the sweep, 2.8).
2. `check_signature(r, ...)` as for any function, plus **`lemma_param_rules(r)`**: integer (not `bool`, enumeration or bit-precise, as Part G's ghost locals), object pointer, or `cerastes_seq(T)`; nothing else.
3. After `function_of` succeeded: `holds_list_instance(*f)` / a `cerastes_owns_block` site in the contract: refused (plan §1: a lemma over a node predicate cerastes writes is M8).
4. `encode_body(r)` with `cx_.lemma = true` (set from `routine_is_spec_only(cx_.routine)`, never from a name): the body is read by `lemma_statement` (2.2), not by the ordinary `statement()` chain.

### 2.2 The body's statement rules (`lemma_statement(s, out)`, a closed switch; every other kind is the default arm and refuses)
Accepted: `stmk_block` (recurse; a compiler-generated block too), `stmk_if` (condition: 2.3; both branches recursively, braced or not), `stmk_decl`/`stmk_init` (2.4), `stmk_empty` (with a registered attribute:
`check`, `fold` or `unfold` through the existing `annotation_statement`/`fold_statement`, anything else is the existing `unsupported_statement`; without attributes: nothing), `stmk_expr` whose whole expression is a lemma call
(2.5), `stmk_return` with `expr == NULL`. Everything else: `ghost` at the statement ("a <kind> in a lemma's body: ..."). Specifically refused here, each a distinct message (section 3 B1 to B6): loops (all four kinds),
`goto` and labels, `switch`/`case`/`default`, `try`, `asm`, `constexpr if`, a `stmk_decl` that declares anything but variables, an expression statement that is a write (assignment, compound assignment, `++`/`--`,
through a parameter, a local or memory), any other call, any other expression.
Marked statements and spec-only variables **inside** a lemma (`CERASTES_GHOST(...)` in a lemma body) are refused too (3 B5): the body is ghost already, and writing the mark would be a second spelling of every form.

### 2.3 Expressions
Every expression of a lemma (an `if` condition, an initializer, an argument) is read through one function `lemma_value(e, c, at, want)` = Part G's `ghost_value` (annotation mode, `check_clause`, `cx_.annotation`)
with the same type check (`x->type == want`; for a condition: an integer or a pointer, as `if`'s own rule) and a message that says "lemma". It also runs in the front end through `scan_ghost_value` for **every root** of a lemma body (condition,
initializer, each argument of a lemma call), so `annotation_side_effect` (an assignment, `++`, `new`, `throw`, an ordinary call) fires as it does for a ghost value. Today `mark_ghost_values` marks every node of a
lemma body exempt and scans none (`annotation_checks.cpp:3943-3953`): the scan is the new part there. A `check`, `fold` or `unfold` keeps its own scan (`check_attribute`).
`enk_condition` (`if (int y = x)`), a lambda, `enk_new_delete`, `sizeof`/`_Generic` forms: refused by the annotation reader's own default (Part G's u01 probes) [I, to be proved by tests].

### 2.4 Locals
`stmk_decl` whose entities are all variables, each: `enclosing_routine` == the lemma, `storage_class == sc_auto` and `declared_storage_class == sc_unspecified`, no attributes, no qualifier, no `constexpr`, no asm
label, `init_kind` dynamic or constant with `dik_expression`/`dik_constant`, a type that is an integer (as above), an object pointer or a sequence. The VIR local is an **ordinary local, never assigned** (the il-analyst's
choice [I: `il-analyst-state.md`: "lemma locals ordinary Decl"], so a pointer local is a `Local` of pointer type and `fold`/`unfold`/an instance argument accept it as for a parameter). "Never assigned again" is
established by 2.2 (no write statement exists) and by `annotation_side_effect` on every expression; no further check is needed, but a **second net** is cheap and recommended: the encoder's existing
`cx_.address_taken`/assigned bookkeeping refuses a lemma local that is assigned or whose address is taken (an `&y` of a lemma local or parameter is refused outright: it would make the variable a memory cell).
Whether `int *q = &y` and `int *q = p + 1` are read by the annotation reader today was not probed (the encoder does not run on a lemma until Part L): **the first run after the build decides, tests pin it** [I].

### 2.5 The call, and the call-graph edges
**In the reader's call branch** (`ghost_marked_statement`, `encode.cpp:28679-28684`, which today refuses "built with Part L"): `lemma_call_statement(s, e, out)`:
1. positive shape: `s->expr` is the `eok_call` itself (no cast, comma, `?:`), operand 0 an `enk_routine` node (not through a pointer), callee `routine_is_spec_only`, a lemma this reader accepted (`fns_[callee] != nullptr`), arity equal;
2. placement is the statement-level rule that step 1 of the sweep already applies (`ghost_home`, directly in a block, loops included); a lemma call in a lemma body goes through 2.2 instead;
3. each argument by `lemma_value(arg, nullptr, at, param_type)`; a **pointer argument** must be a constant or an unmarked non-address-taken variable (`instance_call_argument_ok`, `encode.cpp:10794`, item 4's rule), applied to every pointer argument, not only
   an instance-holding one (item 16's letter: "a pointer argument a pointer variable"); `call_in_annotation` text cannot be reached because the call node itself is never passed to `expr()`;
4. `edges_[cx_.routine].insert(callee)` (as `call()` does at `encode.cpp:22243`, `verified_body(callee) != nullptr`): a lemma's self call and its calls of earlier lemmas, and a function's calls of lemmas. A self call without
   `CERASTES_DECREASES` is then reported by `require_measures_in_cycles` (`encode.cpp:38484-38514`, tag `missing_decreases`, "function ... is recursive (it calls itself) and has no termination measure") because the lemma is in `to_verify_`:
   **no new code**; only a wording tweak to say "lemma" is possible (`rname(r)`, `r` spec-only). A lemma that is only called is in no cycle. `settle_instance_measures` runs on lemmas as on functions (an instance measure `CERASTES_DECREASES(nodes(n))` is read by
   the ordinary clause reader; the *implied* instance measure of record 0073 item 10 applies to node predicates cerastes writes only, which a lemma may not hold, 2.1 item 3).
5. Mutual recursion: **impossible** in C++ (EDG #20) and, in C, a call of a later name is the implicit real `b` (1.7), so `fns_` has no lemma `b` at that point and the call is refused by step 1 (not a lemma). Second net: the callee's `decl_position` must precede the caller's (or be the caller) else `ghost` "a lemma that calls a lemma defined after it (mutual recursion: M8)".
6. `b_.ghost_call(call, loc_of(s->position))` (the il-analyst's `GhostCall`, `il-analyst-state.md`) with the precondition rows at the ghost statement's position (`loc_of(s->position)`, not the call node's).
7. `ghost_stmts_read_.insert(s)` at entry (as Part G), and every report is `ghost` at `s->position` / the argument.

### 2.6 `is_spec_routine`, `spec_call_in_code`, and the three nets
Recommendation: **a lemma is not `is_spec_routine`**. Reasons [R]: (a) `is_spec_routine` means "specification, never run: its body is not encoded" (`encode.cpp:38153`: `continue` after `spec_routine_clean`), the opposite of a lemma; (b) with it
the lemma's call sites would get `spec_call_in_code` in the front end *and* `call()`'s annotation branch would need a lemma exception to read the statement call; (c) trap A2's worry (a lemma left out becomes "an ordinary
function: callable from code") is answered by nets, not by the predicate. The nets (a use of a lemma outside a read lemma call must fail in each, independently):
1. **EDG** (fork 14 (iv); #3628): a real name use is an error [R: `pr/q07`]. Reached by every program EDG accepts: none passes.
2. **Front end, independent of the encoder (new):** `check_ghost_references` (`annotation_checks.cpp:4044-4070`) today exempts every node in `g_exempt_nodes`, which includes every node of a contract/`check` argument and of a marked
   statement, so a lemma named in `CERASTES_CHECK((lem(1), y == y))`, `CERASTES_REQUIRES(...)`, an invariant or a ghost initializer is exempt there (EDG accepts all of them: `pr/q08`-`q11`, `q16`, `r19`, in both modes). Add: a set `g_lemma_callee_nodes` of the
   callee nodes of **accepted lemma call statements** (marked statement expressions and lemma-body `stmk_expr`s whose shape the IL shows: `eok_call` at the top, operand 0 `enk_routine` of a spec-only routine); every `enk_routine`
   node (and every `ck_address` constant, `note_spec_address_constant`) that names a spec-only routine and is not in that set is `ghost` "a lemma named anywhere but as the called function of a ghost call statement or a lemma's statement". The
   same check refuses `&lem`, `void (*fp)(int) = lem` (`pr/q14`, `q15`) and a lemma call in an expression (`pr/q10`, `q16`, `r19`), whatever the encoder does.
3. **Encoder default-deny:** in annotation mode `call()` rejects any callee that is not `pure`/`predicate` (`reject_call_in_annotation`, `encode.cpp:22195-22212` [R]); in code mode, add a branch **before** `is_spec_routine(callee)`: `routine_is_spec_only(callee)` is `ghost` ("a lemma is called only by a ghost call statement"). The lemma-call statement never goes through `call()`.
`spec_call_in_code` keeps its current meaning (`pure`, `predicate`, the specification function names); no lemma exemption is added anywhere.

### 2.7 A loop that holds a lemma call whose contract holds an instance
**VIR decides, not the reader.** `is_predicate_loop` and `stmt_holds_fold` (`vir.cpp:2934-2989`) are the shared accessors that the reader, the checker and the lowering all call (record 0070's session note); today `stmt_holds_fold` treats a call of a function that holds a
**list** instance as a fold (`calls_list_holder`). The il-analyst's `GhostCall` statement must count when the callee `holds_instance` (a user's instance): one added line in `stmt_holds_fold` [I: il-analyst's note]. The reader's duty is only to hand over the call statement
with the callee; the loop's other refusals (a pointer used in the loop that is not an instance's argument, an `owning` local, ...) then apply by the existing `predicate_loop_rules` and are `unsupported_statement` at the loop keyword. `p4.c`'s `while` is the shape.

### 2.8 The sweep both ways
Step 1 (`refuse_misplaced_ghost_code`, `annotation_checks.cpp:4000-4043`, every mode, before the encoder): the unconditional "every spec-only routine is refused" loop becomes `ghost_fate_of_routine(r)`:
`system` (`ghost_in_system_file`, text `kGhostSystemText`), `misplaced` (parent scope not `sck_file`, a member, a template or instance, `is_lambda_body`; text: a lemma stands at file scope in no namespace), else `placed`. Only `system`/`misplaced` are reported here; the
shape rules that need only the IL record (R3 to R14 of section 3) are reported here too, so the walk mode and the verify mode report the same lines. A spec-only variable or marked statement whose home is a lemma (today `GhostFate::skipped`, silently, `annotation_checks.cpp:3836-3841`) is reported: B5.
Step 2 (`sweep_unread_ghost_code`, `annotation_checks.cpp:4228-4252`, signature extended by `ghost_routines_read_`): every **placed** spec-only routine must be in the set the encoder fills when it meets the routine (accepted or refused with a report of its own);
else `kGhostUnreadText`; in a mode that does not verify, every placed routine gets `kGhostNoVerifyText` ("ghost code is read only by `cerastes verify`"), as every placed statement does today. The reverse sweep keeps refusing a reference to a spec-only routine/variable from a node that is not exempt, and net 2 above narrows the
exemption for lemmas. `ghost_e_lemma.c` and `ghost_e_lemma_call.c` (Part E's pins, "lifted by Part L") are re-expected by Part L as their headers say.

### 2.9 Placement of a lemma body's statements
One net, in the reader (`lemma_statement` reads every statement of the body from the top, so a statement it did not meet cannot exist: there is no `ghost_home` question inside a lemma, `ghost_home` returning `lemma = true` for them today). The sweep's second net for the body: after reading the
body, every `stmk_*` node reachable from `assoc_block` was visited by `lemma_statement` (a counter equals a recount by `traverse_statement`); a mismatch is an internal error (exit 3), not a pass.

## 3. Every new refusal (tag `ghost` unless stated; message essentials; one per line; place = what the report points at)
Step = where it is decided: **S1** the IL-level step 1 (every mode), **E** the encoder, **S2** the sweep.
R = routine rules (at the lemma's declarator line):
- R1 (S1) not at file scope in no namespace: "a lemma that does not stand at file scope in no namespace (record 0074 item 16: B5)".
- R2 (S1) in a system header (`ghost_in_system_file`, a `#pragma GCC system_header` own header included): `kGhostSystemText`.
- R3 (S1) the name is declared elsewhere: "the lemma's name "lem" is declared by something else (another function, variable or type of the program, an implicit declaration at line N included; a lemma's name is declared once: record 0074 item 16, B5)"; note at the other declaration. Checked over **every routine and variable of the IL** with the same unqualified name; over-refuses homonymous members/namespaced functions of C++ (listed).
- R4 (S1) a lemma named `main`: "a lemma named \"main\"".
- R5 (S1) `static`/`extern`/`inline`/`constexpr`/`consteval`/`= delete`/`_Noreturn` (any `declared_storage_class != sc_unspecified`, `is_inline`, `is_declared_constexpr`/`is_constexpr`/`is_consteval`, `is_deleted`, `does_not_return`): one message per flag, naming it ("a `static` lemma", ...).
- R6 (S1) `noexcept` (`never_throws` or an exception specification), a trailing return type, a variadic function (`has_ellipsis`; `check_signature` refuses it as `unsupported_declaration` first: keep the ordinary tag), a default argument, a function-try-block (`contains_try_block`): one message each.
- R7 (S1) the return type is not `void`: "a lemma returns void".
- R8 (S1) an attribute on the routine other than `requires`/`ensures`/`decreases` and the one ghost mark (`pure`, `predicate`, a GNU or std attribute, a second ghost copy), or an attribute on a parameter (`owning`, `ref_to_uninit`, `must_init`, `not_invalidating`): "an attribute other than a contract clause on a lemma".
- R9 (S1) no body in the verified file (`verified_body(r) == nullptr`, `= delete`, a header that is a library file): "a lemma without a body in the verified file".
- R10 (E, `lemma_param_rules`) a parameter whose type is not an integer (`bool`, enumeration, bit-precise, `char` is an integer), an object pointer or a sequence: struct/union, floating point, function pointer, reference, `volatile`, array (`declared_type` `tk_array`: "an array parameter": the type decayed): one message "a lemma parameter of the type T (an integer, a pointer or a `cerastes_seq(T)`)".
- R11 (E) a contract that holds a list instance or a `cerastes_owns_block` site (`holds_list_instance(*f)`): "a lemma over a node predicate cerastes writes (M8; plan §1, record 0073)".
- R12 (S2) a spec-only routine the encoder never read: `kGhostUnreadText` / `kGhostNoVerifyText`.
- R13 (E) a lemma that calls a lemma defined after it: "a lemma that calls a lemma defined after it (mutual recursion: M8)".
- R14 (existing tags) the ordinary refusals keep their tags: `missing_decreases` for a self call with no measure, `unsupported_declaration` for a member/template/variadic function.
B = body rules (at the statement):
- B1 (E) a `while`/`do`/`for`/range-`for`: "a loop in a lemma's body (a lemma's body is `if`/`else`, blocks, local declarations with an initializer, `fold`, `unfold`, `check`, calls of lemmas and `return;`: record 0074 item 16)"; `goto`/label; `switch`/`case`/`default`; `try`; `asm`; `if constexpr`; `static_assert`, a typedef, a local type, a local function declaration (`stmk_decl` of a non-variable): one message per kind.
- B2 (E) an expression statement that writes: "a write in a lemma's body (a lemma writes no memory, parameter or local: record 0074 item 16)" (assignment, compound assignment, `++`/`--`, `*p = e`, `p->f = e`); "a call of \"f\" in a lemma's body (a lemma calls itself and the lemmas defined before it)" for any non-lemma callee (the implicit real `b` of 1.7 included); "an expression statement that is not a lemma call".
- B3 (E) a local: no initializer; `static`/`extern`/`thread_local`/`register`; array, VLA, reference, struct/union/class, `float`, `bool`, enumeration, bit-precise, function pointer, `volatile`/qualified, `constexpr`; an attribute; one message each ("a lemma's local \"y\" of the type T ...").
- B4 (E) the address of a lemma's local or parameter (`&y`), or a lemma's local that is assigned: "the address of a lemma's local or parameter".
- B5 (S1) a `CERASTES_GHOST` statement or local inside a lemma: "inside a lemma every statement is ghost: write it without `CERASTES_GHOST` (record 0074 item 16)".
- B6 (E) an `if` whose condition declares a variable (`enk_condition`), or is not an integer or pointer.
- B7 (E) a call whose callee is not a lemma (a ghost statement or a lemma body): "a call of \"f\" in ghost code that is not a lemma" (`CERASTES_GHOST(real(1))`, a `pure` function, a call through a pointer, the implicit `b`).
- B8 (E) a lemma call with a shape that is not the bare call (comma, `(void)` cast, `?:`, assignment of its value): "a lemma call that is not the whole statement"; wrong arity (C: EDG's own error, `pr/u02`, `u03`); an argument whose type differs from the parameter's (`pr/u04`: "an argument of the lemma call whose type is not the parameter's"); a pointer argument that is not a constant or an unmarked non-address-taken variable.
- B9 (S1/E) a lemma named as anything but the callee of a read call (`&lem`, `lem` as a value, a call in a `check`/contract/invariant/ghost initializer/lemma-body expression): net 2 text "a lemma named anywhere but ..." (the encoder's own `call_in_annotation` also fires for the call forms: keep both; the front end first).
- B10 (E) a `fold`/`unfold` of a list instance (`cerastes_owns_block`) in a lemma's body: "a `fold` or `unfold` over `cerastes_owns_block` in a lemma (M8)".

### Forms I would accept that item 16 does not name (each is refused by rule or accepted knowingly; all to be reported as deviations)
1. `CERASTES_GHOST(...)` inside a lemma: **refused** (B5); item 16 lists the unmarked forms only. Recommend refuse (a second spelling would double every rule).
2. `auto v = 1;` (C++/C23) in a lemma: **accepted** as `int` (indistinguishable in the IL, 1.3); the owed list asked for a refusal that cannot be built. Harmless: the deduced type is the same.
3. Unbraced `if (c) lem2(1);` in a lemma: accepted (a statement kind, erasure irrelevant inside a lemma); `if (c) CERASTES_GHOST(...)` stays EDG #3621.
4. `int a = 1, b = 2;` in a lemma: accepted (each variable judged); Part G's ghost local refuses a second declarator.
5. An unnamed parameter, `extern "C" { lemma }`: accepted (no consumer, no risk); `extern` on the lemma itself: refused (R5, positive identification).
6. Every pointer argument of a lemma call must be a pointer variable or constant, not only an instance-holding one (stricter than 0069 item 4; item 16's letter).
7. A lemma over a list predicate / `cerastes_owns_block`: refused (R11, B10; plan §1's M8 line, not in item 16).
8. R3 refuses a lemma whose name any other routine or variable of the program has, in any scope (C++ member `size`, a namespaced `f`): an over-refusal, M8.

## 4. Sizes and order of Task 2 (for the plan, not a promise)
`annotation_checks.cpp`: routine fate (2.8), lemma-body scan roots (2.3), `check_ghost_references` net 2, sweep signature (about 200 lines). `encode.cpp`: `cx_.lemma`, `lemma_routine_rules`, `lemma_param_rules`, `lemma_statement`, `lemma_value`, `lemma_call_statement`,
`ghost_routines_read_`, the `call()` third net, the loop's ordering (about 600 lines). `internal/encoding.md` (a section "Lemmas (Part L: as built)"), `internal/il-inventory.md` (section 1 of this note, condensed). `include/cerastes.h`: no code change (the macros exist: `CERASTES_LEMMA`
carries its `;`, `CERASTES_GHOST` is the call's wrapper); its Part E comment ("Part E") is updated. `src/driver`: `is_cerastes_name` lacks `ghost` (audit note, fail-closed, untouched). Dependency on the il-analyst: `Function::lemma`, `GhostCall` and its builder
`b_.ghost_call`, the lemma locals' representation (an ordinary `Decl`), the `stmt_holds_fold` line (2.7), `check_cycles`; I need the note `build/m4.5f3/s4/il-analyst/l-vir-form.md` before the reader's last two functions.

## 5. Questions for the orchestrator (what I would do if no answer)
1. **A lemma stays out of `is_spec_routine` and the three nets of 2.6 replace the plan's "exemption in contracts"** (default: yes). The alternative (adding it) needs a lemma exception in `call()` and in `body_on_expr`, and leaves the front end's `spec_call_in_code` as the only front-end refusal.
2. **`CERASTES_GHOST` inside a lemma refused** (B5; default: refuse).
3. **R3's scope** (every routine/variable of the IL with the same unqualified name; default: yes). A narrower rule (same scope only) leaves the C implicit-declaration homonym of 1.7 unrefused when the implicit routine is at block scope.
4. **`auto` locals** cannot be refused (default: accept, report as a deviation) and **`static`-local, array, reference, `volatile` locals** are refused by type/storage as B3.
5. **Pointer-argument strictness** (default: every pointer argument is a variable or constant, item 16's letter; the alternative, only an instance-holding call's, is item 4's own).
Not a question but needed first: the il-analyst's note (the `GhostCall` form, the `stmt_holds_fold` line, the lemma locals) before Task 2's last two functions; the round-7 commit before any edit under `src/`.

## 6. Commands run (this session)
`scripts/cerastes-fe.sh --c23|--c++20 --il_display|--cerastes_walk <probe>` over `probes/p1.c`-`p4.c`, `owed/o01`-`o24` (C and C++), `pr/q01`-`q40`, `r01`-`r33`, `s01`-`s06`, `t01`-`t12`, `u01`-`u04` (via `tab.sh`, `il.sh`, `routine.sh`);
`build/cerastes verify` on `pr/q01`-`q03`, `q07`, `q08`-`q11`, `q16`, `q17`, `q22`, `q29`, `s01`-`s04`, `s06` (all rejected before Silicon: no verifier process started, none left). No `cmake`, no `format.sh`, no edit under `src/` `include/` `tests/` `scripts/` `doc/` `third_party/`.
