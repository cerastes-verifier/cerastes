# il-analyst-662 report 1 (phase 1, design only)

Design: `$S/il-analyst-662/design.md` (all evidence cited there; probes in `$S/il-analyst-662/p/`, suite scan in `$S/il-analyst-662/cand/`, `scan2.txt`).

Outcome
- Layer: `src/vir/check.cpp`, `Checker::function` after `atoms(f)` (line 3005); a check_program problem reaches the user as `#cerastes-unsupported_expression` at the comparison's C line (encode.cpp:45118). No new tag, no front-end change.
- Reproduced: p/pc.c (trusted `ensures r == (a == b)`: the Viper has the bare identity, no row); p/pc_use.c verifies a program whose C answer may differ; a pure function's body comparison is identity with no row too (p/pure_ne.c); a declaration with a body in the unit is verified, not trusted (p/pc_def.c); a trusted `requires(a != b)` is the same hole in the other direction (p/req_ne.c verifies).
- **The owner's literal rule (L) flips about 40 existing tests** (list in design 5.1), among them `id(a) ensures r == a` and the frame `*pp == old(*pp)`: no flip is pre-approved, so this is a STOP. Recommended rule **B** (refuse a pointer ==/!= only where its truth value is used as a value; asserted identities keep decision 0037 item 12; "stated condition" escape: both operands excluded by unguarded owns/reads/string/literal-count range atoms or a global address) flips **2 tests**, both of which use the unsound form on purpose: `tests/memory/old_loop_entry_given_plain.c` (verified) and `tests/memory/negative/old_loop_entry_given_equal.c` (error permission @ L27).
- Under B vlibc needs no exemption (its six `__r == __dest` are asserted conjuncts); under L a `bool` on `vir::Function` is needed.

Decisions needed (design section 8): 1 L or B (ask the owner); 2 the old_loop_entry pair; 3 trusted `requires` with `!=` (program ready); 4 first-slice scope of the stated forms; 5 record numbering and the obligation sentence.
Not run: Silicon on anything but pc_use, req_ne, pc_def (3 runs, all finished, no process left); no run_tests.py; the frozen base README did not exist when probing (binaries and SHA256SUMS did).
Files changed: only under `$S/il-analyst-662/`, this report and the state file.
