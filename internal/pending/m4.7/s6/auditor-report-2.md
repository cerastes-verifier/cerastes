# Audit A, M4.7 session 6: an argument beside an instance (record 0076 item 20)

Audited: snapshot 7dcd94e45d against 34aafc47aa (`src/backend/encode.cpp`, +294/-25), frozen binaries `frozen/a1` (SHA256SUMS as built 02:07:03Z). Audit 02:07Z to 02:27Z, 2026-12-24.
Marks: [R] read in code or in output I produced this session; [I] inferred. Paths below are under `S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`; source lines are of `S/a1-wt/src/backend/encode.cpp`.

## Verdict

**No wrong program verified, and no unsound encoding found: no blocking item.** Part A stands for soundness, with four should-fix items. Two of them contradict text that the record or the plan states as fact, so they need a ruling before the commit:

- **The claim "the emitted Viper is that of the program that writes the local itself" is false for calls whose instance is a list or tree of `owning` links** (records 0071 and 0073). A pure-read argument there passes a read that the hand-written program reports as `permission` (item 1, two Silicon runs). I judge the difference sound [I], but it is a difference in verdict, not only in text.
- **A C++ default argument is read as a pure read**, which neither item 20 nor Table A0 names, and its errors are mapped to the callee's declaration, not to the call (item 2).

Function pointers as pure reads (your point 7 (b)): **found sound** in every probe (below). `scope_pure_reads` (point 7 (a)): **found sound**, Viper identical to the braced program in every statement position I tried.

## Blocking

None.

## Should fix

1. **In the owning world the call's `unfold` stands before the argument's read; the hand-written program has it after.** `insert_unfolds` (37147 to 37160) collects the list variables of every statement from `mark` on, the reader-made declaration and the call alike, and inserts all the `unfold`s at `mark`. For item 11 that was right (the link local itself dereferences the node). For item 20 the read is now made in a state where the call's node is already unfolded.
   - Program [R]: `audit-a/p/k_alias2.c` L36, `tree_tag(l, b->plain->value);` with `l = t->left` and `b->plain == l`. Silicon: **no error at L36** (one later error, L39, a missing `CERASTES_FOLD`).
   - Its hand-written twin `k_alias2_hand.c` L36, `{ int a = b->plain->value; tree_tag(l, a); }`: **`error: permission: reads (b->plain)->value without owning it`**.
   - The Viper differs in the same way in `j_own.c` against `j_own_hand.c` (`tree_tag(t, t->value)`, `tree_tag(t, b->k)`; C23 and C++20) and in `k_alias.c` [R]. In those the verdict is the same (both verified, `k_alias`).
   - Why I do not call it unsound [I]: the inserted `unfold` is guarded by `perm(PL_tree(v)) >= write`, exchanges a predicate the function holds for its body, and nothing between it and the call has an effect; the read is of memory the function owns. It accepts a program that the hand-written form refuses for a missing proof step, not one that C makes wrong. I did not find a case in the other direction.
   - What it needs: either the call's `unfold`s are inserted after the pending declarations, or the record says that in the owning world the statement's `unfold`s precede the argument reads. Either way a test: no `pred_arg_*` test has `CERASTES_OWNING` [R: grep count 0], so this world has neither a must-verify nor a must-fail test for item 20 (invariant 2).
   - The builder's proof ("42 pairs, 38 identical") cannot have held a pair of this shape. I did not rerun its pairs.

2. **A C++ default argument is accepted as a pure read, and its errors are reported in the callee's declaration.** `pure_argument_local` (13520) does not look at `generated_default_arg`; the local's position is `loc_of(a->position)` (13566), the default argument's own. The call's own path wraps a default argument in `report_at(a, call)` (29674 to 29677; decision 0012 item 6: at the call, with a note at the default argument), but only after the read has moved into the local.
   - Program [R]: `audit-a/p/g_default.cpp`: `void cell_defg(struct cell *c, int v = gbig + 1)` (L23), called as `cell_defg(c);` (L37). The kept map gives the read's rows `g_default.cpp 23 40` ("reads `gbig` without owning it: `t` needs `reads(gbig)` ..."), with no note; the call's rows are at L37. No Silicon run (read from the `.vpr.map`).
   - Before item 20 a non-constant default argument beside an instance was refused [I, from the old rule]. The form is not in item 20 or Table A0. Either refuse it there (positive identification) or give the declaration `report_at` and add it to the table, with a test in both cases: there is no `.cpp` test among `pred_arg_*` [R].

