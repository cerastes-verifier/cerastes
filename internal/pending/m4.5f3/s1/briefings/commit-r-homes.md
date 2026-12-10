# Commit R (the plan's Flip F1): every text that names M4.5f3 as a home names its real home

String-only. A message, a comment, a page sentence or a test comment that says something is "M4.5f3's" (or "planned
with M4.5f3", "home M4.5f3") is reworded to name where it now lives. Nothing else in the line changes; **no line is
added or removed** (line numbers of every test and every C position stay as they are); no `expect:` line is touched.
The full list (`grep -rn "M4.5f3" src/ scripts/ doc/ tests/` at `fff1fa2f`, 50 lines) and the homes, settled at the
planning (questions 570 to 579, `internal/questions.md`, "The planning of M4.5f3"; `internal/notes/m8.md`, `s14.md`):

| What the text is about | Real home | How to say it |
|---|---|---|
| a predicate's value parameter or second pointer parameter (question 548) | **M8** (question 576: a getter instead) | "… : M8, question 576" (keep "question 548" where it is cited) |
| array values: a structure value past `kMaxByValueArrayElements` array elements, a cell of a matrix member of a structure value, an element of an array member of structures of a value, a whole-structure copy past the limit | **M8** (`internal/notes/m8.md`, "Array values") | "array values: M8" |
| a loop that walks a list (or tree) and keeps it: a list segment (`memory.adoc:2728`, `own_list_loop_walk_keeps.c`) | **S14** (magic wands; question 571; `internal/notes/s14.md`) | "… (a magic wand: S14)" or "home S14" |
| a loop whose body writes into the node it keeps (deviation D5: `memory.adoc:2731`, `own_list_limit_loop_write_refold.c`); the nested fact per snapshot (`memory.adoc:2742`, `own_tree_rec_limit_borrow_then_recurse.c`, `own_nodes_limit_loop_calls_cycle.c`): the three termination limits of record 0073 and D5 | **M8** (the plan's §1, "Listed limits, pinned as they behave") | "… (a listed limit: M8)" |
| a sort's permutation (`quicksort_array.c`, `merge_sort_array.c`, `insertion_sort_array.c`) | **M8** (array values as sequences, multisets: the plan's §1, "Not built") | "… needs an array's values as a sequence: M8" |
| `verifast/cell.c`: the value parameter left out | **M8** (question 576) | as the first row |
| `pred_reject_body_range.c`: "M4.5f3's record may take one if M4.6's strings need it" | **M8**; record 0074 takes no range; M4.6's planning may take one for strings | "home M8; M4.6's planning may take one for strings" |
| `pure_check_unfold_limit.c` "M4.5f3's lemmas lift it"; `pure_check_unfold_steps.c` "lemmas are M4.5f3's" | the limit stays (Silicon unfolds one step per application): **a listed limit, M8**; a lemma (record 0074, built in this row) can hold the written steps once | "… a listed limit (M8); a lemma (record 0074) can hold the steps" |
| `annotations.adoc:1074` "a value parameter or a second parameter (M4.5f3)" | **M8** | the orchestrator's (doc/ pages) |
| the doc example `predicate_in_range_rejected.c:3` "(home: M4.5f3)" | **M8** (it is the value-parameter refusal) | the test-mutator's (doc examples) |

Owners: `src/backend/encode.cpp` the edg-backend; `src/vir/check.cpp`, `src/vir/vir.h`, `src/viper/selftest_cases*.inc`
the il-analyst; `tests/` and `doc/modules/ROOT/examples/` the test-mutator; `doc/modules/ROOT/pages/` and
`internal/notes/m8.md` the orchestrator. If a line's subject is not in this table, stop and report it (a home the
table misses is the orchestrator's to decide).

**Proof** (the edg-backend runs it once all four owners are done, on one build, with every build held):
`scripts/rejections.py build/m4.5f3/s1/commit-r/rejections.txt --base build/m4.5f3/s1/base/rejections.txt
--bin-dir <frozen R bin>` (tag and line: no difference allowed), then
`python3 internal/pending/m4.5f5/s4/tools/rejtexts.py build/m4.5f3/s1/commit-r/rej-out <frozen R bin> -j 4` and a
diff against `build/m4.5f3/s1/base/rej-out`: every differing line is one of the reworded message texts, listed; the
byte-identical regeneration (`scripts/regen_vpr.py --out build/m4.5f3/s1/commit-r/vpr` then `scripts/vprdiff.py`
against the base: no difference; a message text is not in the Viper); the VIR self-test unchanged; `scripts/format.sh
--check`; `grep -rn "M4.5f3" src/ scripts/ doc/ tests/` returns only lines whose home really is this row.
