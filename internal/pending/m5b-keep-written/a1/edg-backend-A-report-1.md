# edg-backend-A, report 1 (A0): all five items done; no commit in F; no counsel call

## Outcome
1. **F**: `.claude/worktrees/keep-written-fork`, branch `cerastes-keep-written` at `9a224d16f2`, unchanged. Upstream main is still `6c9d69db9f` (ls-remote). Nothing else done in C but the worktree add and one `bundle create`. [run]
2. **Lane and builds** (`mborland@192.168.1.167:~/cerastes-lanes/keep-written`): `up` = stock `cpfe` and `cpfe-cp` of `6c9d69db9f`; `pin` = stock `cpfe`, `cpfe-cp` and `cerastes-fe` (W's CMake at `bb6ded467d`, vlibc `3d992b46`) of `9a224d16f2`. Run scripts `S/tools/rfe.sh`, `rcpfe.sh` (`GEN=1 TOOL=cpfe-cp` prints the generated C++: T-U's observable); `S/tools/BUILDS.md`; il-analyst told. `kwbuild.sh <label> <tree> [cerastes]` builds a new label (F needs a bundle into the lane's clone `tree` first). [run]
3. **Base suites** on `9a224d16f2`, `edg_x86_64` + `_cp`, six suites, 46,269 test files per configuration, about 30 min (`-j 14`, 27 GB container limit). Against the commit's expectations: 6 and 5 differences, **the same lines as M5b session 3's runs** (3 coroutine cases, `gnats/21769`, `cwg2881`, all only `--OUTPUT MISMATCH`; `cwg1835` in `edg_x86_64`). Base saved in `S/suites/base/`; `S/tools/cmp_base.py <results dir>` compares a later run with it. [run]
4. **T-C's compiler list** `S/tables/tc-compiler-list.md`: A, 204 raw-copy lines (`=` of a constant or an operand); B, 159 lines calling `copy_constant[_full]`; C, 632 lines calling 20 further functions that hand a constant or operand on; D, byte copies (one: `an_operand::copy_from`); E, blind spots. The 204 are identical by two independent compiler methods (AST search and `[[deprecated]]` copy members, 0 errors). Writes: `S/tables/tc-expr-writes.md` (`a_constant::expr` 121 assignments + 4 address-of; `local_expr_ref` 7; nested structs 28 + 6 + 6). [run]
5. **T-D** `S/tables/td.md`: only `changes`, `regressions`, `edg` recordings display a constant (95 files, 21 tests); those whose displayed constant could get a non-zero field (no `expr:` line, literal-like kind, an upper bound): 45 files, **19 tests**. [run for the counts; "could get the field" inferred]

## For you to decide
- **T-D's threshold** ("fewer than 40: printed always"): 19 by test, 45 by recording file (one test has a recording per configuration; 22 of the 45 are `default`/`edg_x86_64[_cp]`). I read "recordings" as tests, so printed always; my reading, not the plan's words.

## Blind spots to tell il-analyst or Audit M
- Code that neither build compiles: 8 call lines in `#if !IA64_ABI` branches (`lower_eh.c:1286, 2511, 6052, 6176`; `lower_init.c:2227, 2749, 3449, 12808`), listed in part E; a raw `*a = *b` there would not show.
- A union that holds a constant, copied whole, is silent (only `an_operand` is one, and its `operator=` is listed).
- Part C's callers are listed only for those 20+3 names; 129 functions copy out of a parameter of their own (mostly operand to operand).

## Left behind
Lane kept (18 GB: clone, `up`/`pin` worktrees, builds, `runs/base`); EDG's image (4.4 GB) on the old computer for the later runs. The throwaway tree `tc` and its builds are removed. No container, process or waiter of mine is running. Tools: `S/tools/{kwbuild,kwsuite,rfe,rcpfe,rsend,rrun-remote,tc_query,tc_writes,tc_memcpy}.sh`, `{tc_patch,tc_sites,tc_table,td,cmp_base,cmp_run}.py`, `docker-shim`.
