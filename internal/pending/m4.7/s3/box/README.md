# The proof of a commit object on the box (M4.7 session 3)

Lane `~/cerastes-m4.7/base` on `matt@clang4.cpp.al`, image `cerastes-e1d:26.04`. First look at `docker ps`: nothing of ours beside another session's full check.
1. Here: `git bundle create <f> <common commit>..<ref>`, `scp` it; there: `git fetch <bundle> <ref>`, `git checkout --detach`, the submodules, `git status` clean.
2. A container with `docker run -d --init --memory 120g --name <row>-<session>-<what> -v ~/cerastes-m4.7/base:/work/cerastes -e CERASTES_CI_PROFILE=ubuntu-26.04 -e CERASTES_JOBS=24
   cerastes-e1d:26.04 sleep infinity`, and in it `step-b2.sh` (change its directory names): build, `edg_tree.py check`, regeneration + `vprdiff.py`, `rejections.py --base` +
   `rejtexts.py` (compared by `compare-b2.py`), the new tests (`timed.py` over `run_tests.py`; the list from `git diff --name-only --diff-filter=A`), the self-test, the lint over its
   output and the new tests' Viper. Twelve minutes at 24 jobs without load.
3. The baseline is a run of the same script at the session's first commit; `step2.sh` and `listing.py` (walker listings of every test) are for a change of the front end.
The full check: `../tools/box-wait-on-box.sh` runs there, waits until no other session checks, then builds and starts `CERASTES_LONG=1 scripts/check.sh`.
