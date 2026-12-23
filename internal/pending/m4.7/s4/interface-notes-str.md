# Strings in a contract type's contract: what the encoder hands `src/vir` (il-analyst-c, M4.7 s4)

Record 0076 item 5, last paragraph. Side worktree `$S/sidestr`; no new VIR node, no new field: `Expr::str_args`, `StrArg`, `string_params`, `string_atom_of` as they are.

## The two methods of K
- K's string atoms are ordinary K clauses, built on BOTH methods by the same calls as the rest of the contract (`requires_`; `ensures_` for the partner):
  `Builder::string_atom(kind, formal(method, j), size_t_type, amount, loc)`, `Builder::str_len(formal(method, j), size_t_type, loc)`.
  `kind` is `ReadsRange` (`cerastes_string`) or `OwnsRange` (`cerastes_owns_string`); `amount` as for any range atom (`requires_atom_count`).
- `string_params(*K->call)` and `string_params(*K->ext)` are then equal by derivation; nothing to set.
- The ghost formals `sl_<p>` are the lowering's: the encoder passes no formal for them.

## The dispatcher's body
Every `Call` in it carries `str_args`, one per `string_params(*callee)`, in ascending parameter order (empty when the callee has none):
    StrArg{ param = j, kind = StrRoot::OwnParam, root = Builder::formal(*K->call, j, loc) }
- a branch: `callee` = the implementer `f` (`Builder::call(f, args, site, str_args)`); `args` are the dispatcher's own parameters, unchanged, as today;
- the tail: `callee` = `K->ext` (`string_params(*K->ext)`, i.e. all of K's).
No other kind, no offset, no other root. `check_program` pins `root->kind == Formal`, `root->index == param`, `root->type == params[param].type`.

## The implementer's subset rule (the encoder refuses first; `check_program` stands behind)
For every `j` in `string_params(*f)`: `j` is in `string_params(*K->call)`, and `string_atom_of(*f, j)->atom == string_atom_of(*K->call, j)->atom`
(`cerastes_string` for `cerastes_string`, `cerastes_owns_string` for `cerastes_owns_string`). An implementer with NO string atom where K has one is accepted (its branch passes nothing for it).

## A call through K
`Builder::call(K->call, {converted args..., pointer}, loc, str_args)`: one `StrArg` per `string_params(*K->call)` in the direct-call shapes (record 0075 item 6, every root kind), by the encoder's
existing string-argument reader over the K parameter's index. The pointer argument (index n) never has one. `check_program` judges them by `string_call_rules`, as a direct call's.

## For the lint-owner

Emitted files (27 cases): `$S/il-analyst-c/st4/fnptr_str_*.vpr` (+ `.map`); `fnptr_str_compare.vpr` shows everything, `fnptr_str_owned.vpr` the owned atom and a `void` K. `src/vir/lower.cpp` is unchanged.

### What the text is
- Both methods (and `fnptr_ext_<k>__wf`): formals `p_a0..., p_fp__<n>, sl_a0__0, sl_a1__1, amt_0, amt_1` (the ghost lengths after the pointer, before the amounts, the order rule B6 already wants).
- Both methods' `requires` start with one UNMARKED bound row for each ghost: `(0 <= sl_a0__0) && ((sl_a0__0 + 1) <= 18446744073709551615)`.
- The string atom's rows are the type's clauses, each line marked `// cerastes:type-clause`, the two value rows included (`...v_schar == 0`, `forall ... != 0`).
- A branch, for the callee's string parameter `a_j` (the block a direct call writes):
      t__2 := v_a0__0
      assert !((offset_of(t__2) < offset_of(p_a0__0)) || ((offset_of(p_a0__0) + sl_a0__0) < offset_of(t__2)))
      t__0 := (offset_of(p_a0__0) + sl_a0__0) - offset_of(t__2)
      assert !((t__0 < 0) || (18446744073709551615 < (t__0 + 1)))
      t__3 := t__0 + 1            ... the atom's rows, the lent amounts t__6 ...
      t__8 := f_same__3(t__2, t__4, t__0, t__1, t__6, t__7)
  A callee without a string atom is called as today: `f_never__4(v_a0__0, v_a1__1)`.
- The tail: `t__18 := fnptr_ext_1(t__12, t__14, v_fp__2, t__10, t__11, t__16, t__17)`: every string parameter of K through its `t__` copy and ghost temporary.

### What today's lint says (both `$S/sidestr/scripts/lint_viper.py` and `$W/scripts/lint_viper.py` at 2026-12-22, same output)
3632 problems in 27 files. Nearly all from ONE cause: `values = [... if t != "Perm"]; fp = values[-1]` (W's line 23971) takes `sl_a1__1` for the pointer.
With only that fixed (scratch copy, `$S/il-analyst-c/lintcopy/`; log `$S/il-analyst-c/lint-probe.log`): 154 problems, three messages, and every other rule, the string rules included, is silent:
1. 94, "states more than its function type" (the clause itself, and "the range of `sl_a0__0` is not its type's"): the unmarked bound row on the two methods.
2. 60, "`fnptr_ext_1` is not called on the dispatcher's own arguments, each in its place" (and the branches'): the string block above.

### What it should accept (positive; `check.cpp` is the guard behind each)
- the pointer: the last formal that is neither `Perm` nor `sl_*`; `sl_*` is no value formal in `lint_fnptr_contract` either (W's lines 23060, 23137);
- exactly one bound row per `sl_*` formal, unmarked, in the `requires` of both methods, that exact text, and no other unmarked clause on a ghost;
- at a call in the dispatcher, for the callee's string parameter at position j: the argument is a temporary assigned `v_<a_j>` (the SAME parameter), and the ghost argument the temporary assigned
  `(offset_of(p_<a_j>) + sl_<a_j>) - offset_of(<that temporary>)`: one stem in `p_`, `sl_` and `v_`, at callee position j. A pairing across parameters is the error the rule is there for.
