# edg-backend report 2 (S18 session 2, encoder half of Part U), 2026-12-27T21:52:58Z

Outcome: the encoder half is in and final; only the three T-U2 programs change their Viper; the flip verifies. No STOP, no decision needed, no counsel call.

Source [R]: src/backend/encode.cpp (final, last change 21:32:55Z, sha256 ead8385861915869...), internal/encoding.md (item 19 replaces the "listed limit" bullet). Build: rc 0, no warning.
- Places carry their condition through list_derefs / list_derefs_stmt (&&, ||, ?:, the reader's If); chain_when filters (vir::chain_condition, vir::stmt_writes over the range, the root's null test left out), merges equal places once, builds with chain_unfold_stmt.
- For the auditor: C is built from the statement's own VIR nodes (not copies). A switch's writes are judged on an ExprStmt over its scrutinee that is inserted nowhere. if/check build their statement before the steps (no output change). a || (a && b) is not simplified.

Checks (binary: my copy S/edg-backend/bin/cerastes):
- 55 chain programs, 110 files, frozen/w0 against the final sources: 6 .vpr differ = the three T-U2 programs x 2 modes, each only "(v_have__1 != 0) && " in front of the guard; maps identical [R: tools/uncond.py, 0 failures].
- The flip and own_via_unset_link_{guarded,mended}.c: verified in c23 and c++20 (before il-analyst-L's last lower.cpp edit; their Viper is unchanged by the final build).
- Own probes (S/edg-backend/probe/: forms.c, forms2.cpp, no Silicon): every form gives item 19's C (De Morgan splits, root test left out, a || b over two places, both prefixes of two links, writes/declarations in range, if and switch by the controlling expression, memory/sign change/arithmetic/call dropped, bool, pointer flags, enumerators, ghost locals, holder).
- Drafts (34 files, text of 16:18): Silicon 68 runs on the first build; the 4 disagreements were in draft text since rewritten; the current statements and flag_types drafts verify in both modes. Final binary, same texts: hook pass and lint_viper clean (67 files; the 68th was the old flag_types c++20 refusal). The drafts as rewritten at 16:41 were NOT all re-run.
- lint_viper over probes and chain files: clean (lint as in the tree at the time).
- Not run: the whole corpus (proof.sh on u1, on your word), run_tests.py, the VIR self-test on the final tree, check.sh.

tools/uncond.py <base-vpr> <new-vpr> [-v]: takes C out of each chain guard, requires the base byte for byte (checkout paths normalized), maps identical; files only in <new> are listed. --selftest: 10 cases, 0 failed.

Baseline (7069d73016): every step rc 0 [R: S/base/steps.txt ends ALL at 21:49:22Z].
- self-test 5867 lowering, 1841 rejection cases, 0 problems; regeneration 18,471 .vpr + 18,471 maps, 0 missing (1517 s at -j 4);
- rejections 6,932 runs, 9,932 lines (627 s); raw texts 6,932 files in S/base/rej-out, exit statuses [2] (529 s).

Processes: only the watchdog (pid 1309920, mine, to stop at the session's end; no kill logged). u1: not frozen by me.
