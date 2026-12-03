# lint-owner report 9 (M4.5e2 session 1: the lint over test-mutator-3's 12 files on e2-jb2), 2026-12-02 23:45 UTC

Copied (`cp -a`) lane work's `e2-t19-vpr` (MANIFEST included; 24 `.vpr` + 24 `.map`: 6 positives and 6 `_wrong` twins, two modes each: ptr_arith_copy_cond, ptr_step_owner_alias,
ptr_step_main_alias_loop, ptr_step_main_null_loop, ptr_step_global_alias_loop, ptr_step_member_alias_loop) into lane lint `build/e2-t19/`. Lane lint is at refs/tmp/e2-lint08 (e2-jb2 + my testdata), `git status --short` empty;
`scripts/lint_viper.py` md5 aa1469078ea236105ae3cf3144f5f195 (unchanged all session). One run, window table (32 jobs allowed; lintcmp at 32).

| check | result |
|---|---|
| plain `lint_viper.py build/e2-t19/e2-t19-vpr` (MANIFEST tie) | **"24 files clean (run 20261202T234137Z-bf2a13df)"**, 0 problem lines |
| `lintcmp.py --base build/lint-base-b9a35f5c --new .` over the same | 24 files; base 0 problem lines, new 0; new-not-in-base 0; gone 0; newly refused 0; newly clean 0 |
**No file refused; nothing blocks Commit 4 from the lint.**

ptr_arith_copy_cond.c (one line, as asked): yes, that is what I see: the copy's source base is `v_copy_base__4 := t__9` (line 182 of the c23 file), a plain Viper local assigned once from a temporary that holds the conditional value, so the lint's
slot-root/chain reading sees a variable root (`member(v_copy_base__4, 0)`, `t__12 := loc(member(v_copy_base__4, 0), 0)`, then the guarded `if (t__11 != t__12) { ... copy_arr_int(t__11, t__12, 2, t__13) }` with the three source rows over `t__12`) and
has nothing to read inside the conditional: it lints clean because the base is opaque to it (question 484, an S9 admission), not because it checked the conditional's arms.

Token count: not known to me. State file updated. No other run.
