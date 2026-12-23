# edg-backend-e report 1 (M4.7 s3, Part E step 1): the guard is written and does its work

**Outcome: done, no STOP.** `$S/c3/register_attributes.cpp` = `HEAD:src/backend/register_attributes.cpp` plus one
`#if !EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` / `#error` block after the spec-only guard. No flag on any attribute. Nothing
in `$W`'s tree was edited. Diff: `$S/c3/guard.diff` (6 added lines). [R]

`-fsyntax-only` with the file's own compile command (`$S/c3/syntax.py <compile_commands.json> <file>`), `nice -n 19`:
- pin headers (`build/cmake`, `third_party/edg` f6ef17b29e, `build/edg/src/includes`): exit 1, exactly 1 error, the
  `#error` at line 44 (`$S/c3/syntax-pin.txt`) [R]
- series headers (`m4.7-edg/build/override/cmake`: `m4.7-fork/src` at 0fb5ec0fc8, clean, and
  `m4.7-edg/build/override/edg/src/includes`): exit 0, no output (`$S/c3/syntax-series.txt`) [R]
- control, HEAD's file against the pin headers: exit 0, no output [R]

clang-format 23.1.3 with `src/.clang-format`: the file is unchanged. [R]


## Step 3: the proof on the box at 8d1a8f552f3d4863e72af9abc9800ef26eb66999: PASS, no STOP, no difference [R]

Lane `matt@clang4.cpp.al:~/cerastes-m4.7/base`, container `m4.7-s3-edg`, 24 jobs, 16:09Z to 16:21Z. Driver
`$S/c3/step-e.sh` (on the box `build/m47s3/part-e/`), compare `$S/c3/compare-e.py`; logs copied to `$S/c3/box/`.

**`scripts/edg_tree.py check` passed (exit 0)**, on the host before the build and in the container after it
(`box/logs/treecheck.log`), and `describe --verify-build` passed too. It printed:

    EDG tree: fork third_party/edg @ 0fb5ec0f (gitlink, clean, NOT YET PUSHED to origin/cerastes)
    warning: the pin 0fb5ec0f is contained only in fork-local/cerastes: the owner must push the fork's cerastes branch (cerastes-verifier/edg-compiler) before cerastes main (decisions 0009, 0066)

**Setup.** Objects from two bundles (`c17d04a6..refs/tmp/m4.7-s3-c3`; the clone's `f6ef17b29e..cerastes`). Lane HEAD
8d1a8f55 (detached), submodule 0fb5ec0f, `refs/remotes/fork-local/cerastes` = c7c4769bca; both trees clean. Clean
build: the old pin's `build/edg` and `build/cmake` were moved (not deleted) to `build/m47s3/part-e/old-build/`;
`scripts/bootstrap.sh --build-only` took 84 s; `edg-tree.stamp` says head 0fb5ec0f, dirty 0; both new binaries hold the
series' string "attribute of a typedef" (2 matches each).

| What | Result against `build/m47s3/base-*` |
|---|---|
| `regen_vpr.py -j 24` + `vprdiff.py --strict-new` | 13376 entries, 13376 identical, 0 differences; 0 allowed, 0 unexpected |
| byte compare of `.vpr` and `.map` | 13376 + 13376, 0 gone, 0 new, 0 differ; only `MANIFEST`'s run-id line differs (the step's `diff -rq` rc=1 in `steps.txt` is that line) |
| `rejections.py --base` | 4908 runs, 7050 lines, "identical to build/m47s3/base-rejections.txt" |
| `rejtexts.py` | 4908 files, 0 differ, first line included |
| walker listing + diagnostics (`listing.py`) | 10118 files (exit 0: 9177, 2: 803, 4: 138), 0 differ |
| golden and front-end tests (`run_tests.py -j 24`, the 604 files) | 1448 passed, 0 failed, 2 skipped (macOS only), native-ok clang 381, GCC 381 |

**The three annotation negatives** (`requires_on_typedef`, `requires_on_alias`, `requires_on_function_pointer`): run
`-v`, 11 passed, 0 failed; each raw output is byte-identical to the old pin's: error #1835 `attribute
"cerastes::requires" does not apply here` at line 8 (col. 25, 25, 20), category `wrong_entity_for_attribute` line 8.

**Box state.** Other users' CI ran at the same time (load average up to 231); no test of ours failed and nothing was
rerun. The lane is left at 8d1a8f55, built against the new pin, `git status` clean; container `m4.7-s3-edg` stopped, not
removed. No process of mine is left; no zombie at 16:21Z. Nothing was pushed; nothing was changed in `$W`'s tree.
