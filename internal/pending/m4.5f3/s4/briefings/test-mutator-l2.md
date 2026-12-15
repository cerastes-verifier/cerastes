# test-mutator (a fresh instance, "test-mutator-l2"), M4.5f3 session 4: Part L's tests, completed, moved in and run

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent); your predecessor's briefing
`build/m4.5f3/s4/briefings/test-mutator-l.md`, state `build/m4.5f3/s4/test-mutator-l-state.md`, report
`build/m4.5f3/s4/test-mutator-l-report-1.md` and file list `build/m4.5f3/s4/test-mutator-l/filelist.md` (100 drafts under
`build/m4.5f3/s4/test-mutator-l/drafts/`, the mover `mv_l.sh`, the generators `gen_*.py` and `validate.py`); **record
0074 item 16 as amended today** ("Settled before Part L's code (session 4)", (a) to (g)); the reader's design note
`build/m4.5f3/s4/edg-backend-l/l-reader.md` (§3: every refusal R1 to R14, B1 to B10, with its message essentials) and
the VIR note `build/m4.5f3/s4/il-analyst/l-vir-form.md` (§6: the self-test cases; not yours to write).

**Your files:** the drafts (edit them in place under `drafts/`, or through the generators), then `tests/annotations/
lemma_*`, `tests/memory/lemma_*` and their `negative/` files once moved in; the retirement of
`tests/annotations/negative/ghost_e_lemma.c` and `ghost_e_lemma_call.c` (the owner's decision Q-s4-2: `rm` in the working
tree when told, never `git rm`). **Machine share: 0 now; 5 for Task B.** Reports
`build/m4.5f3/s4/test-mutator-l2-report-<k>.md`, state `build/m4.5f3/s4/test-mutator-l2-state.md`.

## Task A (now, drafts only, nothing in `tests/`, no runs): the additions the design settled

Add to the drafts, each pre-registered (`rejected cerastes-ghost @ L<n>` unless the reader note names another tag), each
with its `// Pins:` and `// Pre-registered from record 0074 item 16 (session 4) ...` lines:
1. **The reverse sweep's net, one must-fail per position** (item 16 (a)): a lemma named (not called as the ghost
   statement) in a `requires`, an `ensures`, a loop invariant, a `decreases`, a `check` (`CERASTES_CHECK((lem(1), x ==
   x))`), a ghost initializer, a ghost assignment, a lemma's own contract, and a sub-expression of a lemma body's
   statement (`if ((lem2(1), c))`, a local's initializer). Keep the ones your predecessor already wrote; add the rest.
2. **The argument that reads through the consumed instance** (item 16 (d)): a must-verify `lem(n, node_values(n))` with
   `requires nodes(n) ensures nodes(n)` whose `ensures` relates the passed value to the instance's value, and a twin
   that claims the passed value equals the instance's value after the call where the lemma does not ensure it (must
   fail, `check` at its line); and `lem(n, cerastes_seq_drop(s, 1))` accepted (a sequence argument that is no variable).
3. **Implicit declaration** (item 16 (b)): C23 only, a call of a lemma in a lemma body before the later lemma's
   definition, and a real call of a lemma name in code before its definition (the reader note's probes
   `build/m4.5f3/s4/edg-backend-l/probes/pr/s01*`, `u01*`): each refused (the name is not unique over the IL); the EDG
   warning it raises is listed as the harness requires (`frontend-warning` lines on a `rejected` test).
4. **`auto` local accepted** (item 16 (e)): a must-verify lemma with `auto v = x + 1;` (C23 and C++20) and its twin; an
   `auto` parameter pin stays (your predecessor wrote one).
5. **Refusals of item 16 (f):** a lemma inside `extern "C" { }` (C++), `int a = 1, b = 2;` in a lemma, an unnamed
   parameter, a marked parameter (`CERASTES_OWNING` or `restrict`), each a pin.
6. **Pointer locals in a lemma** (item 16 (c)): accepted: initialized from a pointer parameter, from a pointer-typed
   member read (`n->next` under an unfolded instance), from null; refused: `&x`, `p + 1` (M8). A positive with all three
   accepted forms and its twin; two pins.
7. Check that no draft over a node predicate cerastes writes (record 0073, `cerastes_owns_block`) is expected to
   verify (the reader refuses those, R11); user predicates (`nodes(n)`, `cell(c)`) are built.
Re-run `validate.py`, update `filelist.md` and `mv_l.sh`, write report 1 (the additions, every UNSURE line) and hand back.

## Task B (when the orchestrator says: the Part L build is frozen)

`sh mv_l.sh`; `rm` the two retired pins; adjust each pre-registered line to the reader's real messages where the
reader's report says the tag or line differs (each correction with its reason in the header, question 160); one
`run_tests.py` run of exactly the Part L files, `-j 5`, timed; `python3 scripts/run_tests.py --check-headers`;
`python3 scripts/test_run_tests.py` only if you changed the harness. Report 2: per file the outcome; every correction
with its reason; any must-verify that does not verify or must-fail that verifies is a finding (no expectation edit).
