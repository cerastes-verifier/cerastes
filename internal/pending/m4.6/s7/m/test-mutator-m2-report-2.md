# test-mutator-m2 report 2 (re-read M3 should-fix 1)

Outcome: tests/memory/negative/main_args_reject_ensures_argc_deep.c added; PASS on frozen/m3 (c23); `--check-headers` ok; no process left.
- 64 `!` over `(argc == 0) || argc >= 0 || argc < 0`, clause at L10, registered `rejected cerastes-unsupported_annotation @ L10` from the auditor's probe (auditor-m3/t/argc64.c on frozen/m3: line 4 of that file, the clause, text "an `ensures` of "main" that names `argv`") [R: probe output this session; frozen/m2 with silicon_timeout reached Silicon, "Silicon did not finish within 0 seconds"].
- Header says: over-refusal of a pathological depth with an untrue text (names_formal's depth limit, record 0075 item 17 (f)), fail closed, third round so pinned; home: next session touching the entry's contract checks (true text or remove the limit); the test must change with its reason if the limit goes.
- First-run correction (not of the expect line): the harness required `// c-only: <reason>` for a C23-only test under tests/memory (a header error, no run); added the c-only line, the `expect:` line and registered line are unchanged.
