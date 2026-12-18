# go-c1b (orchestrator, 2026-12-18 00:12Z): Part C1's fix round after Audit C1

Audit C1's report: `build/m4.6/s5/auditor-c1-report.md` (probes under `build/m4.6/s5/auditor-c1/`). Record 0075's new paragraph
**"Amended after Audit C1"** (g) to (k) is the rule text (read it; it wins). The worktree holds C1 as frozen in `frozen/c1` (snapshot
`refs/tmp/m4.6-s5-c1`) plus the test-mutator's later test edits; C2's designers are reading, not writing. One build, one freeze
`build/m4.6/s5/frozen/c1b/`, by the edg-backend after both parts are in.

**edg-backend-c3 (encoder, `src/backend`):**
1. **B1** (record (g)): a string literal reached through a `generated_default_arg` operand (`encode.cpp` ~24951, the call's argument
   loop; and anywhere else a default argument's tree reaches `literal_node_of`) is refused, M8, tag `unsupported_expression` (or the
   tag the site uses), text "a string literal in a default argument (each call may evaluate it to another object: M8, record 0075
   item 10 (g))". Positive identification: the refusal keys on the front end's flag, and a default's tree shared by several calls
   (`= id("abc")`) is refused too. Probes: the auditor's `p/a4b_defarg_decl.cpp`, `a4c_defarg_range.cpp`, `a4f_defarg_call.cpp`,
   `a4g_defarg_offset.cpp`, `k/q12.cpp` (a default beside a written literal: the written one stays accepted).
2. **B2** (record (h)): `#embed` in a verified file is refused, M8, at the directive's line (`src/backend/pp_scan.cpp` knows the
   directive; positive identification of the directive in the program's own text, every form: `#embed` alone in braces, after
   other elements, with `limit`/`prefix`/`suffix`/`if_empty`, `__has_embed` if it can feed a value). Probes `k/em3.c`, `em5.c`,
   `em8.c`, `em9.c`. Deliver it as its own patch `build/m4.6/s5/fix-embed.patch` (it is older than C1 and gets its own commit).
3. **Messages** (record (j); report should-fix 4): `*"abc" = c` and `*("abc" + 1) = c` refused with "writes to a string literal";
   `__builtin_strlen("abc")` in a C file gets a text that does not speak of C++ folding.
4. `internal/encoding.md`: the default-argument sentence corrected, (g), (h), (j).
**il-analyst-c3 (VIR, `src/vir`, `src/viper`):**
5. **Should-fix 1** (record (i)): the share lent from a literal at a string or read-range call is capped by the holder's own group
   share of that literal (no more than half of `write / (L + 1)`), so that equal-content literals held beside it cannot push the
   amount past what the holder holds of that literal's unquantified liveness chunk. Probes: `k/s3.c`, `g/v6.c` (C and C++),
   `g/v7.c`, `k/t4.c`, `g/v3.c`, `g/y4.c`, `k/u6.c`, `k/t3.c`: each must verify or fail with a mapped error, never exit 3. Show
   with a must-fail twin that the cap cannot hand out more than the holder has.
6. **Should-fix 2**: a holder's `ensures` group rows get map entries (`permission`, "the function does not give back the share of
   the string literal \"...\" it holds (record 0075 item 9)"), so `k/t1.c` fails with a mapped error at the right line, not exit 3.
7. Self-test cases for 5 and 6 in `src/viper/selftest_cases68.inc`; every old self-test output identical to `base/selftest`.
**Proofs on frozen/c1b** (the edg-backend, as for frozen/c1): `cerastes --selftest`; the VIR self-test against `base/selftest`;
`format.sh --check`; regen + `vprdiff.py` against `base/vpr` (every existing program identical) **and** against frozen/c1's
regeneration for the new tests (list every `lit_*` file whose Viper changed with the reason: only those the cap or the map touches);
`rejections.py --base` + `rejtexts.py` (only the new pins and go-c1.md §3's set). Then a scoped re-read by the auditor (30 minutes).
