# lint-owner-d report 1 (M4.7 session 2, Part X), 2026-12-22 07:35Z

## Outcome
The lint accepts the lent amount beside held `static` locals. The three lint test files pass; the self-test's `fnptr_*` output lints clean. Commit 2 is not blocked by the lint. No verdict or Viper changes.

## The rule [R: scripts/lint_viper.py, `lint_kept_static_lends`; runs before `lint_held_lends`]
It follows lower.cpp `less_kept_statics` as it stands at 06:41Z (any callee that carries, with or without a body; never a `live` or a `static` local's own atom). Judged per call:
- a chain has one term `((lvloc(block_of(x)) == lvloc(GB_s())) ? amt_s : none)` for EACH `static` local whose atom the caller and the callee both `requires`, caller's order, caller's `amt_`, x = the head's place,
  after the held groups' terms;
- it stands at the amount of a cell or range atom the callee keeps: no `ensures` names that amount, the callee takes a value or flag cell of the place, and it is no `static` local's atom;
- directly or through `t__N` temporaries (range atoms; a literal's cap binds the amount first), and in the rows since the last call (under a guard or not), whose chains must be ones the call passes;
- only in a temporary, `assert none < A`, `assert A < write`, `assert perm(..) >= ..`, or the call; nothing subtracted from, multiplied with or added to the chain (the sum row adds two amounts);
- an accepted chain is read without these terms, so every other rule judges the plain lend (or the held groups' chain) as before. Everything else is refused at its line.

In your list, "a kept atom" is read as one the callee gives back (also `live`, and a local's own atom).

**Limits (in the module docstring):** a `live` atom is told from a cell atom only by the callee taking no cell of the same place; a chain left out altogether is the plain lend and is accepted (Silicon checks it).
Neither can assume anything: any positive amount is a checked lend.

## Proofs [R]
| Run | Result |
|---|---|
| `test_lint_viper.py`, whole, one process | 2623 ran, OK |
| `test_lint_mutate.py`, whole | 109 OK |
| `test_viper_tokens.py`, corpus `base/vpr` + my self-test run + `testdata/q76_fnptr` | 121 OK |
| lint over the self-test output (binary of 01:40 local, no `src/` file newer): `fnptr_*.vpr` | 55 files clean |
| lint over every self-test file with a `static` local's block | 57 files clean |
| `lint_kept_static_lends` alone over 36221 `.vpr` (base, x2, il-analyst-d st, mine, testdata) | no problem; rewrites in the `consumed` and `static_lend` files only |
| one conjunct of the rule removed at a time, 19 mutations, against `StaticLendEmittedTests` (9 tests) | each makes a test fail (`lint-owner-d/mutate_rule.py`) |
| `run_tests.py --check-headers` | 11382 of 11382 ok |
Also clean, probes generated with the `silicon_timeout` hook: a wrapper with a body (`wrap.c`), beside a string literal's group, guarded `owns` / `reads` / `reads_range`, mixed `reads` / `live` / returned atoms.
Not run: `check.sh`, `run_tests.py` on tests, Silicon.

## Files (all under scripts/)
`lint_viper.py`, `test_lint_viper.py`; new, **need `git add`**: `testdata/q76_fnptr/static_lend_{two,kinds,literal,guard}.vpr` and `.vpr.map` (8 files, map paths relative). `lint_mutate.py` not changed (no new mutation class).

## Seen, older than this change, not fixed [R]
A valid unit with a `static int a[4]` beside a `static` structure is refused ("rows of `GB_arr__a__0` ... are read under a structure type's table, and no type witness entry names it"), 12 problems with or without my rule:
`lint-owner-d/pr/shapes.c`. Same message as lint-owner-c's `pr2/d.c`. It matters only if a test has this shape.

No process of mine is running.