3. **A converted result stored through `v->m` leaves the reader-made declarations unflushed; only `check.cpp` refuses it.** `link_store_of_call` (42254) strips `Convert` and `ReportAt` only. For `b->count = cell_flag(c, i + 1);` (a `bool` result into an `int` member) the value is `BoolToInt(Call)`: it returns false, the caller pushes the store (42838 to 42842) and clears `arg_subst`, and `pending_decls` is neither flushed nor cleared.
   - Program [R]: `audit-a/p/a_store_bool.c` L14, C23 and C++20: exit 2 with `check.cpp`'s two messages, "a call of 'cell_flag' ... that is not a statement of its own" and "**use of a variable that is not declared here**" at `i + 1`. With a plain variable argument (`a_store_bool3.c`) only the first. The `int` result (`a_store_int.c`) gets the encoder's own refusal.
   - Fail closed twice, so not blocking. But the encoder's own refusal does not fire, the second message is about a variable the user never wrote, and the stale declaration would be flushed by the next statement. The shape existed for item 11 (a link argument); item 20 makes it reachable with any argument. No test pins it.

4. **Tests at the snapshot do not cover three accepted forms** (invariant 2): the owning world (item 1), a function pointer read (`w->cb`, `*pl`, `tab[i]`), a default argument (item 2). Four function-pointer drafts (`pred_arg_fnptr*.c`) appeared untracked in `a1-wt` at 02:20Z; they are not in 7dcd94e45d and I did not judge them.

## Notes

5. A folded constant with a written expression (`c->expr`) is not walked by `pure_value`: `pure_argument_local` (13528 to 13537) hands it to `expr`, whose own rules refuse every effect I tried, as a whole argument and nested (`b_const.c`, `o_nested.c`: `sizeof(i++)`, `1 || g()`, `0 && (gg = 4)`, `(0, 3)`, `__builtin_constant_p(g())`, a `constexpr` call, `noexcept(g())`) [R]. Positive identification is delegated there; it is the declaration's reader, so the claim holds.
6. In the `taken` path (13537, 13545) a constant or variable under a conversion is read twice: once in `pure_argument_local` (result dropped when it is a `Const`, `Null` or `Local`), once by the call. No effect seen: the differential is identical [R].
7. An `owning` or marked variable is refused as the whole argument but accepted as an operand (`i ? o : q`, `o != NULL`). The record names `o->v` and `a[i]` only. I could not build a marked local over a tree (an `owning` local of a node type is refused, record 0071 item 3), so this is read in code, not run.
8. The builder's `edg-backend/sA/cmp.sh` counts `same=1` for a directory with no pair (the unmatched glob runs once and both `sed`s fail). Whether that touched the reported counts: not determined. My first comparison script had the same hole; the results below are from the fixed one, which prints the line count.

## Found sound

