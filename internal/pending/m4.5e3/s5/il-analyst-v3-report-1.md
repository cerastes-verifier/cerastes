# il-analyst-v3 report 1 (M4.5e3 session 5): Audit C should-fix 2. DONE, no hole found

## Changed
/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/src/viper/selftest_cases115.inc only (check.cpp and everything else of W untouched by me). Copy before: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/il-analyst-v3/selftest_cases115.orig.inc.
- New `fqc_rej_predicate`: predicate with `requires` = block atom + quantifier `nonneg(p, *p)`; expects "in the contract of a `pure` function, a predicate".
- New `fqc_rej_body_unjudged`: body `a[i] <= limit` (global read); expects "whose uses of that argument are not judged".
- A comment in place of a `CERASTES_KEEPS` case: `!in_keeps_` is a backstop no program reaches.

## Counts
Self-test (W, my build): 6165 lowering, 2005 rejections (was 2003), 0 problems. Floor in check.sh: rejections 2005 (edg-backend-3's).
Build under the lock: rc 0 (-Werror). scripts/format.sh --check: 186 files conform. Not run: run_tests.py, lint, check.sh, any prover (0 of my share).

## What each conjunct is (mutants: a copy of check.cpp compiled into /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/il-analyst-v3/m, private self-test linked there; W not edited)
| mutant (conjunct removed) | result |
| `fn_->predicate` | only fqc_rej_predicate fails (4 other diagnostics, first: predicate_rules) |
| default branch of memory_argument_uses -> recurse | only fqc_rej_body_unjudged fails (1 other: the body read rule) |
| `fn_->pure` | only fqc_rej_pure_contract fails, 0 diagnostics: the conjunct is the ONLY refusal in the checker |
| `fn_dispatch / fn_ext` | only fqc_rej_function_type fails, 0 diagnostics: likewise the only refusal |
| `!in_keeps_` | survives, 0 problems (expected) |
(The last row of mutants is the old state of the three: none of them had a case.)

## Older rules, by conjunct
- keeps: `keeps_part` refuses a quantifier in `when` or `then` (a `Forall` is in neither of its node lists) and `keeps_clause` returns before `expr`. Probed privately
  (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s5/il-analyst-v3/m/probe.cpp, st_probe.out): quantifier in `when`, in `then`, and with a getter in its body: each gives only the keeps_part text, never the site text.
- predicate: `predicate_rules` ("does not have the block atom as its one `requires`"; no `ensures`, no body) reports, then the clause walk still reaches the site rule.
- default branch: `expr`'s body list differs from the walk's list by `Forall` alone (refused as nested), so every program that reaches the branch is already refused.

## A choice for you
Briefing: "If an older rule refuses the program first in every form you can build, ... no case is written that passes for another reason than its text says."
For predicate and default an older rule does also refuse, but it does not stop the walk; I wrote the two cases because each passes only by its own conjunct's text
(mutants above) and says in its comment that it is a backstop. If you meant "write none", delete the two (floor back to 2003).

## Counsel
No call.
