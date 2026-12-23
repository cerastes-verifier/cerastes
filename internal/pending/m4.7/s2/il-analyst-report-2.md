# il-analyst report 2 (M4.7 s2, steps 2 to 4): the typing rule, the lowering and the self-test cases are in; one decision needed

## Decision for you: the trusted method's implicit atoms (blocks a clean lint)
[R] A `static` local's implicit atoms are on `fnptr_call_<k>` (from `fn_rows_`) and not on `fnptr_ext_<k>` (Part X in the record), so the lint's "ext equals call without `fp != 0`" rule refuses the
file: `lint_viper.py` on `st/fnptr_static_local_atoms.vpr` gives 3 problems (ext formals, requires, ensures); the lint-owner reports the same on p1/p2.  Any test with a `static`-local implementer
would fail check.sh's corpus lint.  My recommendation: give `fnptr_ext_<k>` the same atoms now (encoder: `fn_rows_[k.ext]` = the dispatcher's row, one line; check.cpp: compare the implicit
clauses too instead of refusing them, a few lines, mine).  [I] It is the sound direction (the ext takes and returns write permission, so the caller learns less), and it is a part of item 8, not
all of it: the other escaped functions stay Part X's (the advisor's program still verifies until then; your open question about Commit 1).  The other way (the lint admits dispatcher-only
static atoms in Part A) weakens the rule that matters most.  Until you say, check.cpp refuses implicit atoms on the ext (the named place).

## Findings beyond the record (please check; each is built)
1. [R] The dispatcher draws no pointer-use rows (`ptr_use`, `struct_ptr_uses`: no `lifetime` row, no liveness sequencing record) on what it passes on or returns.  With them every plain type
   with a pointer parameter fails at the branch call and at the trusted call (the latter as an internal error), since a plain type gives no atom.  The caller through K draws the rows on its
   arguments and result; each implementer its own.  (`lower.cpp` `in_dispatcher()`.)  Audit A should attack it.
