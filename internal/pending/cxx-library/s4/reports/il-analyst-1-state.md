# il-analyst-1 state (session 4)
Dir S/il-analyst-1/: cand.py (step 1 -> cand.json, guards.json), common.py, screen.py (-> screen.json, done),
prep.py (-> prep.json, todo.json; running), measure.py (stage 2 rows/mangled/layouts: measure.py todo.json out.json),
opts.py (step 3 -> opts_macros.json, opts_todo.json; then measure.py on opts_todo.json).
Next: stage 2, opts, forms (line check in 5 readers + front end), switches.tsv, report.
Note: cerastes-fe refuses -D of reserved names (fe.cpp probe); in-source #define is accepted and the line sees it (fe2.cpp).
Done: screen (6633 differing variants), prep, stage2 (314 names measured, 135 with an effect -> stage2.json), forms.json (137 names).
Running: opts measure (opts_stage2.json). Then switches.tsv + report.
DONE: report S/il-analyst-1-report-1.md, table switches.tsv, options.tsv.
