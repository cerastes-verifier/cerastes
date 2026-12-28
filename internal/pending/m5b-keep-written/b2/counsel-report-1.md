# Counsel report 1 (half B, session b2): C7's text before its code

**Five questions answered. C7 must change before the encoder starts. One matter goes back to you: a suspected unsound form in evaluated code. Probe it now; if it verifies, it is the owner's at once.**
By reading only; I ran nothing. Encoder lines are W/src/backend/encode.cpp at HEAD. I wrote no file; you save this one.

## Sentences of C7 that must change (1 to 7 blocking)
1. **"a computed null pointer ... refused there" is false by reading.** `null_expression` (58374) walks through every cast, so `(void *)(int)(float)0` counts as written, and the evaluated cast (35079 to 35094) accepts it. Only the front end takes it for a null pointer constant (operand-types A3).
   - So `c ? (void *)(int)(float)0 : p` is `int *` here and `void *` in both binaries, and `+ 1` moves 4 bytes against 1.
   - The probe exists: `P1/orch/npc/e.c`. b1's log says "probed" and gives no result.
   - Run `e.c` on frozen/base with both binaries. If it verifies: **unsound, the owner's, at once.** The fail-closed fix is (iv)'s arm rule in one function that the evaluated `?:` asks too.
2. **(iv): compare the arms before the front end's own conversions.** It wraps the null arm in a generated cast to `int *`, so both arms look like one type. Also say:
   - the null spelling is asked only where the arms' types differ (`(int *)0` against an `int *` is fine);
   - "apart from its qualifiers" means the pointee's top level, and not a pointer to an array (A4: `g_pa : g_pca` differs);
   - the condition has no say in the type and is not asked.