2. [R] An existing rule makes plain types over pointers of little use until Part B: a function with no atom cannot even compare a pointer parameter (`e2e/p1.c` line 44, `s == NULL`: `lifetime`;
   the implementer's own error, the same without function pointers).
3. [R] `vir.h` has a new field, `FnType::contracted` (false for a plain type): no clause on either method unless set, and then the ext's clauses equal the dispatcher's node for node.  It let
   the self-test run the S62 (a) shapes (owns, reads, consume, `old`) now; Part B's reader sets it.
4. [R] check.cpp refuses a body-less function whose parameters hold a function pointer (item 8, Part X), and a struct `Local` as a dispatcher argument (the edg-backend applied both).
5. [I] Not tried: an implementer whose `requires` holds a string atom (the edg-backend says it refuses one at the conversion).

## What is built
- check.cpp: `FnRules` (before every other rule): the typing rule, the value rule for constants, one refusal function per unbuilt position, the exact shape of the two methods and of the
  dispatcher's body (branches in order, exact arguments, tail call), the implicit atoms as a set, `fp != NULL` and `fn_impl` only on a dispatcher, the ext called only by its dispatcher.
- lower.cpp: stems `fnptr_call_<k>` / `fnptr_ext_<k>`; no range fact (dummy value, formals in the method and in `__wf`, the loop invariant); no `__wf`, prologue or after-label leak row on the
  dispatcher; leak rows on each path; the `function-type` override over everything a branch emitted; every other dispatcher row `internal`; `null-dereference` for `fp != 0`; a dispatcher on a
  cycle is an internal error.
- Messages: "`f` does not satisfy `int (int)`: [precondition] the precondition of `f` may not hold" (note: the row's own, else "`f` is declared here"); "calls `fp`, which may be null" (note "a
  call through a function pointer needs it to be non-null").
- Self-test: `src/viper/selftest_cases75.inc` (`git add -N` done): 20 lowering cases `fnptr_*` and 36 rejections.

## Proofs (on the build with all my edits, formatted)
- [R] build: no error or warning line.
- [R] VIR self-test: rc 0, 4822 lowering cases, 1454 rejections, 0 problems; every file but the 40 new ones byte-identical to `$S/base/st`.
- [R] Silicon directly (`il-analyst/compare.sh`) on the 20 `fnptr_*` .vpr: each verifies, or fails at exactly its expected lines.  Run again after the last edit: 20 of 20.
- [R] 150 base tests regenerated (`regen_vpr.py -j 1`): 292 .vpr and maps identical to `$S/base/vpr`.  The whole corpus is the edg-backend's proof.
- [R] `il-analyst/branchcheck.py` over 31 dispatcher methods: inside a branch only `function-type` (229 rows) and `internal` (63); outside only `internal` (429).
- [R] lint (CERASTES_JOBS=1) on the 20 self-test fnptr files: 3 problems, all the static-atom file above.  Not run: the lint over the whole self-test output.
- [R] end to end (`il-analyst/e2e/`): e2.c verified; e1.c, p3.c fail `function-type` at the conversion line (precondition, leak).
- Not run: run_tests.py, format.sh --check over the tree.

## `survey-arrays-enums.md` section 6, site by site, for `is_fn`
| Site | Outcome |
|---|---|
| IntType, `Type::==` | `is_fn` flag, never `is_enum`; equal only to itself |
| `ltype` | `Int`, no change |
| `cell_suffix` | internal error (no cell of one before Part C; it would have printed `i0`) |
| `fkey` | keyed by the type's identity |
| conversion in; bitwise guards | unreachable (`FnRules` refuses the operand); `range_of` throws |
| string and sequence elements | bits are 0, not 8; `seq_of` refuses `is_fn` |
| `pure` result-range omissions | spec functions refuse the type; `range_of` throws |
| vir.cpp `view_name`, compound operators | `str()`; `compound_value` builds the refused `Binary`, never a promotion |
| check.cpp unary, `bool_to_int`, index, offset, arithmetic, shift, range count | refused by the operand rule |
| check.cpp bound variable; named constant | refused (`bound_type->is_fn` added; `constant_rule`) |
| encoder's refusals | edg-backend's |
| lint keyed on `enum_` | lint-owner's |
| not in the survey: check.cpp `fits` (a shift by -1 with bits 0) | `is_fn` arm added |
| not in the survey: `scalar_type`, the constant range rule | accept `is_fn`; no range |
| not in the survey: `dummy_value`, formal ranges (method and `__wf`), loop invariant | explicit arms; result ranges are refused (Part R) and would throw |

## Question 722's second form (a user predicate over a structure with a function-pointer member): sizing [I, from reading]
Not only "no range": a value clause today reads a getter through the ONE nested link (`check.cpp:3726` refuses a clause with no nested instance; lowering `predicate_decl`, the `fold` rows and
the entry facts at `lower.cpp` ~10143, ~11203, ~36340 all take `only_link()`).  `p->cb != NULL` is a clause over the predicate's OWN member: a new clause kind (keep it a list of its own,
`PredicateBody::leaf_clauses`, so no walker of `clauses` changes).
- check.cpp: relax `member_rule` (Part C does anyway), the new list and its rule (`!=` of `Deref(MemberAddr(p, k))` of an `is_fn` member and the null constant, nothing else): ~50 lines.
- lower.cpp: the conjunct in the Viper predicate, the `fold` row per clause (under the nullable guard); `unfold` gives the fact by itself; `range_of` arms at the cell sites that Part C adds anyway: ~40.
- encoder: `read_predicate` accepts the comparison as a clause: ~60 to 80.  lint: the predicate-body grammar admits `p.v_fn_.. != 0`: ~40 plus mutants.
- Tests: 10 to 14 files (fold; fold with a null callback fails; unfold then call; without the clause the call is `null-dereference`; a getter over the structure; free and leak; calloc then
  fold fails), ~8 self-test cases.  About half a session inside Part C.
- What could go wrong: (1) the lint's predicate rules (the largest unknown); (2) a predicate with a clause is not `pbody.plain()`, which refuses some getter and direct-form positions
  (`encode.cpp` 14554, 14601, 14933): a getter over such a structure may need those reread; (3) a clause forgotten at `fold` would be caught only by Viper's own `fold` check (`internal`).

## Files
`src/vir/{vir.h,vir.cpp,check.cpp,dec.h,lower.cpp}`, `src/viper/{selftest.cpp,selftest_cases75.inc}`.  For the edg-backend (encoding.md section 3): `$S/il-analyst/encoding-text.md`.
For the lint-owner: `$S/il-analyst/EMITTED.md`.  No process of mine is left.
