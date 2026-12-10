# lint-owner report 2 (M4.5f3 session 1, Part A: item 19's sequence rules)

2026-12-10. Marks: [R] read/produced this session, [I] inferred. Nothing committed. No process left running (checked with ps).

## Outcome

Part A's rules SQ1 to SQ6 (SQ7 is SQ2's shapes) and their tests are done and green; A3's real output does not exist yet, so the rules are written to the
record and to the orchestrator's message of the shapes (1) to (5) and checked against the hand fixtures only. Waits on A3: see "Waits".

Evidence [R]:
- `python3 scripts/test_lint_viper.py`: 2092 tests; the one full run (16 min) had 2 failures, both mine and both fixed and rerun: an old test that expects the
  message fragment "has `Int`, `Bool` or `Ref` parameters" (I had reworded the message; reworded back, still holding the fragment), and `FlagTests` reading
  `inspect.getsource` of a file I was editing during the run (stale source, not a defect). After the fixes the classes concerned (FlagTests, ApplicationGhostTests,
  SequenceTests) pass; the full file was not rerun a third time (a docstring edit and the message revert came after the full run; both rerun classes pass).
- `python3 scripts/test_viper_tokens.py` 118 OK (1 skipped: the corpus test, needs A3's regeneration); `python3 scripts/test_lint_mutate.py` 59 OK.
- `python3 scripts/lint_viper.py build/m4.5f3/s1/base/vpr`: 9974 files clean; `... base/selftest/*.vpr`: 4332 files clean (no verdict of an existing program changed).
- Source mutation of my own rules (a harness in `build/m4.5f3/s1/lint-owner/srcmut.py`: 31 one-line mutants of `lint_viper.py`, each run against the 33 SequenceTests):
  all killed after I tightened five twins (survivors found and closed: hvq_ over a sequence, application with no block, a `sq_` function declared in a domain,
  a lone `]`, the non-standard range, ordinary `__wf` states no sequence range). Two redundant guards were removed (a name check duplicated by its regex; the
  blanking of comments in the masked block) rather than kept as untestable.

## What was built

Files: `scripts/lint_viper.py`, `scripts/viper_tokens/allowed.txt`, `scripts/test_viper_tokens.py`, `scripts/test_lint_viper.py`. `test_lint_mutate.py` and
`lint_mutate.py` unchanged (the optional `seq-*` mutation class family is not built: it needs A3's real programs).

- SQ1 token table: `kw Seq`, `sym ++`, `sym ..`, `sym |` (counts 42, 32; `Set`, `Multiset` added to the never-allowed test; `SequenceTokenTests`: each of the four
  entries removed from a copy of the table refuses a prelude-shaped file with "is not in the allow-list"; glue `|||` and `+ +` twins). No Java/jar change.
- SQ3 the prelude block (`seq_block`, `masked_source`, `SQ_PRELUDE_TEXT` == build/m4.5f3/s1/s60/prelude.vpr [R: compared]). The 40 raw lines from the first `sq_`
  declaration must equal the text exactly (no comment, blank or trailing space; so Q1's layout); then they are blanked in the Source every other rule reads
  (`masked_source` replaces `split_source`+`declarations` at the three entry points `lint_vpr`, `_lint_vpr_variants`, `_lint_vpr_once`) and the declarations are
  recomputed, so the `forall`, the empty `decreases`, `[`, `|`, `++`, `..` of the block raise nothing and `lint_prelude_decreases`/closure/inert never see the eight
  (that IS the "`sq_*` a prelude family": by construction, no change to `prelude_function_name`; an inert function applying `sq_len(...)` is clean, one applying a `pf_`
  function is refused as before). A block that differs by one character is refused whole at its first difference (and masked, so the refusal is the only noise).
  Names (Q4): any `sq_` identifier outside the block must be one of the eight, applied, not after `function|method|predicate|field|domain|var|...`, not after `.`;
  a second declaration of any kind, in a domain too, is refused; any `sq_` use, or `Seq[Int]` declaration, in a file with no block is refused.
- SQ2/SQ4 the gate (`_lint_vpr_once`, `seq_declaration_lines`, `seq_surface_problem`): `Seq[Int]` (exact text) is admitted only on a line that equals D1 (one-line head of a
  `pf_`/`pg_` function, every formal and the result `Int|Bool|Ref|Perm|Seq[Int]`; head of `pf_`/`pg_ ... __wf` method, no `returns`) or D3 (an `hva_` ghost function line of a
  `domain-ok 0061` domain). Every other `[`, `]`, `Seq` word, `++`, `..`, `|` (that is not part of `||`) is one refusal on its line, the item-15 text kept for brackets
  (existing tests that count one hit per bracket line pass).
- SQ6: `pf_signature` and `lint_wf_formals` read `Seq[Int]`; `GHOST_FUNCTION_RE`/`HVA_PARAM_RE` accept it, the non-`hva_` branch of `lint_ghost_domain` refuses a
  sequence result; `hva_function_problem` compares `Seq[Int]` with the callee's signature; ghost formals `hv_*` stay Int/Bool/Ref.
  New `lint_wf_sequence_ranges`: in a `__wf` method a whole-clause `requires sq_in(<name>, lo, hi)` must be about a `Seq[Int]` formal (or `res`) of the method, a
  standard range, equal to the `pf_`/`pg_` function's own `requires sq_in(<formal>, lo, hi)` / `ensures sq_in(result, lo, hi)` line (your shapes (1), (2), (4)).
  `hva_seq_fact_problem`: fact (i) of a `Seq[Int]`-valued `pf_` application is exactly `sq_in(app, lo, hi)`, unguarded, standard range, equal to the callee's
  `ensures sq_in(result, lo, hi)` (no `// cerastes:result` tag for a sequence: your shape (2)); any other shape falls to fact (ii), which already reads `sq_in` as an ordinary
  conjunct (`sq_in(args) ==> callee ensures` verified clean on the S60 `seq_sum` text). `_hva_outermost`: an application inside another's arguments, or standing beside it as
  its argument (`sq_len(g(p))` next to `f(g(p))`), is read as the outer one's; admitted only when the inner callee returns `Seq[Int]` (an Int inside an Int stays refused:
  twin). Your shape (4) "fact (i) in wf_apps_ order before the fact (ii) lines": the order is not checked by the lint (it never was for Int facts).
- Tests: `SequenceTests` (33 tests, end of `scripts/test_lint_viper.py`): the clean program; the constant against a literal copy of the record and against the S60
  fixtures (and `build/vpr/**/seq_*.vpr` once they exist: Q7's drift test); 40 lines x 5 edit kinds + 18 token edits + added clauses + structural edits of the block; the
  names; the gate battery (D1/D3 spellings, other element types, other declaration places, every clause kind, loop invariant/measure, what stays clean beside `||`);
  facts and nested facts; wf formals/ranges; signatures; ghost domain. All mutants are one-line changes of a clean program and name the line.

## Findings for the orchestrator (not mine to fix)

1. **Pre-existing, outside Part A [R: `try4.py`]: the lint does not police arbitrary `requires` lines of an ordinary `__wf` method.** `requires false` added to `m__1__wf`
   gives 0 problems; so does `requires sq_in(sq_one(n), 0, 5)`. Facts about `hva_` applications are identified (`hva_fact_problem`) but a plain assumed line is not
   compared with the method's own contract. If the wf's faithfulness to the contract is checked elsewhere (e.g. `viper_mutate.py`), fine; if not it is a G-rule gap older than
   this work. Not changed (no verdict change outside the Flips).
2. **The guard `G` and the default `d` of a `(G ? pf(args) : d)` application in a method contract are not read by the lint** (a `sq_one(5)` default, `true` guard: 0 problems [R]).
   Your shape (3) therefore needs no lint rule now; if the default of a sequence application must be exactly `sq_empty()` for soundness, say so and I add a rule once A3's text exists.
3. Part B rows still refused, listed (pins: `tests/viper-smoke/memory/s60_a_wf.vpr` linted without a map): a `pg_` getter returning `Seq[Int]` (its `ensures`, the `(x != null) ? ..`
   default branch, its `__wf` fact, `old[l]` of a sequence), entry values, the pair row of item 10, `var g: Seq[Int] := e` (Part G). I did not write a pin test for the S60 fixture
   (its lines would change with A3's); the SequenceTests refuse a ghost local explicitly ("a ghost local with initializer (Part G)").

## Waits (A3's real output)

- `CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest python3 scripts/test_viper_tokens.py`: not run (no regeneration holding the four tokens).
- Whether A3's `pf_`/`pg_` heads are one line (D1 is one line only: a wrapped head is refused: fail closed), whether the `__wf` method of a `pf_` function has exactly
  the formals `(formals..., res)` (a ghost `hv_` formal stays Int/Bool/Ref), whether `sq_in(res, ...)` lines appear as whole clauses, and that nested applications appear as
  in the S60 fixture. Please send me the regeneration directory; I rerun the lint over it and the token corpus test and fix what it reports.
- Audit AL can start now on the lint; the corpus-lint over sequence programs is what A3's output adds.

State: `build/m4.5f3/s1/lint-owner-state.md`. Scratch: `build/m4.5f3/s1/lint-owner/` (`seq_tests_a.py` is the test class text, `srcmut.py`/`mut.py` the mutation harnesses).