3. **"Never, whatever the tree" contradicts (v) and (vi).** Write "outside what a cast, a written type or a C call's argument hides". In C, arguments are not asked. This matters: C23 `assert(e)` puts `e` into `sizeof(__assert_single_arg(e))` (52938), so `assert(cb == handler)` would fall.
4. **(i) lacks the contract's own leaves.** A parameter in a contract is `enk_param_ref`, not a variable (22060). Name it, the result name and a `forall` variable. Without them, "any node that is not named here" refuses `cerastes_old(*p)` everywhere.
5. **The header's own macros need two narrow forms:** (a) a comma whose left operand is a direct call of `<cerastes.h>`'s `cerastes_unfolding_` has its right operand's type; (b) a call through an operand of a `cerastes_seq(T)` type has the type `T` (`cerastes_seq_at`). `?:` over two operands of one sequence type passes (iv). In C++, (vi) must also admit functions of `<cerastes.h>`.
6. **The qualifier rule must not apply inside an annotation.** `cerastes_old(e)` is `*(__typeof__(e)*)...`, so every `cerastes_old(*b)` over a `const int *b` would fall. Nothing there makes an object.
7. **"(`typeof_unqual` is not concerned)" is false.** It has the kind of `typeof` and no flag (expr.c 19475 to 19485), so `typeof_unqual(*cp)` is refused with it. That fails closed and no test uses it; state it.
8. *Should fix.* "Every other builtin": a call of a builtin also names a function directly. Write "declared in a file". Add `_Atomic` to "never" (not generated, and from memory gcc's `__typeof__` drops it).
9. *Should fix.* Typeref kinds: name `trk_is_alias` and `trk_is_template_alias`. Refuse another kind only with a position in a verified file; a missing position is not one. Record 0011 item 7 already refuses sixteen such builtins by name.

## 1. Forms the tables do not cover
**Fails closed if the comparison comes first. Advice:** your plan is right; the code does not count before it is done. No accepted form other than items 1, 2 and 6 disagrees by the tables. Add to your list:
- the two header forms, and the statement expression of question 2 below;
- `nullptr` and `(void *)0` arms under generated conversions, and as evaluated `auto`;
- calls that return a `const` scalar, a `const` structure, or a pointer;
- members of a `const` compound literal; `restrict` and `volatile` places;
- `auto x = +e` over an enumeration: the front end keeps the enumeration (A5) and nothing refuses it.

Generated already: `u8'a'`, `L"a"`, every enumeration kind. Modes: `cerastes verify` passes only `--c23` and `--c++20` (verify_main.cpp 589).

## 2. What falls
**No soundness content, but a verified test that falls is a stop.** Beyond what you know:
- **`tests/scalar/statement_expression_c.c` L12**, `sizeof(({ int q = 3; q; }))`, verified, pinned by question 1611; its twin `negative/statement_expression_c_wrong.c` loses its error row. **To you (the list is the record's):** accept it in C, under `sizeof` only, when the last statement is an expression on the list with an arithmetic type that is no enumeration, after the comparison. The alternative changes an `expect:` line: the owner's.
- **`cerastes_unfolding` under `cerastes_old_value`:** `tests/memory/pred_get_direct_form.c`, `doc/.../annotations/predicate_direct_form.c`.
- **`cerastes_old` over a `const` place:** `tests/memory/mixed_atoms.c` for certain. My text scan names about 25 more verified files (`array_param_reads_bound.c`, `range_reads.c`, `forall_struct_old.c`, `verifast/carrays.c`, ...), some of them false hits.
- **Sequences:** 117 verified files use `at`, `concat`, `take` or `drop`.
- **`tests/scalar/type_trait_remove_pointer.cpp`** (`std::remove_pointer_t`, `std::decay_t`), if item 9 is not done.
- Negative tests that expect a verification error fall too when the gate refuses them: regenerate them as well.

Not falling: `typeof(x++)`, `typeof(limit_fn)`, the compound literals, `T{{4, 5}}.a`. In vlibc I found only `alignof(max_align_t)`; vlibcpp has `decltype` over `declval` calls (type_traits.hpp 1253 to 1538), refused if a verified unit reaches them.

## 3. Reading the qualifiers
**Fails closed. Advice: yes, from the node.** `scan_typeof_operator` takes `operand.type`, strips it only when the operand is no plain name (expr.c 19449 to 19462), then builds the node from the same operand. In C++ the unstripped type agreed with both compilers.
- **Test:** the operand, after parentheses, is an lvalue, and `f_get_type_qualifiers(node->type, TRUE)` holds a qualifier that the typeref's type lacks. `TRUE` counts an array's elements; count `restrict`, `volatile` and `_Atomic` too. Asking lvalues only spares `(const int)1`.
- One `--il_display` of `*p`, `s.k`, `cs.v`, `a[i]`, `(*p)` in C confirms it before the code; I could not run it.

## 4. Deduced types
**Not true for every place.**
- **Trap:** a deduced typeref's `expr` is its *constraint*, not the initializer (il_def.h 9534 to 9537). The gate must go from the variable to its initializer.
- **Locals, unused ones too, and `for` ranges:** true for what the encoder refuses, but not for item 1's null arm and not for `+e`.
- **File-scope and `static` objects in C:** not determined. Their initializer is read as a constant, and I did not find that its `?:` arms are judged. **Advice:** ask C7's list of the initializer of every deduced object outside a function's code. I found no file-scope deduced object in the tests that is not a lambda.
- **Return types and structured bindings** exist only in C++, where the tables differ on bit-fields alone. With (ii) this is enough.

## 5. Where the gate does not reach
**Advice; I know no wrong program for any of these.**
- **A function first declared in a system header and then defined or annotated in a verified file.** The walk of its attributes, type and later declarations stands under `in_a_verified_place(decl)` (`check_vouched_constants`), so a contract's `sizeof(e)` is not asked. Should fix: test each declaration's own position.
- **Later declarations of a variable** (`variable_secondary_types`): never walked. A mismatch does not compile; walk them all the same.
- **The constant arguments of allow-listed attributes, and a `static_assert` that calls the library:** passed over on purpose. Check that no attribute on the list sets a size or an alignment.
- **`decltype` in a template instance:** not in the tables I read; add a few probes.
- *Note:* with the fork's change, a local C `enum { N = sizeof x }` meets the refusal at 28826. No test has the form.

## What you would do
Build it as written: **no; with items 1 to 7 first, yes.** The comparison beside the code and the Fable audit on the built diff: agreed. Regenerate before the audit, since question 2's list is by reading.

## Checked
Read: the brief, the C7 diff, 0084 C1 to C6, question 2026, both b1 reports and both tables, the gate, `bound_form`, the null and enumerator readers, EDG's `scan_typeof_operator`, `cerastes.h`, glibc's `assert.h`, the fork briefing; text scans of `tests/`, the doc examples and vlibc. Unverified: the tables' raw output, the scans' completeness (macros hide operands).
## Needs
1. The result of `P1/orch/npc/e.c` on frozen/base and in both binaries (one prover run, not in the plan's budget: log it).
2. The `--il_display` of question 3.
3. A C23 file-scope probe: `static auto q = 1 ? (void *)(int)(float)0 : &g;` with `sizeof(*q)`.
