# lint-owner report 1 (M4.5f5 session 4, Part D)

Outcome: items 1 to 4 done. All three suites pass. No rule, verdict or expect line changed. Patch: build/m4.5f5/s4/lint-owner.patch (2 files, scripts/lint_viper.py and scripts/test_lint_viper.py).

Item 1 [R]: scripts/lint_viper.py:5228 `SEVERAL_LINKS` was "a node with several links is not built before M4.5f5 Part A2 (record 0073 item 2)"; now "a getter over a node is not built (record 0073 'Not built': M8)". Used unchanged at ~7903 (rule untouched). Its pin, test_lint_viper.py ~25909 (`has several nested instances: ...`), follows the new text.

Item 2 [R]: grep of lint_viper.py for message strings naming M4.5f5, a Part, "before M4.5..." or "until": SEVERAL_LINKS was the only one naming M4.5f5 as future work. Other strings found: 1961 "(a deeper one is Part E's later slice)" (M4.5e history, not f5; left); 15324 "..., M4.5f1" (a record of what the pure-function rule reads, left). Docstrings/comments citing M4.5f5 Parts are history, left. Not changed, one note [I]: 5533 "a second nested instance (a tree) is not built (record 0070: M8)" is true only for a user's predicate (a node predicate may hold several units now); it does not name M4.5f5 and is pinned verbatim by test_lint_viper.py ~23041 and ~25824, so I left it; the orchestrator may want "a user's predicate's second nested instance ... (record 0073: M8)" later.

Item 3 [R] (tightened to fragments that the real messages contain; probed the actual text first):
- ~27610-27613 (`test_a_payload_clause_without_its_cells...`): "payload clause" replaced by the specific reasons: no value permission and no flag permission -> "the leaves with their `d` line are not the leaves with their `v` permission" (both cases have the same message); no flag of a cell -> "the leaves with their `flag` line are not the leaves with their `v` permission"; no length fact -> "the `len(member(p, k)) == 1` facts are for the members ['0'], the leaves are of the members ['0', '1']".
- ~27635 (`test_the_lengths_of_the_pointer_leaf...`): "three members in the clause" -> "the `len(member(p, k)) == 1` facts are for the members ['0', '1', '2'], the leaves are of the members ['0', '1']".
- ~27765 (payload_mutual, the item's line): the count-only assertion now also pins the message: it is the LINK_AS_PAYLOAD one naming "the field type `ptr_struct_1_item` of the link to `PL_item__1`" and not PAYLOAD_AS_LINK (the unit-side check reads the item's own link first); the folder's line pins the same link text. The payload-side message stays pinned by the synthetic table twin (`test_the_table_of_link_types_and_payload_types_is_read_file_wide`, unchanged); no file-level program reaches it, as PL noted [I: not constructed further].

Item 4 [R] (run once each, `. build/env.sh`): test_lint_viper.py Ran 2059 tests, OK (600.9 s; same count as session 3); test_lint_mutate.py Ran 59 tests, OK; test_viper_tokens.py Ran 110 tests, OK (skipped=1). The lint was not run over a regeneration.

Processes: none left (checked). Files changed: scripts/lint_viper.py, scripts/test_lint_viper.py. Did not run `scripts/format.sh` (Python files only). Questions to the orchestrator: none.
