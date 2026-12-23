# lint-owner-c report 2 (M4.7 session 2, Part X second round), 2026-12-22 about 06:25Z

## Outcome
The n-term output amount is accepted. Two more valid shapes that the lint refused are fixed; one of them is my own rule from
report 1. The x2 self-test's fnptr files and the regenerated tests lint clean. Nothing changes for cover guards.

## What changed [R: scripts/lint_viper.py]
1. **Sum of static terms** (`_held_static_sum`, inside `lint_held_lends`): `perm(x) - ((none + T1) + T2) ..` on an
   `out_<n> :=` line, two terms or more. Each term is the address test of a `static` local whose atom the method `requires`,
   each once: the liveness form (`lvloc` equality, that local's `amt_j`) and the value/flag cell form of a `reads` output
   (`x == C ? write : none`, members of a structure included). Anything else is refused as before.
2. **Leaf-cover read (a false refusal of report 1's rule).** A declared-only function's `ensures(*r > 0)` beside a handed-out
   `static` structure reads `(TEST) ? <the leaves> : res.v_int`; my `static_mentions` counted the leaves as a statement about
   the local. That exact shape is now read as the result's cell.
3. **A `struct s *` parameter or result of a function type (a false refusal since Commit 1's lint).** Its guarded member
   lengths and `p != loc(member(p, 0), 0)` were refused as "more than its function type" (x2's
   `fnptr_ext_static_address_arg{,_checked}.c`, 4 files). Now read: under its guard, and only as the holder of a member; no
   permission, value or bare `!= null` follows from it. Not judged: the length counts (as for `static` cells already).

## Cover guards on a method without a body (your question)
Nothing changes in the rules. They never required or judged a guard: `static_mentions` passes an address test whomever it
names. A guard that names a local not handed out only weakens what is assumed. A MISSING guard for a handed-out local is
not seen, before or after [I]: the text does not show which locals are handed out, and `check.cpp` checks the VIR, not the
lowering's guards. The tests are what hold it. The docstring says so.

## Still refused by the lint, not changed (decide if wanted) [R]
An output amount with a PARAMETER partner's term: a function with a body whose `ensures` returns `owns(*p)` and also gives
`owns(*r)` beside a `static` local (two terms, one the parameter's), or two parameter partners and an output. HEAD's lint
refuses the base binary's text too (`lint-owner-c/pr3/base/two_params.vpr`), so it is older than this row; after Part X a
function that carries escaped statics meets it more easily. No test of x2 has it. Accepting it is the same matcher with
`X` = any place whose liveness atom the method `requires`, about 5 lines; I did not widen it unasked.

## Proofs [R]
| Run | Result |
|---|---|
| `test_lint_viper.py`, whole, 3 shards | 2614 ran, 0 failures, 0 errors, 0 skipped (one docstring line changed after; fnptr/static classes rerun: 27 OK) |
| `test_lint_mutate.py`, whole, after the last edit | 109 OK |
| lint, `x2/st/fnptr_*.vpr` | 47 files clean |
| lint, `x2/vpr` `static_local_ext_*`, `fnptr_*`, `function_type_*` | 580 files clean |
| lint, `testdata/q76_fnptr/*.vpr` | 22 files clean |
`test_viper_tokens.py` not rerun (`viper_tokens/` untouched). The x2 self-test's other files and the rest of `x2/vpr` not
linted by me. `check.sh` not run.

## Files
As report 1, plus new `testdata/q76_fnptr/{static_sum_owns,static_sum_reads,static_atoms_leaf,fnptr_struct_pointer}.vpr`
and `.map` (needs adding). No processes of mine are running.
