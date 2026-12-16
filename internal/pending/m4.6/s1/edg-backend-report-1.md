# edg-backend report 1: the build is in

Outcome: `build/env.sh` and `build/cerastes` exist (2026-12-15 22:29 UTC; checked 22:30 UTC). [R]
- Submodules initialized with `--reference` to the main checkout's stores (edg, silicon, silver inside silicon, vlibc): `git submodule status` shows no `+`/`-`: edg `f6ef17b29e`, silicon `6b540aa45e`, silver `f02e7010`, vlibc `1636715f`. [R]
- `scripts/bootstrap.sh`: exit 0, 2m32s wall (log `build/m4.6/s1/edg-backend/bootstrap.log`; it started ~22:27 UTC). [R]
- `. build/env.sh`: CERASTES_ROOT = this worktree; Z3_EXE (4.16.0), SILICON_JAR, CERASTES_JAVA (jdk 17), CPFE, CERASTES_FE all under the worktree. [R]
- Present: build/cerastes, build/cerastes-fe, build/cerastes-vir-selftest. [R]
- Note: `git status` shows `doc/modules/ROOT/pages/memory.adoc` modified; not by me (bootstrap does not touch doc/ sources; another agent's edit). [R: git status --short]
Next: the baseline (report 2).
