# test-mutator-b report 4 (M4.7 s2): the mutation lane on frozen build a2

## Outcome
[R] One new (class, row shape) group stays unkilled, and it is an equivalent mutant. No Part A row about a pointer value
(`fp != NULL`, a designator comparison) is unexercised apart from that one. One twin added, one strengthened.

[R] Lane: `viper_mutate.py --jobs 2 --new-vs base/vpr` (`--rows expected`, all classes), 87 `error` tests, 415 mutants,
32 min 14 s: 136 killed, 278 survivors, 1 invalid. The tool mutates only `error` tests, so the positives are not in it,
and the `s62_a_*.vpr` hand fixtures have no position map. Viper: a copy of the a2 run's `build/vpr`. There is no
`--resume` option in the tool.
After the two test changes below (3 tests redone): 418 mutants, 88 tests, 140 groups, 91 unkilled: **1 new**, 90 old
(`test-mutator-b/mut-owed-2.md`; data `mut-all.jsonl`).

## The 4 new groups of the first pass
| Group | Where | Done |
|---|---|---|
| `bound-widened` invariant (2 groups: `==` and `!=` designator) | `fnptr_invariant_designator_broken.c`, `fnptr_site_invariant.c` | closed: the loop body of `_broken` and of the new `_ne_broken` divides by `i + 1`, so `-1 <= i` draws an error |
| `clause-dropped` invariant with `!=` | `fnptr_site_invariant.c` | closed by the new `negative/fnptr_invariant_designator_ne_broken.c` (`invariant-preserved`, twin of `fnptr_invariant_designator.c`) |
| `assert-dropped` | `fnptr_site_check.c`: `check(f == pos \|\| f != pos)` | **stays, equivalent**: the check is a tautology by design; the test is about the conversion site (its other mutants are killed) |

[R] Both changed files are `negative/` tests written this session; they match at L24 in c23 and c++20 on the a2 binary
(6 runs, with `fnptr_site_invariant.c`). **They differ from what the a2 run had** (`_broken`: one line of the body).

## The survivors, read by family
- [R] 21: the same row shape is killed in another test.
- [R] the rest are old shapes (the direct call's and the global's rows, M4.8's list): the atom rows of an implementer in
  a dispatcher branch (`static` locals, globals, pointer parameters: several rows of one atom report one message at one
  line), and, at a call through a pointer, the static atoms' rows in tests whose expected error is another one.
  [I] In the tests that fail for a value, `unsequenced` or a `check`, those atom rows cannot fail at all: the
  dispatcher's `requires` holds every implementer's atoms.
- [R] In `fnptr_impl_needs_{owns,reads,global}.c` no single mutant is killed. I dropped ALL their assert rows together
  (11, 13, 11; `test-mutator-b/dropall.py`): the `function-type:permission` error is gone and Silicon reports an
  `internal` error at the implementer's call instead. So the rows are exercised as a set, each one is covered by the
  next, and behind them Viper's own call precondition still refuses (no verification).
- [R] Invalid (1): `conjunct-dropped` on the `forperm` leak row of `fnptr_static_owning_not_escaped_dangling.c`: the
  mutant's error does not map (Viper line 91).

## Not run
`scripts/test_run_tests.py` (briefing point 3, about 22 minutes): not run yet. It should run on the final tree; say when.

No process of mine is left.
