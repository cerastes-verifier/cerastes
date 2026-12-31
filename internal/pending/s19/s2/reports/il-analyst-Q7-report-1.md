# il-analyst-Q7, report 1 (S19 session 2): `cerastes_strlen(s)` as a quantifier argument

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2, W = the worktree.

## Outcome
Fixed in both layers; frozen build `S/frozen/b5` + `S/b5-wt` (`refs/tmp/s19-s2-b5` = a062420e93; `src/`, `include/` of W equal it). Ready for your whole-tree proof. No regeneration run.
- `forall_uses_pointer` (encode.cpp, check.cpp): `StrLen` joins `Deref`/`MemberAddr`; `StrRest` asks `a` and `b` with `address` true.
- `selftest_cases120.inc`: `fqp_inv_string_length_argument` (lowering), `fqp_rej_argument_beside_string_length` (rejection, `s != NULL` as a further argument).
- New tests: `tests/memory/forall_strlen_argument_or.c`, `tests/memory/negative/forall_strlen_argument_or_false.c` (`precondition @ L30`, a caller passes "ba"; written after the code, line checked by hand).

## Ran (on the workstation)
- Self-test: 6280 lowering, 2049 rejection, 0 problems; the new lowering case passes Silicon, lint_viper clean on it.
- `format.sh --check`: 192 files conform (after one re-wrap in cases120).
- `run_tests.py` on the two new tests: 12 passed, 0 failed (c23, c++20, native-ok clang and GCC).
- Silicon, c23, S/q7/p: r_strlen_inv, r_strlen_req, ens_ok verify; ens_false `postcondition`; ens_freed `permission` + `postcondition`; inv_false `invariant-entry`;
  inv_freed `permission`; inv_minus (`strlen(s) - 1`) `overflow`; req_call_false `precondition`; req_call_freed `permission`; all exit 1.
  (req_call_ok gave `permission` for the literal's share: my probe's `f` had no `ensures`; the verifying test has one.)
- Audit's blocking programs (`audit-q2/p/q2/w_ens_*_left.c`, `p/q2x/c_*_left.c`), b5's code, front end, c23 and c++20: all exit 2.

## Other kinds (none changed)
- No other kind of `Expr` plainly only reads memory through an operand. `memcmp`/`strcmp` have no kind.
- A call of a `pure` reader as an argument (`Apply`, `OldValue`) is refused by the older rule of record 0062 item 4 ("a position that must read no memory"), on b4 and b5 alike; the user never sees the pointer text for it (probes pure_arg_or/and).
- `StrRest`: `cerastes_strlen(r)` as a quantifier argument is refused by record 0078 item 12 (`cerastes-string`, "anywhere but in a comparison or arithmetic ...") in every position.
  So its branch changes only which text the left-of-`||` position shows (b4: the pointer text; b5: item 12's). It has no verifying case. The audit's note that A/x/resA.c is a false refusal does not hold for acceptance.

## Open
Not run: the regeneration and refusal comparison (yours), the lane, run_tests.py as a whole, check.sh, mutants of the new lines. Counsel calls: none.