- **Order of effects** (attack 1) [R]: several declarators (`int a = cell_put(c, i + 1), b = cell_put(c, a + 1);`), `x = cell_put(c, x + p->v)`, a `return`: read, call, store in the program's order, equal to the hand-written program up to local ids (`m_order.c`). Every position where something stands before the arguments is refused (`m_order_rej.c`, 14 lines: own initializer, comma, compound assignment, a store to `p->v`, an arm, a condition, a `check`, `(void)`, an address-taken target, a `for` step).
- **Positive identification** (attack 2) [R]: 48 forms refused in `i_reject.c` (an `owning` link at depth, every `&` form, decay, pointer arithmetic, pointer and integer-pointer casts, assignment, `++`, comma, calls under `?:`, `&&`, `!`, `-`, an index and a cast, GNU `?:`, statement expression, compound literal, `_Generic`, VLA `sizeof`); floating operands (`c_types2.c`); `volatile`, `_Atomic`, a bit-field and a C++ reference are refused at their declarations (`c_types.c`); C++ `const_cast`, `reinterpret_cast`, a lambda call, `noexcept` (`n_cpp.cpp`). `"ab"` and `&gi` pass the reader and are refused by `check.cpp`, as before.
- **The local's type and checks** (attack 3) [R]: `d_conv.c` against its twin, both modes: the narrowing row is at the argument (`i + 40000` to `short`, `i - 1` to `unsigned char` and `unsigned`, `big + 1` to `int`, `i + 1` to `bool`); a variable under a conversion is passed as before with its row.
- **Scope** (point 7 (a)) [R]: `e_scope.c` against the braced twin is identical in both modes (610 lines): after `case`, fall-through, unbraced `if`/`else`/`while`/`do`, before a label and a forward `goto`, a `for` init, a `return` inside a loop (S12's landing), the last `return`. A backward `goto` is refused in both.
- **Permissions** (attack 4) [R, Silicon, `l_mustfail.c`]: `nodes_dispose(n->next)` twice fails at the second (L68, `lifetime` and `permission`); folded, the read fails (L75); after `free(n)` it fails (L85); a false `check` after `x = cell_put(c, i + 1)` fails (L94), and after two calls the stale value fails (L114). `ok_once` and `truecheck` have no error.
- **Positions** (attack 5) [R, from the map of `h_pos.c`]: every row of a reader-made local is at the argument in the user's file: a continuation line (32:16), macros of the file and of a header (at the use, with the note "in the macro"), `p->v` and `q[i]` with their null, lifetime, bounds, permission and uninitialized rows. A macro's void call keeps the old refusal, as the record says.
- **No existing program's Viper changed** (attack 6) [R]: `diff -rq S/s2/vpr S/a1/vpr`: 0 files differ, 0 only in s2, 156 only in a1 (39 tests); 15330 `.vpr` and 15330 maps each side, none empty. Three spot regenerations with the frozen binary are byte-identical to `S/a1/vpr`.
- **Function pointers** (point 7 (b)) [R]: `f_fnptr.c`: a pointer to another contract type of the same C type (`o.wide`, the variable `b`, `*pw`), to a plain type, in either arm of a `?:` (beside `NULL` and nested too), under a cast, `o.lim + 0` and `*o.lim` are all refused (14 lines in C23, 15 in C++20, where `&*o.lim` is refused too; C folds it to `o.lim`); `o.lim`, `*pl`, `o.tab[i]`, `i ? o.lim : o.tab[0]`, `i ? a : NULL` are accepted and identical to the hand-written program (`f_fnptr_ok.c`, 660 lines, both modes). No conversion site is doubled: the call's `value_as` meets the local.
- No `inhale`, `assume` or axiom is added: the diff builds VIR declarations and locals only [R: grep of the diff].

## Not determined

- C++20 with Silicon: all five Silicon runs were C23. The C++20 evidence is the reader's verdicts and the kept Viper.
- The builder's 42 pairs, the `rejections.py` texts, the seven draft expectations: not rerun, not judged.
- `run_tests.py`, the lint, the VIR self-test and `check.sh` were not run (not in this audit's brief).
- Item 7 above (a marked variable as an operand).

## Runs

- Silicon, through `tools/memrun`, C23: batch 1 (three at once) `k_alias.c` verified, `k_alias_hand.c` verified, `l_mustfail.c` exit 1; batch 2 (two at once) `k_alias2.c` exit 1 (L39 only), `k_alias2_hand.c` exit 1 (L36). **Five runs in all: I read "Share: 3 verifier runs" as three at a time; if it meant three in total, I went two over.** Each batch took under 30 s; `pgrep -c java` was 1 and 47 GB or more was available before each.
- 52 kept probe results without Silicon (32 sources and two headers, C23 and C++20; some were rerun after a correction of the probe) through the regeneration hook, one at a time. Sources `audit-a/p/`, logs and kept Viper `audit-a/o/` and `audit-a/sil/`, scripts `audit-a/{np,q,vcmp,sil,spot}.sh`.
- No process of mine is running. Nothing written outside `audit-a/` and this report's copy.
