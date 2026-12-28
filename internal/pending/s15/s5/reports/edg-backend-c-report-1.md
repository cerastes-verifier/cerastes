# edg-backend-c report 1 (2026-12-28T18:07Z)
**Outcome: question 1548 built.** `unplaced_const_read` (encode.cpp) asks nothing under `cerastes_old` (`Expr::Kind::Old`), as check.cpp's `const_leaf_read`; comment and `internal/encoding.md` say so. [R]
Accepted now: a read standing wholly under `cerastes_old` (`r == cerastes_old(p->id)`, `(*p).id`, `tag[1]`, nested, `old(p->id) == 5`, in a contract type too). Still refused: a mixed read, `*cerastes_old(&p->id)`, `p->tag[cerastes_old(p->count)]`. [R]
Full build rc=0 under the lock; `format.sh --check`: 184 files conform; `$S/FIX-READY` line, build/cerastes sha256 7c260e27b9aac016 (includes il-analyst-l-b's lower.cpp and selftest_cases114 as of 18:04Z). [R]
Probes (no-Silicon hook, `$S/edg-backend-c/probe.txt`, both modes): all as intended except `a_block.c` in C++, refused by design (`owns_block` over a const-leaf type). Silicon: a_get, a_get_nest, a_old_fnt verified (c23). [R]
The const_mem contract tests in `tests/` match through the hook (positives accepted, four refusals at their lines). Not run: regeneration and refusals against the base, the selftest. [R]
For you: `ensures(cerastes_old(p->id) == 5)` is accepted too (1548's words; the contract's own claim about the entry value). No counsel calls; no processes left running.
