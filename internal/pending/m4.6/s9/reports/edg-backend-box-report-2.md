# edg-backend-box report 2: the rerun of the full check at 47cc9a23 is started

Outcome: started 2026-12-21 15:49:03Z (box 16:49 UTC+1). No result yet.
- [R] Run 1 (3ed5d389) had ended exit 1: check_doc_examples, memory.adoc:1562 bare C++ (1 problem). Logs kept as lane build/m46s9-check1.log and m46s9-check1.exit (no check was running when renamed).
- [R] Bundle 3ed5d389..m4.6 -> ~/cerastes-e1e2/m4.6-s9b.bundle; lane detached at refs/tmp/m4.6-s9b; HEAD = 47cc9a231f6e2fd6e290f4dcd1077a64702064e5; git status clean; submodules f6ef17b29ea, 6b540aa45e5, 3e4d20f8fe0 (no +).
- [R] Container m4.6-s9-check reused, Init = true. Command: `docker exec -d m4.6-s9-check bash -c "cd /work/cerastes && scripts/bootstrap.sh --build-only > build/m46s9-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh > build/m46s9-check.log 2>&1; echo \$? > build/m46s9-check.exit"`
- [R] 15 s after: bootstrap done, `scripts/check.sh` running; zombies 0; load 0.34/0.54/1.41; df 346G avail (59%).
- No waiter. Cleanup (container, bundles s9 and s9b on both machines, refs/tmp/m4.6-s9 and -s9b) pending orchestrator.
