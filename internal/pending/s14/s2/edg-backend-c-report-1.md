# edg-backend-c (third instance), report 1 (S14 session 2, 2026-12-25)

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2`.

## Outcome
Both tasks done. Nothing in W was edited or staged; on clang4 only read-only commands ran (no lane, no container, no check). No counsel call. No process of mine is left.

## Task 1: `S/edg-backend-c/encoding-e.patch`
- [R] `git -C $W apply --check` passes against `internal/encoding.md` with sha256 `b44f6f99cae8cfc7...` (Part F's text in it); 32 lines added, 2 changed. The copies it was made from: `S/edg-backend-c/enc/`.
- New block "Lists owned through fields (... question 1421; S14 Commit E ...)" behind record 0073 item 18's "Part V" block: why, what is written (the three lines), the map row, the internal errors, where,
  why sound, who checks what. Three pointers: section 3 "Returns.", the Part B reader bullet "Where it stands", and the lint's "Landings" sentence (record 0038's part), which said a landing holds no written `unfold`.
- **Apply it with Commit E only.** [R] W's `lower.cpp` has no `guarded_unfold` yet: the text describes `il-analyst-l-b/q1421-after-part-f.patch`.
- **Check after lint-owner-b and Audit E:** the "Who checks what" bullet names `read_return_unfolds` and what it accepts as read from `S/lint-owner-b/scripts/lint_viper.py` at 10:34 local, a rule still being
  written [R]; `s1421_*` and `selftest_cases104.inc` come from the analyst's patch.

## Task 2: `S/tools/boxcheck.sh`, `S/edg-backend-c/fullcheck-plan.md`
- [R] `bash -n`, shellcheck: clean. `boxcheck.sh look` ran. A bundle of `s14~1..s14` was made, verified and removed. `prep`, `run`, `status`, `fetch`, `clean`: **not run**.
- [R] clang4 at 15:38:46Z: load 25.6 / 23.4 / 30.7 on 172 cores, 233 of 251 GB available, 362 GB free, 0 zombies; containers `cir-env` of others, `runner`, two `cerastes-vlibc-shim`, `fedora`; no lane `~/cerastes-s14`.
- **Recommendation: 24 jobs, 100g** (the cap outside 21:00 to 05:00 UTC; the last all-green run at 24 jobs took 2 h 37 min, `internal/status.md`). About 3 h plus a first bootstrap [I].
- `prep` needs a committed branch tip (at the look `s14` was at `cac04e8c37`, which `origin/main` holds: nothing to bundle until the next commit; the script then makes none). A joined tree needs a branch name.
- To decide: the joint check with S15 (the owner's rule) before `run`.
