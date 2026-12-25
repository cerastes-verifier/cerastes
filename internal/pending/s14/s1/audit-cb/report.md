# Audit CB (Opus), Commit 2b: the reader of `CERASTES_KEEPS` behind a refusal (c2 -> cb f1f912fe)

**Verdict: no blocking issue. No program with the clause on a loop that cerastes reads reaches the lowering: each is refused with a diagnostic (exit 2). Two should-fix before the commit, two before Part F or the close, six notes.**

Every statement is [R] (a probe run on `frozen/cb`, checksums OK, or a file:line read in `cb-wt`) unless marked [I]. Probes: `audit-cb/p/`, outputs `audit-cb/out/` (`<build>.<file>.<std>.txt/.rc`), generators `gen*.py`. No inhale, assume, axiom or trusted row in the diff.

## Blocking
None.

## Should fix
1. **The backstop has no test.** `src/vir/check.cpp:8660` (a loop with `Stmt::keeps` is an error) and `KeptReject::keeps_clause` (`src/vir/vir.cpp:6300`) are what stands between a slip of the reader and a clause lowered as if it were not there. `Builder::with_keeps` (`vir.cpp:1978`) has no caller in `src/`: no self-test case builds such a loop, so both lines could be deleted unseen. Add one VIR self-test case (a kept walk with a clause: `check_program` reports it). **Before the commit.**
2. **The snapshot holds no test of the reader** (no file under `tests/` in the diff). The 31 drafts of `test-mutator/KEEPS` (without `not_built`) must land in the same commit (invariant 2). Forms I found refused, but that no draft pins:
   - `CERASTES_KEEPS(a)`: EDG accepts one argument, only `encode.cpp` read_keeps refuses it (tag `unsupported_expression`);
   - the clause on a statement that is no loop (#3605) and on a declaration (#1835);
   - `cerastes_whole` in ordinary code (`spec_call_in_code`);
   - `#define keeps`, `#undef cerastes_whole` (`annotation_macro_changed`; the other protected names have `macro_define_*` tests);
   - the two texts "a part ... that it does not take" (`&b[1] == q`) and "... of no integer, `bool` or sequence type" (`(nodes_count(n) > 0 ? n : head) != NULL`).
3. **`cerastes_strlen(t)` is accepted, and no record allows it there** (`keeps_part_problem`, `case Expr::Kind::StrLen`; probes `l_strlen.c`, `l_strlen_g.c`, `l_strlen_then.c`: a local list in a function whose `requires` holds `cerastes_string(t)`). Record 0077 item 11 does not name it, and record 0075 item 4's list of places does not name this clause. In Viper it is the immutable formal `sl_<p>`, so nothing unsound follows [I]. **Before Part F**: name it in the record, or refuse it.
4. **`doc/modules/ROOT/pages/annotations.adoc:2564`** lists the protected names; `keeps` and `cerastes_whole` are now protected and not listed (invariant 8). Part D at the latest.

## Notes
5. **The clause is dropped without a word where cerastes reads no body at all.** Verified (exit 0, real Silicon): in a `CERASTES_PURE` function that is never applied and has no contract (`u_pure.c`; even the malformed `CERASTES_KEEPS(true)`, `n_pure_one.c`, hook only); in a lambda inside a `decltype`, a `noexcept` operand or an unused default argument (`u_decltype.cpp`, `u_noexcept.cpp`, `u_defaultarg.cpp`). Likewise `cerastes_whole` in an unused predicate and in the contract of an uncalled declaration (`y_pred.c`, `y_unread_decl.c`, real Silicon), in an unapplied `pure` function and in `__typeof__(cerastes_whole(x))` in code (hook only: they go on to the verifier). The same programs without the clause go on to the verifier too, and `CERASTES_INVARIANT(false)` in such a `pure` body is dropped likewise: the class is older than this commit (record 0062). Once the `pure` function is applied, called or given a contract it is refused (`z_pure_*`). keeps-forms.md says this of `whole_pure` only.
6. **Programs that do not use the clause and change:** `#define keeps ...` is refused, also in a file without `<cerastes.h>` (c2 accepted it); after the header a program's own function `cerastes_whole` is a syntax error (#40); a call of its own `cerastes_whole_` is refused, header or not. All loud, all as for the older names. A function, variable or member named `keeps`, and a function `whole`, are untouched.
7. **Pointer comparisons for Part F.** `n != NULL`, `n == head`, `q <= q2`, `q` as a condition and function pointers are accepted (type `bool`, no getter). As an ordinary expression such a comparison has rows that read permission (`perm(lvloc(block_of(q)).lv) > none`, `audit-cb/k.vpr:62-63`, from `q != q2` in a `check`); `q <= q2` in the loop invariant of the same program has none (`k.vpr:50`; the two operators were not crossed). The reader reads the clause as an invariant; item 11 wants the ordinary rows. Part F must take the second, or a freed pointer may pass unseen [I]. The same for an uninitialized local (`l_uninit_k.c`, accepted; its row in code is `assert d_v_un`).
8. **The mark of `cerastes_whole` is a side list of node addresses** (`KeepsClause::whole`, filled from `cx_.keeps_whole`). A later rewrite that copies the `Apply` loses the mark silently, and `then` would speak of the part instead of the whole [I]. Today `Builder::apply` always makes a fresh node, so `g(v)` and `cerastes_whole(g(v))` never share one. Part F should check that each entry occurs exactly once in `then`, else an internal error. The clause is built and thrown away now, so nothing tests `ghosts` or `whole`.
9. `keeps_part_problem` also lists `Formal` and `Old`. I found no clause that reaches them (`cerastes_old(..)` is refused earlier: `h_oldparam`, `h_oldptr`, `l_olddr`), and item 11 names neither: drop them, for positive identification.
10. Odd but refused: `sizeof(cerastes_whole(..))` in the clause gives `side_effect_not_evaluated`; `cerastes_old(cerastes_whole(..))` gives `spec_call_in_code`.

## Question 3: accepted now (stopped only by "not built yet")
- **Not in item 11:** `cerastes_strlen` (3).
- **Inside its words, but Part F must handle:** pointer comparisons and uninitialized locals (7); parts that name the cursor itself (`n == head`, also in `then`); ghost locals and sequences; `const` globals (read as values); `/`, `<<`, a narrowing cast and `+` over a getter's value (T-O); getters of type `short`, `unsigned char`, `unsigned long`, `__int128`, a sequence, and in C++ `bool`; the hand-written `*(int *)cerastes_whole_(g(n))`; in C `g(&*n)` (the same node as `g(n)`).
- **Item 1's second half** (assignments, calls, stores, `goto`) is not checked, as the report and encoding.md say.

## Question 4: headers and macro reading
Both headers define both names. With gcc-16 C23, g++-16 C++20, and C++26 contracts at levels 1 and 2 a program with side effects and a division by zero in the clause runs with none of them evaluated. `KEEPS()` reads as `(true, true)` in both modes. An empty argument, three arguments, `cerastes_whole()` and `cerastes_whole(a, b)` are errors; `((a, b))` is refused as one argument. A template argument list with a comma parses; the template is refused before the clause matters.

## Reproduced
- Regeneration cb against c2: `st` and all `.vpr`/`.map` under `vpr/tests` and `vpr/doc` byte-equal; `rejections.txt` equal; 6100 rejection texts, 11 differ, only in line numbers of `cerastes.h`. No test, script or page names such a line number (grep).
- The 32 drafts: exit code, tag and line match in c23 (c++20 not rerun).
- Placement: about 60 forms in C and C++ (statements, declarations, parameters, members, enumerators, labels, dead code, `if (0)`, headers, templates, lambdas, `constexpr`, range-`for`, ghost code, lemmas): all refused but those of note 5. `#pragma diag_suppress` does not silence #1835 or #3605; `-D` and `-U` of the four names are refused.

## Not reached
- `test_run_contracts.py`, `run_tests.py`, the self-tests and the lint: not run (I compared the headers by grep and ran one program).
- A loop inside `CERASTES_GHOST`: my probes are refused for their form (#3625), with and without the clause, so they do not show what a well-formed one does.
- Functions in a system header (`-isystem`): not probed.
- Whether the discarded `KeepsClause` holds the right ghosts: read in code only.
