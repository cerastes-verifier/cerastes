# il-analyst-v-b report 2 (S15 session 4): Parts S and P in the VIR and check_program

Outcome: built; tree compiled; ONE existing self-test rejection case now fails and needs your decision. No verifier run. Counsel calls: none. No process of mine left.

**Decision needed** [R]: `rosg1rej_k12_ptr_global_target` (`selftest_cases106.inc` ~2425: `int *pg` initialized with `&K`, a read-only scalar) is exactly the form item 11 (b) now accepts, so it is no longer refused (self-test: 1895 cases, 1 problem).
Options: (a) recommended: change its program to a still-refused shape, a `static` local pointer (same name, same message; `vbprej_static_local_pointer` shows it); (b) delete the case. I edited no self-test file. Its sibling `rorej_k12_ptr_global_target` (pointer to an array) still passes.

Done:
- `part-s.diff` is there: `build/s15/s4/il-analyst-v-b/part-s.diff` (Part S hunks of vir.h, vir.cpp, check.cpp; `git apply --check` on 5ce420dd50 passes; patched vir.cpp and check.cpp syntax-check clean) [R]. Alone it needs il-analyst-l's `lower.cpp` cases (-Wswitch). `mkparts.sh` rewrites it.
- Part P: K12 admits one thing, a mutable pointer global (no `static` local, no `owning`/`ref_to_uninit`) to K's type, or to an array K's element; `held_blocks` counts `GlobalAddr(gp)` of such a `gp` as K's (`read_only_in_expr(.., through_pointers)`, default false, so the encoder's refusals are unchanged);
  `ro_walk` accepts `Eq`/`Ne` of `Deref(GlobalAddr gp)` and its own K's address (`GlobalAddr K`; `ElemAddr(GlobalAddr K, 0, Subscript)` for an array), `ro_use_ok` judging the position; `binary()` lets that array address stand in a contract.
- Final record text (items 11 to 13) read: no further change needed; cases added for unknown `gp` (no holder, designation refused), `K + 0` as `Add`, ordering, `gp = K` in code [R].
- Readers of target / held blocks / `read_only`: table in `interface-notes.md`, "Built: Part P". Walkers over the two string kinds: "Walkers of check.cpp/vir.cpp".
- Self-test texts: `il-analyst-v-b/selftest.md` (paste-ready, 5 accepted, 21 refused; harness over `check_program` and lowering: all as written) [R].

No existing program changed [R]:
- VIR self-test files against `base/st`: 11,876 files, 0 differ (run after my last code change).
- Regeneration of `tests/memory` against `base/vpr`: 29,034 files, 0 differ, 0 missing; 8 extra are the untracked `forall_const_table_contract*` tests. Binary of 05:14Z, with edg-backend's encoder as it stood then.
- Not run: the whole regeneration (doc examples, other test directories), rejections, `run_tests.py`.

Notes for others:
- In VIR `&K[0]` and the decay of `K` are one node: if `gp == &K[0]` is to be refused, only the encoder can do it.
- `&gp` as another global's initial value is not refused by check_program (record 0041 as before; counsel S5's advice).
- `lower.cpp`: my placeholder was replaced by il-analyst-l's work; I changed nothing else there. The array designation lowers with 0 errors as of 05:2xZ [R].
- Format: my three files are formatted; `format.sh --check` named `encode.cpp` and `lower.cpp` (05:0x to 05:2xZ, work in progress, not mine).
