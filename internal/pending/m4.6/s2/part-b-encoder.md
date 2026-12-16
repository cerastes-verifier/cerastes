# Part B, the encoder's side (edg-backend-b): record 0075 items 3, 4 and 6

Status: design, written before any code (no edit under `src/` or `include/`). Every claim is [R] (read in code, with the
function name; line numbers are of the tree at base `7246a705` plus Part A's uncommitted edits, so they drift) or [I]
(inferred). The il-analyst's `part-b-vir.md` did not exist when this was written: section 6 lists what the encoder needs
of it, so that the two files can be agreed through the orchestrator.

## 0. The one design fact the rest rests on

**The ghost length the encoder supplies at a call is advisory for completeness; soundness comes from what the lowering
checks with it.** The callee's atom is `0 <= sl`, `sl + 1 <= SIZE_MAX`, `s[0..sl]` held (shape row, liveness, share),
`s[sl] == 0`, `s[k] != 0` for `k < sl`. A Viper call checks every pure conjunct of the callee's precondition in the
caller's state, so a wrong ghost (any shape the encoder identified wrongly, any alias written meanwhile) fails at the
call; it cannot verify. In case (iii) the same holds of `str_fz`: its precondition (a wildcard read of `[i, hi)` and a zero
in it) is checked at the application, whatever block, offset and end it is given, and its result is by its postcondition
the least zero at or after `i` below `hi`. So the encoder needs positive identification for *predictability* (a program
that should verify does, and an unnamed buffer is refused with a text that points at the C line), and for the plan's
audit rows, but a mis-identified root can only make a correct program fail, never verify a wrong one. **What the
il-analyst's lowering must therefore guarantee, and the auditor should attack first:** every row of the callee's atom is
exhaled at the call with the supplied ghost (none assumed), and nothing is inhaled about the ghost except through the
callee's `ensures`. I design the encoder to hand over shapes and roots, never a ghost expression of its own.

## 1. Spellings (`include/cerastes.h`)

Added next to `cerastes_owns_range` / `cerastes_reads_range` and their namespace forms (both languages declare the C
spellings, as the header says: "declared in C and in C++ alike so that a header shared by both writes one spelling").

```
// C++ (inside extern "C" { ... }, noexcept)             // C (after #else)
bool cerastes_string(...) noexcept;                       _Bool cerastes_string(...);
bool cerastes_owns_string(...) noexcept;                  _Bool cerastes_owns_string(...);
decltype(sizeof 0) cerastes_strlen(...) noexcept;         __typeof__(sizeof 0) cerastes_strlen(...);
// C++ namespace cerastes:
template <class T> bool string(const T* s) noexcept;
template <class T> bool owns_string(T* s) noexcept;        // T may deduce to `const char`: the reader refuses it (A5)
template <class T> decltype(sizeof 0) strlen(const T* s) noexcept;
```

- `__typeof__(sizeof 0)` is already used in the header (`cerastes_seq_len_`); `decltype(sizeof 0)` is the C++ block's
  own idiom [R]. Natively every use is inside a contract/`CERASTES_CHECK`/`CERASTES_INVARIANT`/`CERASTES_DECREASES`/
  `CERASTES_GHOST` macro, which expands to nothing under another compiler, so the declarations are never called or
  linked; a `CERASTES_PURE` body may not name them (refused, T4), so no compiled body does either.
- **Collisions** (checked against the header): none of `string`, `owns_string`, `strlen`, `cerastes_string`,
  `cerastes_owns_string`, `cerastes_strlen` is declared in `include/cerastes.h` today [R: grep of the header]. Two
  language-level notes for the doc owner: inside `namespace cerastes` an unqualified `strlen` or `string` finds ours first
  (only the header's own text is in that namespace); under `using namespace cerastes;` plus `<cstring>`/`<string>` an
  unqualified `strlen(p)` prefers `::strlen` (non-template wins) and `string` is ambiguous with `std::string`: the doc
  says to write `cerastes::string(s)` qualified, as it already does for `cerastes::old`.
- **Read by shape, as `cerastes_old` is:** by routine entity, never by the macro text. The recognition key is the
  routine name plus `declared_in_cerastes_header` (the entity's declaration position is the real header: audit N6) [R:
  `spec_fn`]. The six name lists to extend (the plan's "six" are five in the tree; the sixth is the Annotations page, the
  doc owner's):
  1. `encode.cpp` `enum class SpecFn` (+ `string_atom`, `owns_string_atom`, `strlen_term`), `spec_fn()`: the
     `declared_in_cerastes_header` guard list and the three mappings (`cerastes::string` | `cerastes_string`, ...).
  2. `il_query.cpp` `is_spec_function_name` (makes them `is_spec_routine`: a call in code is `spec_call_in_code`, existing
     tag, no new code) [R].
  3. `annotation_checks.cpp` `is_protected_macro_name` `fixed[]`: add `cerastes_string`, `cerastes_owns_string`,
     `cerastes_strlen` and the bare `owns_string` only.
  4. `src/driver/edg_args.cpp` `is_cerastes_name` (the `-D`/`-U` refusal): the same four names.
  5. `annotation_checks.cpp` `is_spec_name` (the nested-`cerastes`-namespace spoof and, **importantly**, the dependent
     unqualified-call rule): add **`owns_string` only. Not `string`, not `strlen`.** `dependent_spec_callee` makes every
     unqualified dependent call named like a spec function a spec call, and `body_on_expr` (l. ~2880) records one in a
     template body as `g_spec_calls` ("specification function called from ordinary code"): `strlen(p)` in a C++ template
     body is ordinary code and would become an error [R: annotation_checks.cpp l. 352-380, 2870-2885]. The same reasoning
     keeps the bare `string`, `strlen` out of `is_protected_macro_name` and `is_cerastes_name` (libc may `#define strlen`;
     a user macro renaming them cannot create an acceptance: the recognition key is the entity name, so a rename makes the
     call an unknown function, refused as `call_in_annotation`). Consequence: a spoof `foo::cerastes::strlen` is not
     named by `check_namespaced_spec`, but it is an unknown function in an annotation, refused all the same [I].

## 2. The new tag

`src/backend/diagnostics.def`, after `ghost`/`sequence`, in the same style:

```
// A string atom, the term `cerastes_strlen(s)` or a call's string argument (record 0075 items 3, 4 and 6) in a form the record does not build:
// the message names the form, the rule and its home.
CERASTES_DIAG(string, error,
              "%s (record 0075)")
```

Every refusal below is `Diag::string` with `reject(Diag::string, pos, text)`; the text is the `%s`, ending "(M8, record
0075 item N)" or "(Part C: record 0075 item 8, M4.6)". `rejected_` de-duplicates by (tag, file, line): two `string`
refusals on one line print once (a test must keep one cause per line). The test-mutator's pins name `cerastes-string`
(`run_tests.py` reads the tag from the `.def`). An enumerator named `string` is legal in `enum class Diag` [I: no macro
or `using` of that name in `diagnostics.h`].

## 3. The readers (items 3 and 4)

New functions in `encode.cpp`: `spec_string_atom(e, fn, name, ops)`, `spec_strlen(e, name, ops)`, `finish_strings(f)` (after
`finish_atoms`, i.e. after `apply_owning*`, in the contract reader at the line that calls `finish_atoms`),
`settle_string_params(f)` (after the body, beside `settle_strict_init` / `settle_old_value_params`, only when
`reported_count() == reported_before`), and `strlen_count_form_ok(x)`.

### 3.1 `call()` dispatch

- The atoms: in the `if (cx_.contract || cx_.loop_clause)` block of `call()` beside `owns_range`/`reads_range`
  (`fn == SpecFn::string_atom || fn == SpecFn::owns_string_atom` -> `spec_string_atom`). A `check`/ghost clause
  (`cx_.annotation` only) never reaches that block: it falls to `reject_call_in_annotation` (`call_in_annotation`, the
  existing tag): the same as `owns_range` today [R].
- The term: a new branch in the first block (`cx_.contract || cx_.loop_clause || cx_.annotation`), because the term is
  legal in a `check`, a ghost clause and a measure, which the second block does not see. In a `pure` function's body and
  in the body of a quantifier's function that block already refuses every spec routine (`qf != none && qf != old_c`,
  `unsupported_annotation`, "in the body of a `pure` function ... M8, decision 0062 item 3"); the text is accurate for the
  new names, so T4 below is that existing refusal, pinned for them, and the new branch goes after it.

### 3.2 `spec_string_atom` (item 3): checks, in this order, each one refusal

The position and argument-count checks (A1, A1b, A2, A6) are `spec_range_atom`'s opening checks, reused with new texts. `P` is the written parameter, `K`
the callee spelling `cerastes_string` / `cerastes_owns_string` / `cerastes::string` ... (`name`).

| id | check | line | text (tag `string`) | home |
|---|---|---|---|---|
| A1 | `!cx_.contract` and `cx_.loop_clause` (an invariant or a loop's measure) | the atom's | `"K" in a loop invariant or a loop's termination measure (the loop carries the string's range by itself; a string atom stands in a function's contract only: record 0075 item 3)` | M8 |
| A1b | `cx_.annot == Annot::decreases` (a function's measure) | the atom's | `"K" in a termination measure (a measure holds no permission atom: record 0075 item 3)` | M8 |
| A2 | `ops.size() != 2` | the atom's | `"K" with other than one argument (a pointer parameter: record 0075 item 3)` | - |
| A6 | `cx_.old_depth > 0` | the atom's | `"K" under "cerastes_old"` | M8 |
| A7 | a `pure` function's contract (`cx_.pure_fn != nullptr` or `cx_.fn->pure`), a lemma (`cx_.fn->lemma`), a getter/predicate | the atom's | `"K" in the contract of a pure function, a lemma or a predicate (a string atom is a resource of an ordinary function: M8, record 0075 item 3)` | M8 |
| A3 | the operand, after `peel_one_generated_cast`, is not an `enk_param_ref` whose type is a pointer (a written cast first: separate text) | the atom's | `"K" of something other than a pointer parameter as written (a local, a global, a result, a member, a loaded pointer, an expression, a cast: a string atom stands on a parameter only; M8, record 0075 item 3)` | M8 |
| A4 | the pointee (VIR type of the `Formal`) is not `char`, `signed char`, `unsigned char` (the test is `string_array_elems`'s: `is_int`, not enum, `bits == 8`, name in the three; extract it as `vir_character_type(const vir::Type&)` after Commit 1, the Part A body keeps its own until then) | the atom's | `"K" of a pointer to something other than "char", "signed char" or "unsigned char" (a wide or UTF character, "bool" and the other integers: M8, record 0075 item 3)` | M8 |
| A5 | `owns_string`, and the written parameter type's pointee is `const` (`f_get_type_qualifiers(...) & TQ_CONST`, as `spec_range_atom`) | the atom's | `"K" of a pointer to "const" (a function that only reads the string takes "cerastes_string": record 0075 item 3)` | - |
| A8 | not a top-level conjunct of the clause (a guard, `||`, `?:`, `!`, `==>`): finish_strings, from `vir::contract_atoms` `AtomSite::guards` | the atom's | `"K" under a guard or in a position other than a top-level conjunct (the ghost length would be unconstrained where the guard fails: M8, record 0075 item 3)` | M8 (*deviation D1*) |
| A9 | the same parameter has another atom, or a marker, or `owning`: finish_strings scans `contract_atoms` sites whose root `Formal` is the parameter, and `Param::init != None`, `Param::not_invalidating`, `Param::is_restrict` (already refused for restrict, 0064 item 19) | the second atom's (or the parameter's) | `"K" beside another atom or marker on the same parameter ("reads_range", "owns", "live", "owning", "must_init", ...: one atom per parameter, and no other on it: record 0075 item 3)` | M8 |
| A11 | an `ensures` string atom whose parameter's `requires` does not hold the same kind (none; the other kind; a different parameter): finish_strings, by the existing partner map | the `ensures` atom's | `"K" in an "ensures" that the "requires" does not hold (a string atom in an "ensures" gives the same parameter's atom back: M8, record 0075 item 3)` | M8 |
| A10 | (after the body, `settle_string_params`) the parameter is in `vir::assigned_params(*f)` or its copy is `address_taken` | the parameter's declaration | `the parameter "s" has a string atom and the function assigns it or takes its address (the ghost length is the entry string's: M8, record 0075 item 3)` | M8 |

Other facts the reader fixes [R/I]:
- The atom's count is the VIR's: the encoder never writes `n`. `Builder::string_atom(owns, formal, loc)` (name for the
  il-analyst to choose) returns the Atom node; I record `atom_pos_[atom] = e->position` and the text spelling for
  messages (`cerastes_string(s)`), and extend `finish_atoms`'s `spelling` lambda and the one at `reads_range`'s text
  (about l. 21580 and 21648) so that a message about a string atom never says `reads_range`.
- A string atom is read **only on a parameter as written** (`bn->kind == enk_param_ref`): no `range_offset_base` path
  (`p + k` as base is not built: it would fall into A3's text).
- A `restrict` parameter and `must_init`/`ref_to_uninit`/`not_invalidating` are refused by A9; a `void *` or a
  pointer-to-pointer pointee by A4.
- `requires` without an `ensures` partner is accepted for both atoms (0037 item 13: the callee keeps it) [I: record 0075
  item 3 forbids only the unpartnered `ensures` side; question to the orchestrator Q3].
- `finish_atoms`' existing "in this position" refusal (an atom outside a top-level conjunct / `||` right / `?:` arm)
  fires first for such placements and names the atom through `spelling` (above); A8 only adds the guarded-but-placed case.
- Array parameters `char s[]`, `char s[N]` are pointer parameters in the IL and accepted (`sizeof` of one is already
  refused: `sizeof_array_argument`).

### 3.3 `spec_strlen` (item 4)

The call node `cerastes_strlen(e)` / `cerastes::strlen(e)` is the term; it returns `b_.str_len(formal, type, loc)` (a new
Expr kind of type `size_t`, the VIR's name), typed from the call's own IL type (`signature_vtype(e->type)`).

| id | check | text (tag `string`) | home |
|---|---|---|---|
| T0 | `ops.size() != 2` | `"K" with other than one argument` | - |
| T1 | the operand (after `peel_one_generated_cast`) is not a bare parameter: `enk_param_ref` in a contract, or a variable that `expr()` reads as `Local` with `is_param_copy`, `!address_taken`, `param_index` valid, in a loop invariant, `check`, measure or ghost clause; it is read as `b_.formal(*cx_.fn, idx)` (as `old_value_argument` does: the Formal is the entry value, and the parameter is never assigned, A10) | `"cerastes_strlen" of something other than a parameter whose string atom the "requires" holds (a local, a global, a result, a member, a pointer without a string atom, an expression: M8, record 0075 item 4)` | M8 |
| T1b | the parameter's string atom is not already read: in the `requires` the check is "an atom of this parameter was read before this point" (a per-routine map `str_atoms_[routine][param] -> {kind, pos}` filled by `spec_string_atom`); in the `ensures`, a body annotation: the map is complete | `"cerastes_strlen" of a parameter whose string atom does not come before it in the "requires" (record 0075 item 4: the term stands after its atom)` | M8 |
| T3 | `cx_.old_depth > 0` | `"cerastes_strlen" under "cerastes_old" (a ghost length is not a place: record 0075 item 4)` | M8 |
| T4 | in the body of a `pure` function or the function of a quantifier (`cx_.pure_body`, `cx_.forall != nullptr`) | the existing text of `call()` (accurate), pinned for the new name | M8 |
| T5 | `cx_.no_read > 0` (a position that reads no memory) and the term is not at a consumer that opted in. Consumers that opt in (`++cx_.strlen_count_ok` around the read of the count, and `strlen_count_form_ok` afterwards): a range atom's count (`spec_range_atom`'s `cnt`; `count_expr_ok` accepts the new Expr kind only inside that form), the trailing arguments of `cerastes_forall` (`forall_site`, the `++cx_.no_read` block). Everything else in a `no_read` position is refused: an element's index, a range atom's offset (`p + cerastes_strlen(s)`), `owning(n)`'s count (`cx_.owning_count`), a pure application's arguments | `"cerastes_strlen" in a position that reads no memory other than a range's or a quantifier's count (an element's index, an atom's offset, the count of "owning", an argument of a pure function: M8, record 0075 item 4)`; for a **pure application's argument** the text instead ends `(Part V builds the helper calls of record 0075 item 14: M4.6)` | M8; Part V for the application argument (*deviation D2*) |
| T6 | `strlen_count_form_ok` fails: the count is not exactly `StrLen`, `StrLen + x`, `x + StrLen`, `StrLen - x` (`x` an integer constant or an integer parameter, each through value-preserving `Convert`s) | `"cerastes_strlen" in a count other than alone or with a constant or a parameter added or subtracted (record 0075 item 4)` | M8 |

Positions item 4 lists are accepted with no extra code beyond T1-T3: a clause of the `requires` (after the atom), an
`ensures` (the formal is the entry value; no `old`), a loop invariant and measure, a function `decreases`, a `check` and
a ghost clause (`cx_.check_clause`). The term inside the *owned* atom's `ensures` is the same formal: item 3 says the
function proves the length unchanged, so it is the same `sl`. `cerastes_strlen` in code is `spec_call_in_code`, existing.

## 4. Item 6: the call's argument shapes (`call()` argument loop)

**Where, and on what.** The identification is on the **VIR argument** built by `expr(ops[i])`, after the front end's
array-to-pointer and qualification conversions have already been dealt with by the encoder (`array_decay`,
`pointer_offset`, `address_of`...), so that C and C++ look alike, as `strict_init_arguments` and
`spell_range_arguments` already read arguments [R]. The only IL-level test is the literal (4.1), because `expr()` would
refuse it first with an untagged text. The new code runs inside the loop `for (size_t i = 1; i < ops.size(); ++i)` of
`call()` for each parameter `k = i - 1` for which `vir::string_atom_of(*f, k)` is non-null (il-analyst's accessor), after
`a = expr(ops[i])`, and fills `str_args[k]`. The VIR argument is peeled only of `ReportAt` nodes (the macro-text wrapper;
`strict_init_arguments` does the same); any other wrapper (a `Convert`, a `Comma`, a `Cond`, a `Load`, a `Call`) is not a
shape and the argument is refused as C5.

The VIR forms the encoder produces for the shapes [R: `array_decay`, `pointer_offset`, `address_of`/`subscript_address`,
`element_base`]:

| source | VIR argument |
|---|---|
| `p` (a parameter) | `Local v`, `v->is_param_copy`, `v->param_index = k` (a plain pointer read; an address-taken copy is a `Load`) |
| `p + i`, `i + p`, `&p[i]` | `ElemAddr(Local v, ix, ElemForm::Add or Subscript)`; `p - i` is `ElemForm::Sub` |
| a local array `a`, `a + i`, `&a[i]` | `ElemAddr(AddrOf(var), ix, ...)` with `var->type.is_array()` (`a` alone: `ix` = constant 0, `array_decay`) |
| a global or `static` local array | `ElemAddr(GlobalAddr(g), ix, ...)` with `g->type.is_array()` |
| an array member `s.buf`, `p->buf` | `ElemAddr(MemberAddr(...), ix, ...)` |
| a row `m[i]` of a matrix | `ElemAddr(ElemAddr(AddrOf|GlobalAddr ...), 0)` (a row base) |
| a pointer local `q` | `Local q`, not a param copy |

### 4.1 Refusals of the argument (all tag `string`, at the argument's line `ops[i]->position`, for a callee string parameter)

| id | shape | text | home |
|---|---|---|---|
| C1 | a string literal, or a pointer into one at a constant offset: the IL node, peeled (`peel_value`), is an `enk_constant` whose constant is a `ck_string`, or a `ck_address` of kind `abk_constant` whose target constant is a `ck_string` (P93 (a): `"abc"`, `"abc" + 1`; `&"abc"[1]` and `"a" ? ...` are not constants and fall to C5). Tested before `expr()`; `expr()` is not called for it | `a string literal passed as a string (record 0075 item 8, Part C: M4.6)` | Part C |
| C2 | a read-only block or `const` array | not reached in Part B: a `const` array is refused at its declaration (`array_reject_const_array`, F3), so no `AddrOf`/`GlobalAddr` of one exists. **Part C must add the refusal-or-build here when it lifts that**: the shape test below must then exclude read-only blocks by an explicit flag, never by "not const" | Part C | 
| C3 | the owner of a counted heap block of characters | not reached in Part B (a `char` `malloc(n)` is refused at the allocation, F4). Part H adds it | Part H |
| C4 | `ElemAddr(MemberAddr ..)` (an array member): `a string held in a structure's member array (a string inside a structure: M8, the owner 2026-12-14)`; a row of a matrix, or a pointer to a pointer element: C5's text | M8 |
| C5 | every other argument: a pointer with neither a string atom nor a range atom (`char *p` with `reads(*p)`), a loaded pointer (`*pp`), a call's result, `?:`, a comma, a cast, a null constant, `p - i`, an address-taken pointer, `&c` of a `char`, a pointer local not identified (4.2 (iv)), a range parameter whose atom is guarded, has an offset or is not a top-level `requires` conjunct | `cerastes cannot tell which buffer holds this string (the argument is not the caller's own string parameter, a named array, a range parameter of the caller's contract or a pointer local tied to one of them: M8, record 0075 item 6)`, with a `: <reason>` suffix for the specific sub-case (`the range atom of "p" is guarded`, `the pointer "q" is assigned`, `p - i`) | M8 |

### 4.2 The accepted shapes, what the encoder hands the VIR, and the identification

The encoder keeps the argument `args[k]` exactly as built (the lowering binds it once) and adds one record per string
parameter, `StringArg { Kind kind; const Expr* root; }` (name and place are the il-analyst's: section 6), where:

| case | identification (positive, in this order) | kind, root handed over | what the lowering derives (for the il-analyst's file) |
|---|---|---|---|
| (ii) own string, as is | `Local v`, `v->is_param_copy`, `!v->address_taken`, the **caller's** parameter `v->param_index` holds a string atom (`vir::string_atom_of(*cx_.fn, idx)`: the caller's `requires` is already read) | `OwnParam`, root = `b_.formal(*cx_.fn, idx)` | `sl_p`; no row (offset 0) |
| (ii) own string at an offset | `ElemAddr(Local v ..., ix, Add or Subscript)` with `v` as above; `ElemForm::Sub` is C5 | `OwnParam`, the same root; the encoder does **not** hand `ix` | `sl_p - (offset_of(t) - offset_of(p))`, row `0 <= offset_of(t) - offset_of(p) && offset_of(t) - offset_of(p) <= sl_p`, `t` the bound argument |
| (iii) named array | `ElemAddr(AddrOf(var) or GlobalAddr(g), ix, Add or Subscript)` (or the decay: `ix` = 0), `var`/`g` of **array** type whose element is a character VIR type (`vir_character_type`, not an array of arrays), the variable not a member, not a compound literal, not a read-only block (C2) | `Array`, root = the `AddrOf`/`GlobalAddr` node (its array length N is the type's) | `end = N`, ghost `str_fz_<field>(block_of(t), offset_of(t), N) - offset_of(t)`; the field from the argument's pointee type |
| (iii) range parameter | `Local v` or `ElemAddr(Local v ...)` of a parameter copy whose **caller** `requires` holds a **top-level, unguarded, offset-free** `ReadsRange` or `OwnsRange` atom (not a string atom) over `Formal idx` (a string atom on it is case (ii)); the encoder finds the atom node by scanning `cx_.fn->requires_` through `vir::contract_atoms` (guards empty, `vir::range_offset_is_zero`) | `RangeParam`, root = that atom node (the `Expr` `Kind::Atom`; its `a` is the formal and `b` the count) | `end = offset_of(p_entry) + count`, the same ghost; the count is the atom's own expression over entry formals |
| (iv) pointer local, never assigned | `Local q`, `q->is_param_copy` false, `!q->address_taken`, `!q->owning`, `!q->ref_to_uninit`, `!q->compound_literal`; **`cx_.str_roots[q]`** exists, recorded when `q` was declared: the declaration's initializer `x` (the `initializer(...)` function, where `b_.decl(var, x, ...)` is pushed) was itself identified by the rules above (any of (ii), (iii), or (iv) of an earlier local), root and kind copied. After the body (`settle_string_params`): no `Assign` or `AssignE` writes `q` | the **root's** kind and root | the root's rule at `offset_of(q)` (the bound argument is `q`'s value) |
| (iv) walking copy (0065 item 13) | as the previous, but every write to `q` after the declaration is a statement-level `Assign(q, ElemAddr(Local q, ix, Add, Sub or Subscript))`, i.e. what `q++`, `q--`, `q += i`, `q -= i` build (`kPointerUpdates`); anything else assigning `q` is C5 with `the pointer "q" is assigned` | the root's | the same |

Notes.
- `cx_.str_roots` (a `std::map<const vir::Var*, StrRoot>` in `Ctx`) is filled at the declaration of a pointer local with an
  initializer, so a local initialized from a local chains (each lookup is one step; no cycle is possible: a variable is
  declared before it is used). A local declared without an initializer, or by a later assignment `q = p;`, has no entry:
  C5 (`the pointer "q" has no declared root`).
- The "assigned" test after the body needs the set of VIR variables written (`scan_assigned` in `vir.cpp` computes it for
  `assigned_params` and is not exported), and for (iv)-walking the shape of each write. Either `vir` exports
  `assigned_vars(const Function&)` plus a step classifier (il-analyst), or I walk `Stmt`s in `encode.cpp` (a 40-line
  helper). Tell me which (section 6, N4). The check is made **after** the body, so the diagnostic is reported at the call
  (the position is stored with the pending call: `Ctx::StrLocalUse {var, at}`, as `StrictPass`).
- (iv)-walking is built only if the il-analyst agrees to the backstop in `check.cpp`; otherwise it is refused (C5) and
  pinned, and the plan's consumer list is unaffected (a walking-pointer `strlen` is a user function with the term in its
  invariant, not a call). It costs one pin either way. Recommendation: build (iv)-never-assigned, refuse (iv)-walking
  (*deviation D5*): item 6 (iv) names both, I need the owner-of-Part-B's word.
- The share lent is the range call's (0060 item 6) and `owns` needs `write` (record 0075 item 6 last sentence): not the
  encoder's; `contract_has_atom(*f, true)` and `spell_range_arguments(args)` run unchanged **provided the string atom
  counts as a range atom** (section 6, N2), so the call's unsequenced rows (0060 item 10, 0039 item 4) and the message
  spelling of the argument apply to a string argument with no new code.
- Callee with two string parameters (`strcmp(a, a)`), or a string and a range over one buffer: separation rows are the
  lowering's (item 8 of 0060).

### 4.3 The order of evaluation: how the argument and the ghost come from one state

1. The encoder builds `args[k]` (a pointer **value**: `Local`, `ElemAddr` of a local, formal, array address or
   `GlobalAddr`; no read of memory is in any accepted shape, because a `Load` is C5) and the `StringArg` root (a formal, an
   array variable, a `requires` atom: constants of the caller's frame; none is a heap read). It hands over **no index, no
   offset, no length**; nothing is recomputed from the source expressions. In particular `f(p + i, i++)` or `f(p + i, g())`
   with `g` writing a global `i` cannot make the ghost use another `i` than the argument did: the ghost is derived from the
   argument's value after that value is bound.
2. The lowering (il-analyst) binds `args[k]` to one temporary `t` before the call (0060 item 8's "bound to locals") and
   derives every ghost operand from `t` (`offset_of(t)`, `block_of(t)`), the caller's immutable formals (`sl_p`,
   `offset_of(p)`) and the type's constants. The one heap-dependent term, `str_fz(B, i, hi)`, is applied in the same
   statement sequence as the callee's atom rows, with no statement in between; its precondition and the callee's rows are
   checked in that state. **The guarantee I ask the il-analyst to write down and the auditor to attack: "ghost =
   function(bound argument, caller's formals, type constants, heap at the call)", and the heap is read exactly at the call.**
3. An alias written between the argument's evaluation and the call (`f(buf, g(buf))`, `f(buf, buf[2] = 0)`): the argument
   is a pointer, unchanged; `str_fz` and the rows read the cells at the call; and a call whose callee holds a range beside
   another memory access in one full expression gets 0039 item 4's `unsequenced` rows (0060 item 10), which a string
   atom's range triggers through N2. A write in an *earlier* statement is simply part of the state the proof sees.
4. The soundness backstop is section 0: even a wrong ghost cannot verify a wrong program.

## 5. Deviations from the plan's §1, for the orchestrator (each is refused and pinned, nothing is built)

- **D1** A string atom under a guard / not a top-level conjunct: refused (A8). Record 0075 item 3 does not mention
  guards; without a guard rule the ghost `sl` is unconstrained where the guard is false and `cerastes_strlen` becomes
  ambiguous. Home M8.
- **D2** `cerastes_strlen` as an element index (`s[cerastes_strlen(s)]`, `s[cerastes_strlen(s) - 1]`), as a range atom's
  offset, and as an argument of a `pure` function's application (`__vlibc_bytes_equal(s1, s2, 0, cerastes_strlen(s1))`):
  not in item 4's list, refused (T5). The third is **Part V's own need** (item 14's `strcmp` and `memcmp`); the first is
  the natural spelling of S61's hints and of "`strcpy`'s `ensures` restates `dst[cerastes_strlen(src)] == 0`" (item 6
  (iii)). **Question Q1 (blocking nothing in Part B):** build them in Part V? They need only that the term is a pure Int
  formal; the cost is the two consumers' acceptance and a pin each.
- **D3** String atom beside any other atom, marker, `owning` or `restrict` on its parameter (A9); item 3 says "no other
  atom" and I extend it to markers (a `must_init` string would contradict the value rows).
- **D4** The array member and the matrix row as an argument (C4): M8, the owner's 2026-12-14 answer.
- **D5** (iv) walking copy: see 4.2. **D6** a range parameter whose atom has an offset (`reads_range(p + 1, n)`) or is
  guarded: C5 (the atom is read, the encoder can hand it over, the lowering's `range_offset` is the il-analyst's cost).
- **D7** `check.cpp`'s backstop of A9/A10/T1/C-shapes is the il-analyst's (section 6).
- **Q3** a `requires` string atom with no `ensures` partner is accepted (the callee keeps the share; the caller's cells
  never come back: sound, incomplete, as for range atoms). The alternative is to refuse it (M8) as an unusable contract.

## 6. What the encoder needs of `part-b-vir.md` (the il-analyst's), N1 to N7

- **N1** `Expr::Kind::StrLen` (`a` = a `Formal`, type `size_t`), `Builder::str_len`; `reads_heap` false; `count_expr_ok`-style
  walkers must see it as a pure leaf (the encoder's own `count_expr_ok` gets a `StrLen` case that is used only through
  T5/T6).
- **N2** The string atom as a range atom: `AtomKind` stays `ReadsRange`/`OwnsRange` with a flag on the Atom node (or a
  second kind that `is_range_atom` also answers true for), so `contract_atoms`, `contract_has_atom(*f, true)`, partner
  matching (`ensures` pairs with `requires`: both counts are `StrLen(p) + 1`, structurally equal), `atom_parameters`,
  separation rows and unsequenced rows apply; accessors `vir::string_atom_kind(const Expr&)` and `vir::string_atom_of(const
  Function&, int param) -> const Expr*`. If a new `AtomKind` is chosen instead, `encode.cpp` has `switch (atom->atom)`
  at two places (the `spelling` lambdas, `-Wswitch`) and 26 `is_range_atom`/`ReadsRange` uses to review.
- **N3** The call node carries, per parameter, `StringArg {kind in {OwnParam, Array, RangeParam}, root}` (4.2); a Builder
  overload of `call` taking it; `check.cpp` checks each: `OwnParam` root a `Formal` of a string-atom parameter of the
  enclosing function and the argument an `ElemAddr` chain of `Local` of that parameter; `Array` root an `AddrOf`/`GlobalAddr`
  of an array of a character type; `RangeParam` root a non-string range atom of the enclosing function's `requires`, the
  argument `ElemAddr` chain of its formal's copy. **I would rather the lowering take offsets from the bound argument
  (4.3); if you need `ix`, say so and say why.**
- **N4** `vir::assigned_vars(const Function&)` (the set of Var ids written by `Assign`/`AssignE`; `scan_assigned` exists
  unexported) and, for (iv)-walking, a classifier of a write as "a step of itself". Otherwise I write the walk.
- **N5** The backstops in `check.cpp` for A8, A9, A10 (a string parameter assigned/address-taken), T1 (operand a Formal
  with a string atom, before the term is used), T6 (count forms), and a `StrLen` in a pure body, a quantifier function, a
  `check` outside the measures item 4 lists.
- **N6** A string parameter counts for `holds a range` wherever `ReadsRange`/`OwnsRange` do (loop places over the
  entry range, `cerastes_old` under a binder over it, the `restrict_backed` rule must **not** accept it: `restrict` on
  a string parameter is refused by A9 via `Param::is_restrict`).
- **N7** What the lowering must never assume at a call: the ghost, the root, the block or the end. Every row of the
  callee's atom is exhaled (section 0).

## 7. Tests the refusals above need (one pin each; the test-mutator-b's list is the authority for names)

A1 (invariant), A1b, A2, A3 (local; global; result; member; cast), A4 (`int *`; `wchar_t *`), A5, A6, A7 (pure; lemma), A8
(guard), A9 (with `reads_range`; with `owning`; with `must_init`), A10 (assigned; address-taken), A11 (no partner; other
kind), T0, T1 (local; no atom), T1b (before the atom), T3, T4 (pure body), T5 (index; offset; `owning(n)`; pure
application), T6 (`2 * cerastes_strlen(s)`; `cerastes_strlen(s) * n`), C1 (literal; literal + 1), C4 (member array), C5
(loaded pointer; `?:`; `p - i`; assigned local; `char *` with `reads(*p)`; a guarded range atom). Each of items 3, 4 and 6
that is built has its must-verify and must-fail through the test-mutator's list.
