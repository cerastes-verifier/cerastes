# edg-backend-c report 1 (S13 session 1): encoding.md for Part V, and fullcheck.sh reviewed (times UTC 2026-12-24, to 17:52Z)

**Outcome: both done. `fullcheck.sh <hash>` is safe to start by one command after the fixes below. One finding for you: Part V refuses a lemma the base front end accepts (F1).**

## 1. The patch: `S/edg-backend-c/encoding-v.patch` [R]
- Against `ef2ed86763:internal/encoding.md`; `git -C W apply --check` passes on W's present file; 41 insertions, 4 deletions; nothing written into W.
- A section "record 0073 item 18, S13 Part V" behind Part F's, and the older sentences of "Part B" (loaded pointer, `switch`, "one `Unfold` per named variable"), its "Loops" bullet and Part F's depth bullet amended.
- Code sentences read from `refs/tmp/s13-s1-v2` / `v1` (`encode.cpp`, `check.cpp`, `lower.cpp`, `vir.cpp`) [R].
- **To re-read when the lint lands:** its last bullet ("Who checks what") follows lint-owner-b's draft in `S/lint-owner-b/v/scripts/lint_viper.py` as of 17:46Z (`chain_unfold_problem`: in a loop only behind the root's own `unfold`; the tightened plain block site). It was not finished [R].

## F1. A lemma that reads a holder's link is now refused (no soundness content; fails closed)
- `S/edg-backend-c/probe/lemma_holder.c`: a lemma with `requires(cerastes_reads(*s) && cerastes_reads(*s->head) && s->head->value == 1)` and `CERASTES_CHECK(s->head->value == 1)` in its body.
- Through the no-Silicon hook [R]: `frozen/base` accepts it (stops at Silicon's zero timeout, exit 3; the lemma is lowered); `frozen/v1` refuses it, exit 2, `#cerastes-ghost: a fold or unfold of a list instance in a lemma`. Cause: the holder chain now gets an inserted `unfold`, which a lemma may not hold (record 0074 item 16).
- Not run: whether the base verifies it in Silicon [I: it should, the lemma holds the cells by atoms]. To settle: `S/tools/memrun timeout 300 S/frozen/base/cerastes verify S/edg-backend-c/probe/lemma_holder.c --std=c23`.
- No test or example has the form (T-V: four programs change). A getter cannot reach it: a predicate over a holder with an owning link is refused on both binaries, and a `pure` function takes no structure pointer [R].
- Choices: (a) keep, list it under record 0073 item 18 "Not built" with a pinned test; (b) skip holder chains in a lemma as in a loop (one condition in `inserted_unfolds`; the lemma's Viper is then the base's; record text "not opened inside a loop or a lemma"). I recommend (b); not built, it is not in the record. If (b), the patch's "A lemma" bullet changes.

## 2. `S/tools/fullcheck.sh`: read, partly dry-run, fixed (`bash -n`, shellcheck clean)
**Fixed** (before: `S/edg-backend-c/fullcheck.sh.before`):
1. The other-session guard looked for container names ending `-check`. S17 has `cerastes-s17` on the box now (created 17:00Z, only `sleep` in it at 17:49Z), which it would not see. It now refuses on any `check.sh`, `bootstrap.sh`, `run_tests.py` or `run_selftests.py` process on the host (`ALONGSIDE=1` overrides).
2. The full bootstrap now gets `CERASTES_CLANG_MAJOR=21 CERASTES_GCC_MAJOR=16`, as M4.7's lane was made.
3. `BUILD_JOBS` defaults to `JOBS` (24), not 48.
4. A failed 45-second look now prints the boot log even without an exit file.
**Dry-run** [R]:
- `status`: `container: none`, `lane: none`.
- The guard block alone on the box (read only): passes now, no lane created.
- Locally, on a source repository whose HEAD is detached and on no ref (as M4.7's base is): the lane clone, the bundle `ade5b775..<v2>` (817 KB), `bundle verify`, fetch, checkout, clean tree; the submodule commands with `--reference --dissociate` for Silicon, silver and vlibc (EDG's not run: same command, 115,000 files).
- The box: git 2.53.0; 375 GB free; 239 GB available; load 2 to 14; image `cerastes-e1d:26.04` present (user `runner`, `JAVA_HOME_17_X64` set); base at `ade5b775`, no alternates, module stores present; the pins are unchanged and on the public `cerastes` and `main` branches.
**Not run:** the container, the bootstrap, the check, `fetch`, `clean`.

## Timing
- M4.7's last check: 2 h 17 min at 24 jobs; a fresh lane's bootstrap was about 5 to 8 min (M4.7 s1, at -j48) [R: its report]. **Expect about 2 h 30 min.**
- With M4.7 planned about 20:00Z to 22:00Z: a start after about 17:30Z cannot end before theirs begins. Start ours after theirs ends (the guard enforces it while their processes run), or agree an order with them; and before S17's. After 21:00Z the box has no job cap.
