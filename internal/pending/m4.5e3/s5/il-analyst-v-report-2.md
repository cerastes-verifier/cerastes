# il-analyst-v report 2 (M4.5e3 session 5, phase B). CODE READY
Diff: S/il-analyst-v/part.diff (check.cpp, vir.h, vir.cpp, selftest.cpp, selftest_cases31.inc, selftest_cases115.inc new); applies to W at HEAD; written in A = S/a1-wt.

## Code
- `vir::reads_cell` (vir.h/vir.cpp); check.cpp's static member removed.
- `forall_node`: `old` first; an argument that reads memory goes to `memory_argument_problem`: pointer; site (`memory_argument_site`: not pure, predicate, function-type
  stand-in, `keeps`); default-deny kinds (`memory_argument_nodes`, no `PtrDiff`); question 1987 (`reads_through_load` / `own_address`: Formal, Result, AddrOf,
  GlobalAddr, a Local whose address is not taken, member/element steps, `?:` of two such; all else is a load); read-only global (1971). `apply` unchanged.
- `memory_argument_uses`: the body walk (index at any depth, `old`, unknown kind refused).

## Run
- Self-test (A's build, with il-analyst-l2's lower.cpp): 6089 lowering cases, 1962 rejections, 0 problems. All 12,100 files of m3-v0/st identical; 78 new.
- Silicon (memrun, -j 1): the 39 new programs (37 `fqc_*`, 2 `fq_argument_*`) pass, over three runs: first 33/6; the six were errors in my expectations, corrected:
  `push`/`pop` `ensures` had no bound on the new count (contract: `permission`); two `*n` twins needed `n != NULL` and have a second row (the elements below an
  unknown count). No verdict showed a wrong verification.
- Not run: regeneration (il-analyst-l2's), the lint, check.sh.

## Differences from a1-check.md and the plan
- Flip F-4 self-test: the positive needs `1 <= n && a[0] <= n` (there `a[0]` IS the count; `1 <= n` alone fails on the elements), and the must-fail has two
  `permission` rows (`a[0]`, and the elements). The plan says "a positive under `1 <= n`": the orchestrator to note it.
- No self-test case for: a getter (same `Apply` kind as `_application`), a quantifier as argument, `KEEPS`, a `pure` body, a predicate (older rules stop each first),
  the callee's quantified clause (0062's existing case). Added: `fqc_rej_loaded_pointer`, `_index_converted`, `_index_offset`. `_old_element` became `_index_old` (the index text wins).
- A by-value structure's pointer member (`*s.q`, `s` by value, in a contract) is refused as a load by both gates, though no memory is read to get the pointer
  (not among 1987's accepted roots; fail closed).

## Found, not of Part A1 (for the orchestrator; fail closed)
At HEAD's binaries (s4/frozen/m3), `requires(cerastes_reads_range(a, 4) && *n <= 4)` with no atom on `n` prints, beside the right `permission` error, "internal check:
well-formedness of the contract of `use` (cerastes bug: ... insufficient permission to access p_n__1...)", exit 3 (S/il-analyst-v/probes/unframed_plain.c, .out).
Likely `n == NULL` passing the range's framing test (inference: `n != NULL` in the self-test twin removed it). A memory-reading argument meets the same.

## Housekeeping
- A `--help` run of the self-test wrote W/--help/ (12,172 files); I removed it; W's status is `.codex/`, `AGENTS.md` again.
- A crash (intermittent SIGSEGV in `forall_expr`) seen in the self-test during the work was il-analyst-l2's `cf_ == nullptr`, fixed by it.
