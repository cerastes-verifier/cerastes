# edg-backend report 3 (S18 session 2, decision 6), 2026-12-27T22:41:04Z
1. In: encode_body calls b_.settle_chain_conditions(f) behind settle_kept_loops(f), before check_program. encode.cpp CHANGED since report 2: final at 22:39:03Z, sha256 a12e630eeb2a7f55 (also: the "probe stands for" words removed; format.sh's alignment of two comments). A tree cut before this time lacks the call. encoding.md: one sentence.
2. Other body sites: only the dispatcher builder (encode.cpp ~35932), which makes no chain step; templates and lemmas go through encode_body [R].
3. Build of cerastes, cerastes-fe: rc 0, no warning (self-test binary not rebuilt: il-analyst-V2 is in its cases).
4. 55 chain programs against S/base/vpr (220 files): 4 differ = the flip and own_via_unset_link_mended.c x 2 modes, each only "(v_have__1 != 0) && "; guarded is the base's again; maps identical [R: uncond.py 0 failures].
5. Drafts (45 files, 90 runs, text of 17:4x local), hook only, no Silicon: 86 keep Viper, lint_viper clean, no internal error.
6. 4 runs refused, the same by frozen/w0: negative/own_via_cond_limit_call.c L27, own_via_cond_later_use_mended.c L66 and L86 (atom beside a predicate instance, 0069 item 4): for test-mutator.
7. Not run: Silicon, the whole corpus, run_tests.py, the self-test. No counsel call. Running: watchdog 1309920 only.
