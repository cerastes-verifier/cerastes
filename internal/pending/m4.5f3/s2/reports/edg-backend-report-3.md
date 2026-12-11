# edg-backend report 3 (M4.5f3 session 2): step 1, the reader narrowing of a value clause (record 0074 item 3), done

Outcome: the reader now refuses `cerastes_seq_of`, `cerastes_seq_concat`, `?:` and every other sequence operation in a predicate's value clause, tag `sequence` (home M8), at the predicate's line (the line of the other S-B4 refusals). Step 2 (the joint proof) not started; waits for b2.

**For the test-mutator's pin** `tests/memory/negative/pred_seq_reject_clause_unequal_of.c`: new tag `cerastes-sequence`, line **L28** (the predicate's line, `CERASTES_PREDICATE bool nodes(struct node *n)`; not the `return` line 30). So `// expect: rejected cerastes-sequence @ L28`. [R: `build/cerastes verify tests/memory/negative/pred_seq_reject_clause_unequal_of.c --std=c23 --keep-vpr=... --cerastes_verify_selftest=silicon_timeout` prints `line 28: error #cerastes-sequence: the predicate "nodes": its value clause compares sequences that are not g(p->m) of a sequence-valued getter or cerastes_seq_empty(T) (an _of, _concat, _at, _take, _drop or ?: in a clause: M8, record 0074 item 3)`.] The pin's header comment (line 4) still says the old `unsupported_expression` story: the test-mutator rewrites it.

## Change [R] (src/backend/encode.cpp, formatted with $CERASTES_CLANG_FORMAT; internal/encoding.md Part B section)
- `clause_seq_ok`: accepts exactly `SeqEmpty` and an `Apply` in `nested_apps_`; `SeqOne` and `SeqCat` cases removed (default refuses).
- `clause_operand_ok` `SeqLen`: now requires the operand be an `Apply` (before it accepted any `clause_seq_ok` sequence, so `cerastes_seq_len(cerastes_seq_empty(int)) < 5` would have been read; it is refused now, with the "applies no getter" message as any constant-only clause).
- The two clause messages reworded to name only the getter application and `cerastes_seq_empty(T)`.
- Build: `flock build/m4.5f3/build.lock cmake --build build/cmake` ok. Format: `clang-format --dry-run src/backend/encode.cpp` clean.

## Probes (hook `--cerastes_verify_selftest=silicon_timeout`, no Silicon) [R]
Reader accepts (Silicon-timeout message): `tests/memory/pred_seq_clause_{equal,len,unequal}.c`, the four `negative/pred_seq_clause_*.c` (the ones with `error fold`), my `p/c_eq_empty.c`, `c_len_ok.c`, `c_len_rev.c`.
Reader refuses with `cerastes-sequence` at the predicate: `p/c_of_const.c`, `p/c_eq_ok.c` (both `_of` forms, previously accepted), `c_at.c`, `c_of_read.c`, `c_len_len.c`, the five `negative/pred_seq_reject_clause_*` (arith, at, drop, negative, take; all L28, as pinned) and `..._unequal_of.c` (L28).
No existing test used `_of`/`_concat` inside a clause (grep of the three positive clause tests: clauses are getter vs `cerastes_seq_empty` or length vs constant), so no verdict of an existing test moves [R for those files; the full proofs rerun in step 2].

## Not run
rejections/rejtexts/vprdiff/selftest/--check-headers (step 2). Processes: none left running.
