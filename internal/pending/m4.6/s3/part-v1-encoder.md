# V1 encoder design: shape (B) (record 0075 item 12), `restrict` on a trusted library declaration (item 13), what item 14's contracts need

Author: edg-backend-v1, 2026-12-16. Marks: [R] read in code or output produced this session (file:line or command), [I] inferred, [B] to confirm when built.
Baseline: `31ca9b27`, line numbers of `src/backend/encode.cpp` (41879 lines) at that commit. No `src/` edit has been made. Probes: `build/m4.6/s3/edg-backend-v1/p/`
(`run.sh` = baseline binary, `runv.sh` = the m4.6-vlibc binary on the clone's working tree; both through the regeneration hook, no Silicon).

## 0. Outcome in five lines

1. Shape (B) is a THIRD value of the routine-level recognition that today stops at `recognize_heap_shape` (28322): a trusted routine whose signature has a
   `void *` parameter is (A), (D) or (B), and a (B) routine is **no longer skipped** by the run loop (41254-41264): it goes on to `check_signature` and
   `function_of` like `strlen`, with each `[const] void *` parameter (and a `void *` result) READ AS a pointer to plain `char` (VIR `Ptr(Int8 signed)`). Nothing
   else about the routine is special: the atoms, the quantifier, the helper calls and `__r == __p` are read by the existing readers on the VIR formals, which are
   `Ptr(char)`. The one new reader rule is the explicit cast of a `void *` parameter in a quantifier's or a helper's argument.
2. A call is an ordinary call whose `void *` arguments are first peeled: the argument node must be an `eok_cast` from a pointer to plain `char` (`ik_char`, any
   qualifier that the parameter has too) to the parameter's `void *`; the operand is what `expr` reads. Anything else is the new tag **`byte_range`**. The `void *`
   result is read only in two places (a discarded call; a conversion to a pointer to plain `char`); every other use is `byte_range`.
3. `restrict` (item 13) is accepted for a routine whose trust holds (`lib_trust(r).ok`, bodiless), by NOT setting `Param::is_restrict` (so VIR, its backstops and the
   string atom's "beside a marker" rule never see it) and checking after `encode_contract` that every `restrict` parameter of every declaration has a guard-free
   `requires` range, element or string atom. C++ gets the same through one member flag read by `vtype`/`row_pointer_vtype`. A user's `restrict` is untouched.
4. **No VIR (`check.cpp`) change is known to be needed**: a shape-(B) routine is an ordinary trusted function over `Ptr(char)` formals, and the user-code analogues
   of all six contracts (`char *` in place of `void *`, the helpers written in the unit) are accepted today by the encoder, `check_program` and the lowering in C23 and
   C++20 (`a1_analogs.c`, `a2_strcpy.c`: 457 lines of Viper written, hook exit 3 "Silicon did not finish") [R]. Everything the six contracts need beyond 12 and 13 is
   already built (section 3) except the one lift this session builds first (the 597 converse `ensures`) and the header's `(size_t)0`.
5. The encoder's shape (B) test is **stricter than `scripts/vlibc_contracts.py`'s** (section 5 lists every difference): anything the encoder accepts, the script accepts.

## 1. Item 12: shape (B)

### 1.1 Where it sits

`mentions_void_pointer(r)` (28177) is true for any routine with a `void *` (any depth) result or parameter. Run loop (41254-41264) today:
`if (body == nullptr && mentions_void_pointer(r)) { if (lt.has) { if (lt.ok) recognize_heap_shape(r); continue; } }`.

New: `recognize_heap_shape` keeps its name and its caller; its first step becomes a dispatch on the SIGNATURE (positive, disjoint by construction):

| signature | shape | tried |
|---|---|---|
| no `void *` parameter, result `void *` | (A) | as today |
| exactly one `void *` parameter, result `void`, no `ensures` | (D) | as today |
| at least one `[const] void *` parameter, anything else | (B) | new, `recognize_byte_shape(r)` |
| anything else with `void *` (a result `void *` with no `void *` parameter and a non-integer parameter, `void **`, ...) | none | today's internal error, same text |

(B) and (A) are disjoint (a (B) routine has a `void *` parameter, an (A) routine has none); (B) and (D) are disjoint ((D) has no `ensures`, (B) exactly one).
Today's (A) message "a parameter that is not an integer" was the answer for a `void *` parameter beside a `void *` result; after the change that routine is a (B)
candidate and its failure message is today's internal-error text plus ", and not (B): <reason>" (the same shape the script's `void_pointer_problem` has). No test
pins these texts (grep of `tests/`, `scripts/`: none) [R].

The run loop becomes `if (heap_shapes_.count(r) != 0U || lt not ok / failed) continue;` and **falls through when `byte_shapes_` has `r`**: a `std::map<a_routine_ptr,
ByteShape>` filled by `recognize_byte_shape` (`ByteShape`: per parameter `bool void_param`, `bool is_const`, `bool owned` (an `owns_range` atom); `bool void_result`).
Fall-through is safe because everything after the block (`check_signature`, the forced `function_of` for a routine with a marker: `memcpy`, `memset`, `strcpy` have
`must_init`, 41375-41378) is what `strlen` and `strcpy` already get. Recognition always precedes its consumers: it runs at the routine's own turn before its
`check_signature`, and a call is encoded in `encode_body`, after the loop (41383-41386) [R]; `byte_shape_of(r)` is a plain lookup.

### 1.2 The exact test (`recognize_byte_shape`), positive identification

All of the following, else `fail(reason)` (the internal error, exit 3, once per routine):

1. prototyped, no ellipsis (as (A)); `lib_trust(r).ok`, no body (the caller already ensured).
2. **Result:** exactly `void *` (one level, the pointer unqualified except `restrict`, the pointee not qualified), or an integer type of the script's list (below).
3. **Each parameter:** exactly `void *` or `const void *` (one level, the pointer itself unqualified but for `restrict`, the pointee `void` with at most `const`), or
   an integer type. **Integer type** = `tk_integer`, not an enumeration, not `bool`, `int_kind` in {char, signed/unsigned char, short, int, long, long long and their
   unsigned forms}: not `wchar_t`, `char8_t`, `char16_t`, `char32_t`, bit-precise (the script's `_INT_TYPE`: `size_t` or `[unsigned |signed ]char|short|int|long|long long`).
4. At least one `void *` parameter.
5. **Contract:** `contracts_of(r)` holds exactly one `requires` and exactly one `ensures` (with a result binder) and no `decreases` (as (A)'s counting).
6. **Markers:** `markers_[r]` holds exactly the `must_init` markers, on exactly the `void *` parameters that have an `owns_range` atom (below); no `owning`,
   `ref_to_uninit`, `not_invalidating` (`owning_`, `not_invalidating_` empty); no function marker (`has_function_marker(r)`, the `result_uninit` flag of (A)).
7. **Atoms.** Flatten each clause on `eok_land` (after `heap_peel`); a *conjunct* is a node of the flattened list. For each `void *` parameter `k`: exactly one conjunct
   in the `requires` and exactly one in the `ensures` that is `heap_call(c, "cerastes_owns_range"|"cerastes_reads_range", 2)` (`heap_call` at 28245 already tests the
   callee by name and `declared_in_cerastes_header`) whose first argument is `heap_param_ref(..) == param k` and whose second is a parameter reference to an integer parameter;
   the two atoms have the same kind and the same size parameter; a second atom naming `k` anywhere in either clause (at any depth, found by the walk of 8.) is a failure.
   `must_init` on `k` iff the atom is `cerastes_owns_range`. The atom's first argument is the bare parameter (no cast: the atom reader refuses a cast already, 19296).
8. **Every other mention** of a `void *` parameter in either clause: a walk over the whole clause tree (`operands_of`, call arguments; an `enk_param_ref` whose
   `interpret_param_ref` is parameter `k`) where each reference must be in the *allowed set* built from: (a) the first argument of the atom of 7.; (b) the operand of an
   **explicit** `eok_cast` (`!compiler_generated`; C cast, `static_cast`, and in C++ the `(const char*)` function-style cast: one node) whose type is pointer to plain
   `char` (`skip_typerefs`, `int_kind == ik_char`), pointee qualifiers equal to the parameter's own (`const` iff the parameter is `const void *`, never `volatile`),
   and that cast node is a direct argument of a call of `cerastes_forall` (`spec_fn(callee) == SpecFn::forall`) or of a pure function whose name starts `__vlibc_`
   and that is declared in a library file; (c) for a `void *` result, the right operand of **exactly one** conjunct `__r == <param k>` of the `ensures` (binder on the left,
   `heap_operation(c, eok_eq, 2)`, k an owned parameter). Any other reference (`__p == NULL`, `__p[0]`, a cast with other qualifiers or to `unsigned char *`, a cast
   outside a quantifier or helper argument, the parameter alone as a helper argument) is a failure with its text.
9. A `void *` result needs the conjunct of 8 (c); an integer result must not have one.

The result is `byte_shapes_[r]`; `heap_shapes_` stays empty for it, so `heap_shape_of(r)` (23232, 23570, 30437) stays null and no allocation or typed-view code ever sees it [R].

### 1.3 Reading the parameters and the result as `char`

Two `VType` bypasses (the only places a `void *` of a routine's own type reaches `vtype`): `check_signature` (5674: the result at 5692, each parameter in the loop at 5738)
and `function_of` (8634: the result at 8667's `ret`, the parameters at 8700). A helper `std::optional<VType> byte_vtype(a_routine_ptr r, a_type_ptr t, size_t param_or_npos)`:
if `byte_shapes_` has `r` and `t` is that parameter's (or the result's) `void *`, it returns `ok`, `t = prog_.pointer_to(Type::integer(prog_.int_type("char", targ_char_bit, plain_char_signed)))`
where plain `char`'s width and signedness come from `targ_char_bit` and `int_kind_is_signed[ik_char]` (as `vtype`'s integer case, 5084-5094; today `signed char` interns to
the same `IntType`, so `Ptr(char)` equals the VIR type of a `signed char *`: the plain-`char` test is therefore on the EDG type, section 1.4), `name` = `render_type(t)`
(`const void *`, for the messages and `c_type_name`), `restrict_q` false. Every other parameter goes through `routine_vtype` as today. `param_reference` (the
`__dest` of a contract) reads `cx_.fn->params[k]` (the VIR formal), not the EDG type [R: 17900-17955 region, `param_reference`], so atoms, `__r == __dest` and the quantifier
arguments see `Ptr(char)` with no further change. `range_pointee_ok` sees an integer pointee; `is_const` for `owns` is computed from the EDG node type (19290), so
`owns_range` of `const void *` is refused by the existing text. `pointee_qualifiers_differ(__r, __dest)` (18150) compares `void *` with `void *`: equal.

### 1.4 The explicit cast in a helper's or quantifier's argument (P93 F3)

Two readers read written arguments: the quantifier's (`forall_site_read`, 22265-22420) and a `pure` function's application (12337-12430). Each computes
`use = peel_one_generated_cast(written)`, tests the type (`forall_argument_type_ok(pm.il, use->type)`, 21736: the cast's type `char *` against `const char *` passes:
`qualifiers_only_added`), and then `x = expr(use)`, where an explicit `eok_cast` void*->char* would reach `pointer_conversion` (23218) and be refused (a conversion that is not
an added qualifier). New, in both, right after the type test and before `argument_form_node`:

`use = byte_cast_operand(use)`: when `cx_.contract`, `byte_shapes_` has `cx_.routine`, and `use` is exactly the cast of 1.2 8. (b) (explicit, plain `char` pointer, the parameter's
qualifiers) over a parameter reference to a `void *` parameter of `cx_.routine` (operand taken with `heap_peel`), return the operand; else return `use` unchanged (and the
ordinary refusal applies). It is NOT done in `pointer_conversion` itself: that would accept the cast in `((char*)__dest)[0]` and in every other contract position, which the
script does not (and 1.2 8. would have refused before). The result `Formal` has VIR type `Ptr(char)`, equal to the helper's parameter type, so `x->type != pm.type` (22388)
and `a->type != pty` (12434) pass. C (implicit conversion, no cast) is refused by the same tests as `forall_argument_type_ok(const char *, void *)` is false: the shim writes the cast in both languages (its comment says so) [R: string.h e2e4f6f].

### 1.5 At a call

In the call handler (23570, after `heap_shape_of`): `const ByteShape* bs = byte_shape_of(callee)`; `callee_for_call` is unchanged (`lib_trust(callee).has` -> `function_of(callee, false, at)`).
In the argument loop (23660), before `allow_enum_conversion(ops[i])`, for each `void_param` index: `byte_argument(callee, i, ops[i])` returns the node to read, or reports `byte_range` and
the loop sets `ok = false` (as the string-literal case does). `ops` is read through a local vector copy in which element `i` is replaced.

`byte_argument(node)` (all positive):
1. `node` is an `enk_operation` `eok_cast` (compiler generated or written: P93 (c), every C and C++ conversion form is this node with both types named) with one operand,
   its type a pointer to `void`/`const void` (the parameter's). Else `byte_range`: "the argument for `<param>` of `memcpy` has type `<T>`: a `void *` byte range takes a pointer to plain `char`
   converted to `void *` (a `void *` variable, a `void *` result, a null pointer constant or any other expression of type `void *` has no known pointee: M8)".
2. The operand's type (`skip_typerefs`) is a pointer (not a reference) whose pointee, typedefs skipped, is `tk_integer` with `int_kind == ik_char` (plain `char`, not `signed char`,
   `unsigned char`, `char8_t`, `wchar_t`, `bool`, an enumeration, a structure, a pointer, `void`). Else `byte_range`: "... has type `int *`/`unsigned char *`/...: a pointer to anything but plain `char` (M8)".
3. No qualifier discarded: operand pointee `const` implies the parameter `const`; no `volatile`/`_Atomic` (the operand's `vtype` refuses those too, with its own text). Else `byte_range`.
4. Return the operand; `expr(operand)` then yields a `Ptr(char)` Expr read by every existing rule (array decay, `p + i`, `&a[i]`, a parameter, `(char *)malloc(n)` as item 16's counted view).

What each shape in the brief gets [R for the IL claims: P93 report 3 section 4 (c)]:
- a `void *` variable or any `void *` typed expression with no cast: no `eok_cast` -> `byte_range` (rule 1). Such a variable cannot exist otherwise: `void *` locals are `unsupported_type`.
- `(char *)ip` (a `char *` made by a cast from `int *`) passed as the argument: rules 1 to 3 pass (the operand's type is `char *`); `expr(operand)` then reaches `pointer_conversion` and is refused by
  the existing rule for a conversion that is not an added qualifier (`unsupported_expression`, M7: access through a character type, 0028 item 1). Not `byte_range`: the argument type IS plain `char`.
- `int *` or `unsigned char *` or `signed char *` passed directly: `byte_range` (rule 2).
- a string literal: item 10's (Part C) refusal as today.

**The result.** A call whose callee has `void_result` is read only if its node is in a new set `cx_.byte_call_ok` (next to `struct_call_ok`, 292): inserted (i) in `expression_statement`
(35673: where `struct_call_ok.insert(e)` already stands for `f();` and `(void)f();`) and (ii) in `pointer_conversion` (23218), in a new branch before the `HeapShape` one: the node is an `eok_cast` void*->T*
whose operand is `direct_callee(operand)` with a byte shape and `void_result`; `T` must be plain `char` (`ik_char`), pointee qualifiers: `const` and nothing else may be added, no `volatile`;
then insert the call and return `expr(operand)`, a `Ptr(char)` Expr (a C++ `static_cast`, a C cast and C's implicit conversion are all this node). In the call handler, a callee with
`void_result` and a node not in the set: `byte_range` "the result of `memcpy` (a `void *`) is used other than discarded or converted to a pointer to plain `char` (a comparison, an argument, a `void *` variable, a
conversion to another pointer type: M8)". Used as a comparison operand (`memcpy(d,s,n) == d`), as an argument of another byte call, `return`ed or stored: all refused, no other site needs to know.
A conversion to `unsigned char *` or `int *`: the same message.

## 2. Item 13: `restrict`

### 2.1 Every site that refuses a `restrict` parameter (found; [R] with the code lines)

C (`restrict` keyword):
- (C1) `vtype` 5170-5177: `restrict_q = true` when the language is C and `allow_restrict`; else `unsupported_type "(a restrict-qualified pointer)"`. `row_pointer_vtype` 710-719 likewise.
- (C2) `function_of` 8734-8737 (a parameter whose merged type has it) and 8744-8752 (ANY declaration of a bodiless routine, via `declared_restrict_params` 5626-5671, which reads every declaration's own written type) set
  `Param::is_restrict` and push the index into `restricted`; 8803-8817 reports `unsupported_annotation` (at `at`, once per routine, naming every such parameter).
- (C3) VIR backstops that refuse a parameter with `is_restrict`: `check.cpp` 1541, 1856, 1918, 1944, 2481, 3434, 5221, 8764, 9790 (and `encode.cpp` 10960, 11165, 20312 on the Function the encoder built).
  Of these, 20312 is the string atom's "beside a marker (restrict)" error that `strcpy` hits today (vlibc-owner §C row 5).
C++ (`__restrict`, an extension):
- (P1) `vtype`/`row_pointer_vtype` refuse at once when the language is not C (`unsupported_type`), whichever declaration carries it, at `check_signature`'s parameter loop (5738, via `routine_vtype`) when the merged type has it;
- (P2) `check_signature` 5822-5840: for a bodiless routine, each `declared_restrict_params(r)` parameter is re-read with `TQ_RESTRICT` added -> `vtype`'s refusal. This is the one that fires for `strcpy` in C++ (glibc's first declaration has `__restrict`, the shim's has none; the merged type has none)
  and reports at the shim's declaration (`string.h:72`), for every translation unit, called or not.
Not about trusted library routines (stay as they are): 10069 (a predicate's parameter), 11397 (a `pure` function's), 21836 (a quantifier function's).

### 2.2 Which declaration's qualifiers the encoder sees

The routine's merged type (`x->param_type_list`, from `routine_supplement(r)`) carries a parameter's top-level `restrict` only when EVERY declaration has it (0064 item 19; C++ the same); for `strcpy`/`memcpy` glibc's first declaration has it and the
shim's redeclaration does not, so the merged type has none and the only complete reading is `declared_restrict_params(r)` over `r->declared_type` and every `ents_->secondary_decls[r]` entry. Item 13's rule is therefore stated on that set.

### 2.3 The acceptance

Condition `lib_restrict_ok(r)`: `lib_trust(r).ok`, bodiless (`function_of` has `lib != nullptr`; `check_signature` has `ours && body_scope(r) == nullptr && lib_trust(r).ok`). Then:

- **C++:** one Encoder member `bool restrict_lib_ok_`, set by an RAII guard around the parameter loops of `check_signature` and `function_of` when `lib_restrict_ok(r)`, read in `vtype` and `row_pointer_vtype`:
  `if (!allow_restrict || (il_header.source_language != sl_C && !restrict_lib_ok_))` (5171, 714). The P2 loop (5822-5840) is skipped when `lib_restrict_ok(r)`. A user's declaration or definition never sets the flag, so (P1) and (P2) stay for it.
- **C and C++:** in `function_of`, `restricted` becomes two lists: for `lib != nullptr` the indices go into `lib_restricted` and `Param::is_restrict` is **not set** (8734-8737, 8744-8752). So `check_marker_atoms`, the string atom's rule (20312), `contract_has_marker` and every VIR backstop see no restrict. After
  `encode_contract` (8790), if nothing was rejected during it: `vir::contract_atoms(*f)`; each index `k` in `lib_restricted` must have a site that is in the `requires` (`!in_ensures`), `guards.empty()`, whose atom kind is `Owns`, `Reads`, `OwnsRange` or `ReadsRange` (string atoms are range atoms with `string_atom` set: `strcpy`'s `__src`) and
  whose `atom->a` is `Formal(k)` with no offset (`range_offset_is_zero`). Else `unsupported_annotation` at `at`: "the parameter `X` of "strcpy" is `restrict` and no atom of vlibc's contract names it: a `restrict` parameter of a library routine is accepted when every such parameter is named by an atom of its contract (decision 0075 item 13)". (`Live` and `OwnsBlock` do not count: they name no element.)
- What `restrict` then demands follows from the atoms (item 13's text): [I] the routine touches only the memory its atoms name, an `owns` atom needs full permission and a `reads` atom a positive fraction of cells, so a caller cannot hold one owned cell under two atoms of a call (`memcpy(d, d + 1, n)` fails the permission rows); with `n == 0` no element is named and none is accessed. No new axiom, no `inhale` (invariant 4).

A user's `restrict` stays refused in both languages (the tests `restrict_reject*.c/.cpp` keep their verdicts [I: to be run in the build report]). `memcpy`, `memset`, `strcpy` in glibc are the only declarations with `restrict` among the six (P93 (b)); `memcmp`, `strlen`, `strcmp` have none.

## 3. What item 14's contracts need beyond items 12 and 13 (each checked)

| Need | Status |
|---|---|
| `cerastes_strlen(s)` as an element index (`__dest[cerastes_strlen(__src)] == 0`) and in a count `+ 1` (`owns_range(__dest, cerastes_strlen(__src) + 1)`, the quantifier's last argument) | accepted today: `a2_strcpy.c`, C23 and C++20 (user analogue, `char *`, `strlen(s)` in `requires` and `ensures`) [R] |
| five-parameter `__vlibc_byte_same(k, a, b, i, n)` with the lower bound; `cerastes_forall(f, a, b, (size_t)0, n)` | accepted: `a1_analogs.c` [R]. **`0` (an `int`) is refused**: `forall_argument_mismatch` ("argument 3 has type int, but the parameter has type size_t", `forall_site_read` 22265: the written type is compared, a generated cast peeled, a written one never: P80 (e)) [R: vlibc-owner §A.2]. The header now writes `(size_t)0` (clone `fd179cd`; `(size_t)0` folds to a `size_t` constant, accepted by `a1_analogs.c`). No encoder change; a user's `cerastes_forall(f, p, 0, n)` keeps its refusal (pinned). |
| `cerastes_forall` over a `void *`-read parameter | 1.4 |
| the helpers' bodies in the shim (`CERASTES_PURE`, recursion with `decreases n - i`, the converse `ensures`) | P93 (e) accepted bodies; the converse `ensures` (`r || !forall(...)`) is the 597 lift, built first; `CERASTES_PURE` in a header under `cerastes verify`: accepted (the shim directory is in `library_dirs`: `is_system_file` returns false for it, verify_config.cpp:128-135) [R] |
| the `vlibc_` twins | the same shape and names (`vlibc_names.inc` lists all 21); reserved-name logic unchanged |
| `(__r == 0) == __vlibc_bytes_equal(...)` (bool == bool through an int `==`) | accepted: `a1_analogs.c` `my_memcmp` [R] |
| the int result of `memcmp` / `strcmp`, `int __c` of `memset` with `-128 <= c <= 255` | accepted: `a1_analogs.c` [R] |
| `must_init` beside `owns_range` (and beside the partner `owns_range` in the `ensures`) on `char *` | accepted: `my_memcpy`, `my_memset`, `my_strcpy` [R]; on a `void *` parameter it is allowed for a library routine already (6216: `tk_void && !lib`) |
| `<cstring>` (C++), `std::memcpy` | `std::memcpy` is `using ::memcpy`, one entity; `cerastes verify` with `#include <cstring>` shows no `spec_marker_in_system_file` (the vlibc-owner's p4 outputs for every `.cpp`: grep [R]; their report 2). Only the header-check configuration refuses it. **No design needed.** |
| `-D_FORTIFY_SOURCE` (P93 (b): no driver change) | still holds [R]: `-D_FORTIFY_SOURCE=2` is refused by the driver (exit 2, `f2_plain.c`); a program that `#define`s `_FORTIFY_SOURCE` and `__OPTIMIZE__` itself: `memcpy`/`memset` get `annotation_reserved_library` ("a contract ... beside another source of contract or a body": glibc's inline body), `strcpy` gets `call_without_contract` (`f1_fort.c`) [R]. Item 13's acceptance needs `lib_trust(r).ok`, which that body prevents, so the fortified forms stay refused. |

## 4. What `check.cpp` needs (for the il-analyst)

Known to be needed: **nothing for shape (B) or for `restrict`.** A shape-(B) routine is a VIR trusted function with `Ptr(Int8)` formals, range atoms, `must_init` on the owned ones, `forall` over a helper in the `ensures` and `Result == Formal(k)`; the
`a1`/`a2` analogues pass `check_program` and the lowering [R: the Viper is written, 457 lines for `a1_analogs.c`]. `Param::is_restrict` is never set by V1, so the backstops 1541, 1856, 1918, 1944, 2481, 3434, 5221, 8764, 9790 stay exactly as they are. To watch (not requirements) [I]:
1. a method's `c_type_name` for a byte parameter is `const void *`/`void *` (messages only);
2. the call's `Call` node carries `Ptr(char)` arguments built from `eok_cast` operands; the counted view of item 16 (`(char *)malloc(n)`) is the only argument that arrives with a view function's result;
3. a string atom on `strcpy`'s `__src` beside `owns_range` on `__dest` of the same routine (two parameters, one atom each): the "one atom per parameter" rule is per parameter;
4. the lint (item 18): no new rule: a shape-(B) method and the helpers are ordinary.
If the build shows a VIR error the list becomes a list of rows; V1 has no row to propose.

## 5. The script and the encoder accept the same set (the orchestrator's (a))

Script = `scripts/vlibc_contracts.py::byte_range_problem` (read: lines 536-725, uncommitted edit in this worktree) [R]. The encoder's test (1.2) is the script's, restated on the IL, plus the differences below (each makes the encoder stricter, none looser):

| # | Script | Encoder | Direction |
|---|---|---|---|
| 1 | an atom may stand anywhere in the clause text (regex) | the atoms and `__r == __p` must be top-level `&&` conjuncts | encoder stricter |
| 2 | `__r == __p` as text, the binder first | `heap_operation(eok_eq)` with the binder as the first operand, the parameter the second | same text; the IL form of `__p == __r` is refused |
| 3 | a cast is blanked where the enclosing callee is `cerastes_forall` or `__vlibc_*` (by name text) | the cast must be an explicit cast node that is a direct argument of a call of the `cerastes_forall` entity or of a `pure` function named `__vlibc_*` declared in a library file | encoder stricter |
| 4 | the cast text must be `(char*)`/`(const char*)` with the parameter's `const` | the cast's type is pointer to plain `char` (`ik_char`) with the parameter's pointee qualifiers; `(signed char*)` or a typedef of `unsigned char` is refused | same |
| 5 | integer parameter and size types by the `_INT_TYPE` regex | `int_kind` list of 1.2 item 3 | same set |
| 6 | no `restrict` text in the shim's declaration | `restrict` on the (platform's) declarations is item 13's, independent of shape | none (the script never sees the platform's declaration) |
| 7 | `CERASTES_MUST_INIT` text exactly under `owns_range` | `markers_[r]` is exactly the `must_init` set of the owned parameters, and no other marker kind anywhere | same; encoder also refuses `ref_to_uninit`/`owning` on a routine whose script text had none |
| 8 | helpers' bodies and groups are the script's helper rules | the encoder reads a helper like any `pure` function (record 0062); it does not require the `__vlibc_` pattern except at 1.2 8. (b) | the script is stricter there; the encoder never accepts what the script would pass less |
| 9 | the `ensures` starts `__r, ` | the `ensures` has a binder (`has_binder`) | same |

Everything in the script's list that the encoder cannot see (reserved identifiers in the groups, no comment inside, a unique helper name) is the script's alone; it is the gate at configure time (0046 item 4).

## 6. Every refusal kept or added

| Refusal | Tag / exit | Where | Message (shortened) | Home |
|---|---|---|---|---|
| a trusted routine with `void *` that is none of (A), (D), (B) | internal error, exit 3 (`lib_internal_error`) | `recognize_heap_shape` | today's text + ", and not (B): <reason>" | the script refuses the header first |
| a `void *` argument that is not a `char *` converted to `void *` | **`byte_range` (new)** | call, 1.5 rule 1 | "... has type `void *`: a byte range takes a pointer to plain `char` ..." | M8 |
| a pointer to anything but plain `char` for a byte range (`int *`, `unsigned char *`, `signed char *`, `char **`, a structure) | **`byte_range`** | call, rule 2 | names the type | M8 |
| a qualifier discarded (`const char *` for `void *`) | **`byte_range`** | call, rule 3 | | M8 |
| the `void *` result used other than discarded or converted to a pointer to plain `char` | **`byte_range`** | call handler, `pointer_conversion` | names the use | M8 |
| `char *` obtained by a cast from another pointer type, as an argument | `unsupported_expression` (existing) | `pointer_conversion` | existing text | M7 |
| a string literal as the argument | existing (Part C, item 10) | | | Part C |
| a cast of a byte parameter outside a quantifier or helper argument, or with other qualifiers, to `unsigned char *` | existing `pointer_conversion` refusal | contract reading | existing text | none (header cannot have it: the script) |
| `restrict` parameter of a trusted library routine not named by a guard-free `requires` atom | `unsupported_annotation` (new text) | `function_of` after `encode_contract` | see 2.3 | item 13 |
| a user's `restrict` (definition or declaration), C | `unsupported_annotation` (unchanged) | `function_of` | unchanged | M8 |
| a user's `__restrict`, C++ | `unsupported_type` (unchanged) | `vtype` | unchanged | M8 |
| a user's own `void *` parameter or result | `unsupported_type` "(a pointer to void)" (unchanged) | `vtype` 5207 | unchanged | M8 |
| `-D_FORTIFY_SOURCE`/`-D__OPTIMIZE__` | driver exit 2 (unchanged) | `edg_args.cpp` | unchanged | pinned (P93 (b)) |
| a program's own fortification macros | `annotation_reserved_library` / `call_without_contract` (unchanged) | | | pinned test (a golden `f1_fort.c` form: test-mutator) |

New tag: `CERASTES_DIAG(byte_range, error, "%s (record 0075 item 12)")` next to `string` in `src/backend/diagnostics.def` (after line 164), the `reject_byte_range(at, what)` helper beside `reject_string` (19996). Every `byte_range` row needs its rejected test (test-mutator's list `part-v1-tests.md`, priority A) and the doc's tag table (doc owner).

## 7. The paragraph for `internal/encoding.md` (section 8; written at the build)

> **Byte-range routines and `restrict` on a trusted library declaration (record 0075 items 12 and 13, M4.6 Part V).** `recognize_heap_shape` dispatches on the signature: (A) allocation (no `void *` parameter), (D) deallocation (one `void *` parameter, no `ensures`), and (B) a byte-range routine (at least one `[const] void *` parameter, one `requires`, one `ensures`, every `void *` parameter in exactly one range atom of each, `must_init` exactly on the owned ones; `byte_shapes_`). A (B) routine is read like `strlen`: `byte_vtype` reads each `void *` parameter and a `void *` result as `Ptr(char)`; the atoms, the quantifier, the helpers and `__r == __p` are read on the VIR formals; `byte_cast_operand` takes the one explicit cast of a byte parameter (to plain `char *`, the parameter's qualifiers) in a quantifier's or a helper's argument. At a call `byte_argument` takes the operand of the `eok_cast` to `void *` whose operand is a pointer to plain `char` (EDG `ik_char`: VIR interns `char`, `signed char` as one type, so the test is on the front end's type), or reports `byte_range`; the `void *` result is accepted when discarded (`expression_statement`) or converted to a pointer to plain `char` (`pointer_conversion`), via `cx_.byte_call_ok`. `restrict`: a routine with `lib_trust(r).ok` and no body does not set `Param::is_restrict` (C) and reads `__restrict` (C++, `restrict_lib_ok_`); after `encode_contract` each parameter that ANY declaration qualifies must have a guard-free `requires` range, element or string atom, else `unsupported_annotation`. A user's `restrict` is refused as before.

## 8. Open points and risks [B] (to be settled by the build and its probes)

1. [B] `cx_.byte_call_ok` insertion for `(void)memcpy(...)`: whether `expression_statement` reaches the call node after the `(void)` peel (the `voided` argument suggests it does); one probe each for `memcpy(...);`, `(void)memcpy(...);`.
2. [B] `comparison` for `__r == __dest` over the VIR `Result`/`Formal` (`a->type != c->type` false, `pointee_qualifiers_differ` false): the analogue `r == d` is accepted [R]; the `void *` typed EDG nodes are consulted only by `pointee_qualifiers_differ` (equal types).
3. [B] The platform declaration order in C++: `x->param_type_list` is the merged type; the primary declaration (glibc's) carries `noexcept(true)` and `__nonnull__`; P93 says no diagnostic [R], so no new risk is expected.
4. A call of a byte routine from a `pure` function, a lemma or an annotation is refused today by `reject_call_in_annotation`/the pure-body rules; unchanged.
5. Size: about 250 lines in `encode.cpp` (recognizer ~120, byte_vtype ~25, call ~70, result ~25, restrict ~40), 2 lines in `diagnostics.def`, no `check.cpp`. The recognizer's `contracts_of`/`heap_call`/`heap_param_ref` helpers exist (28224-28270).
