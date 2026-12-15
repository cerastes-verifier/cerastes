# edg-backend (M4.5f3 session 6), Task 2: the sequence row's position in a lemma's contract (the owner's question 1, answer (a))

**Do this after Task 1 (the baseline) is written and BASELINE-DONE exists.** The rules of
`build/m4.5f3/s6/briefings/common.md` and your Task 1 briefing hold (files, share 6, report and state paths).

**The owner's answer (2026-12-15, the session's dialog):** fix it now, before Part X; **time box about one hour** of
work from your start (if it runs past that, stop, report what you found, and nothing is built: today's state stays,
documented, M8).

**The limit** (record 0074 item 16, "Listed limits", `internal/decisions/0074-ghost-sequences-and-ghost-code.md` about
line 470): a sequence operation's row (`cerastes_seq_at`, `_take`, `_drop`: the `out-of-bounds` rows of item 5) in a
lemma's `requires` or `ensures` is reported at the lemma's first line (the `CERASTES_LEMMA(` line), not at the clause's
line as in an ordinary function's contract: the nodes the sequence macros make inside the outer macro
`CERASTES_LEMMA(...)` take the outer invocation's position. The rows of the clause's own tokens are at their lines.
Pinned by `tests/annotations/negative/lemma_ensures_at_end.c` (`expect: error out-of-bounds @ L11`, the lemma's first
line; the clause is at L13); its twin `tests/annotations/lemma_seq_argument_drop.c`.

**What to do:**
1. Probe (15 minutes): confirm the cause with `--il_display` / the walker on the pin and on small variants: `_at`,
   `_take`, `_drop` in a lemma's `requires` and in its `ensures`, a `decreases` with `cerastes_seq_len` (no row, but
   say what position it has), nested operations (`_at(_drop(s, 1), 0)`), an operand that is itself a macro, and **the
   same operations in a lemma's body** (`CERASTES_CHECK(...)`, a lemma local's initializer, a lemma call's argument
   inside a lemma) and **in an ordinary function's `CERASTES_GHOST(...)` statement** (item 15 says rows of a ghost
   statement are at the statement's line). Say exactly which positions are wrong today.
2. The fix, by positive identification: where a row of item 5 (or another row a sequence node carries, e.g. item 6's
   `conversion` row of a length) is given its C position, a node whose position is the `CERASTES_LEMMA` invocation's
   (the macro's own expansion position, not a token the user wrote at that line) takes the position of the clause it
   lies in (the `requires`/`ensures` attribute's own argument position, or the nearest enclosing node with a position
   from the user's own tokens: say which and why it cannot pick a wrong line). Scope: **the lemma's contract**, which
   the owner approved. If the probe shows the lemma body or ghost statements have the same fault, report it with the
   list of existing tests whose map or `expect:` line the wider fix would move, and do not widen the fix without the
   orchestrator's word.
3. Proof: build (`flock`), freeze `build/m4.5f3/s6/frozen/q1/`, regeneration against `build/m4.5f3/s6/base/vpr`
   (`scripts/regen_vpr.py` and its compare: list every file whose `.vpr` or map changes, and for each say it is a
   lemma-contract sequence row moving to its clause's line; **any other difference is a STOP**), the VIR self-test
   (unchanged), `scripts/rejections.py --base` against `base/rejections.txt` (no change) and `rejtexts.py` (no change),
   `scripts/format.sh --check`. Then the pin's new line is what the test-mutator moves (the orchestrator briefs it):
   give the exact new `expect:` line for `lemma_ensures_at_end.c` and for every other existing test whose expectation
   would move (there should be none other; if there is, that is a STOP for that file).
4. Report 2 (`build/m4.5f3/s6/edg-backend-report-2.md`): the cause [R], the diff (files, functions), the proof's
   outputs, the time taken. Hand back; nothing is committed by you.
