# M4.6 session 4: details of the status entry

The status entry in `internal/status.md` ("M4.6, session 4") points here for its longer lists.

**Expectation corrections** (question 160, each reason in its header): `string_src_memset_local_array_bound.c`
(`byte_range` -> `unsupported_expression`), `string_src_memset_typeof_local.c` (-> `unsupported_type`), both refused
earlier at the same line; `string_src_forms_const_conversion.c` (-> `invariant-preserved` and `uninitialized` at L20);
`string_src_strcpy_terminator_first.c` (one postcondition -> two, never run before); `sysroute_twice.c` (L8/L9 ->
L9/L10); `sysroute_linemarker_chain.c` (a filler line before its include; its first run showed SYS3 S2's position).

**Mutation** (record 0067 item 10): V2's ten new unkilled groups: six killed (two new twins, `--rows all`), four with
stated reasons (three equivalent, one implied by its sibling); 51 old and four renamed old groups to M4.8's list.

**Machines.** This workstation: no container of the session (two exited ones are older); the watchdog stopped (it killed
nothing), no prover or test run left; zombies 0 before and after; disk 277 GB used and 157 GB free at the start and at the
close (`build/m4.6/s4`, three worktrees, three snapshot refs and the bundle removed). The box: container `m4.6-s4-check`
removed (others' kept), nothing of the session running; zombies 0 before and after; disk 483 GB used and 347 GB free
before the check, 484 and 346 after (the lane's clean rebuild); bundle and `refs/tmp/m4.6-s4` removed; the lane
`~/cerastes-e1e2/base` kept, detached at `152babff`, with the check's log.

**The full check** (the box, `CERASTES_LONG=1`, at `152babff`, 17:29Z to 20:07Z): green. 28,044 tests passed, 0 failed,
12 skipped (eleven macOS-only tests and the directory of VeriFast's unported originals); native runs clang 5,427,
GCC 5,427; the long tier ran (the moved twin passed in both modes); Viper lint 11,350 files clean; VIR self-test 4,487
passed; headers 9,990; walker oracle 0 failed; docs built.

**The session's state log:** `orchestrator-state.md` in this directory. **The tools that cut the commits:** `tools/`.
