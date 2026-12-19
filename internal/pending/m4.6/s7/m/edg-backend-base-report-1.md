# edg-backend-base report 1 (S7): baseline at 506c145d is ready

Outcome: all of step 1 and 2 done, no problems. [R] = outputs of this session under $S=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s7.

- Side worktree $S/base-wt (detached 506c145d); third_party/{edg,silicon,vlibc}, build/{edg,tools,toolchain.env} symlinked to $W's; build/env.sh a sed-copy pointing at base-wt (CERASTES_EDG_SRC_ACTIVE kept as the real $W/third_party/edg so scripts/cerastes-fe.sh accepts it). Own build/cmake (Ninja, Debug, clang-21; CERASTES_* settings from $W's cache). `ninja -j 6 cerastes cerastes-fe cerastes-vir-selftest`: 118 steps, 1 min 7 s. [R: edg-backend-base/build.log]
- frozen/base/{cerastes,cerastes-fe,cerastes-vir-selftest} + SHA256 + README (README last). cerastes sha256 dda701b4..., fe eb5415cb..., selftest 6e0e95b0.... Keep base-wt (include/ path compiled in).
- base/st: 4626 lowering cases, 1282 rejection cases, 0 problems; lint `CERASTES_JOBS=1 lint_viper.py st/*.vpr`: 4626 files clean (st-lint.txt). (Session 6 had 1281 rejection cases at its h freeze; the tip has 1282 [R: this run's output; I did not compare further].)
- base/vpr: regen_vpr.py -j 3: 12100 files expected, written 12100, missing 0, 333 s (regen.log). Corpus lint: 12100 files clean (vpr-lint.txt, about 24 min).
- base/rejections.txt: 4557 runs, 6693 lines (scalar/negative 1093, memory/negative 2493, vlibc/negative 162, annotations/negative 519, annotations frontend-error 290), no MISMATCH printed [R: rejections.out]; rej-out/: 4557 raw files, every run exit 2 (rejtexts.out "4557 runs [2]"). Rejections ran from base-wt with the default --bin-dir (base-wt/build): --bin-dir frozen/base is refused without a cerastes-fe.sh wrapper there; the binaries are the same files (sha256 checked equal to frozen/base/SHA256).
- Texts in rej-out quote base-wt paths (normalize $S/base-wt vs $W when comparing).
- base/DONE written. No processes of mine are left (ps checked). Edited nothing under src/tests/scripts/internal. Worktree status has only others' edits (internal/questions.md, scripts/lint_viper.py).
Waiting for the pre-registered proofs of each commit.
