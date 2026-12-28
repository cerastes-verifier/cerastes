# edg-backend report 5 (edg-backend2): l2 checks (the report 4 that was owed) and the checks of Commit 2 = 4bec32d516

W = the worktree m4.5e3; S = W/build/m4.5e3/s2; O = S/edg-backend2. No file of the tree changed, no counsel call, no permission denied.

## l2 = 00658646b8 (S/l2-wt, f2's frozen binaries)
- l2's lint: the 57 new and emitted Viper files clean; the self-test's 5743 files clean; test_viper_tokens OK (1 skipped); static stages all green (includes
  --check-headers and check_doc_examples both ways); test_lint_viper 3333 of 3333 OK (4 shards).
- test_lint_mutate stopped on order (unfinished); the token table's corpus step (not asked for) did not run.

## Commit 2 = 4bec32d516 (S/c2-wt, S/frozen/c2, own build)
- Built from clean: all 38 TUs of ours with -Werror; the 30 warnings are all in third_party/edg (as in f2). format --check: 177 files conform.
- Self-test 5743 / 1811, 0 problems; the base's 5691 Viper and maps identical (52 new); identical to f2's (5743).
- `git diff refs/tmp/e3-s2-f2 4bec32d516 -- src include CMakeLists.txt cmake third_party`: empty.
- `git diff refs/tmp/e3-s2-l2 4bec32d516`, only what came after l2: lint_viper.py, lint_mutate.py, test_lint_viper.py, test_lint_mutate.py, testdata/fq (README, leaf_bare.vpr and .map);
  tests forall_struct_sites.c, negative/forall_struct_{sites_wrong,types_unframed,old_other_leaf}.c; doc: examples/memory/forall_struct_error.c, pages/annotations.adoc; internal:
  record 0082, notes m4.5e3 and m8, questions.md, pending/m4.5e3/s2/ (reports, drafts, ts-f1a). Parent e7e3b9715d.
- test_lint_viper in full on the commit: **3334 of 3334 OK** (4 shards, 1274 s); test_viper_tokens OK (1 skipped).

## Trial merges (git merge-tree --write-tree; main fceea164a0 is an ancestor)
| with | tip | result |
|---|---|---|
| s15 | e43d993730 | clean. Both sides change notes/m4.8.md and the four lint files (text merge only; no merged tree was built or tested) |
| s18 | f63901aa52 | clean (its tip changes no src, scripts, tests, include or doc) |
| m5b-keep-written | 96b99e7772 | clean (same) |
| cxx-library | 84d33617e0 | conflicts in internal/notes/m8.md, internal/questions.md, internal/status.md only: documents, no function body |

**Working trees ahead of their tips (not merged here):** s15 has 18 changed tracked files, among them src/backend/encode.cpp, src/vir/{check,lower}.cpp, src/viper/selftest.cpp, the four lint
files, encoding.md and pages/memory.adoc, all of which we change too; s18 18, shared: encode.cpp, encoding.md, memory.adoc, questions.md; m5b-keep-written 15, shared: questions.md.

## Tools (S/tools/)
In order. README now describes the watchdog's fix and this session's pitfalls; shards.py added; __pycache__ removed. shellcheck -S warning on the scripts: clean. Do not copy *.log.

## Watchdog
Pid 1463437 still runs: mutator-fin's mutation lane is not over (its state: waits for your word after the commit). **Stopping it is left to you** (`kill 1463437`; it ends by itself 13 h
after about 14:15Z).

## Left on disk
S/{base,f1,l1,f2,l2,c2}-wt, S/frozen/{base,f1,f2,c2}, refs/tmp/e3-s2-*, O/. No other process of mine runs.
