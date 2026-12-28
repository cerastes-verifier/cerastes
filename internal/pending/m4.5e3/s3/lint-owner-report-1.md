# lint-owner report 1: phase 1 (the rules), M4.5e3 session 3

The rules: `build/m4.5e3/s3/lint-owner/rules.md` (sections 0, 1, (a) to (e), open points).

## Run
Read only. No edit under `scripts/`, `src/`, `tests/`. Four probe programs emitted with the `silicon_timeout` hook into `S/lint-owner/probe/` (no prover proof run). No test or lint run. T-S's fixtures did not exist yet.

## Found while reading (beyond the briefing)
1. The leaf table rule types a root only by the head witness or a callee's: loop and `check` rows speak of `v_`, `ga_` locals, so it needs a typed-local rule before anything can be admitted.
2. No rule judges any consequent of a loop's framing, bound or flag row today, scalar ones included. The new rules judge leaf rows only.
3. A binder-free member read (`p->m`, `p[r].m`) on an `invariant` line is refused by `address_term_problem` today, and record 0082 item 1 accepts it in a loop: admitted by rule A4.
4. The framing test of an entry value and of the current read are the same text for a range over a parameter: the lint cannot tell them apart there, and need not.

## For the orchestrator (nothing blocks)
- Rules A5 and B-presence ask that a leaf read's framing, flag and bound rows are there. Record 0082 item 11's "Of a row: that it is there at all" then no longer holds for leaf rows of a loop or `check`: the record's words change with this part.
- Item 11's list gains, for loops and `check`s: the wrong sibling leaf everywhere alike; a binder-free `p->m` row against the sibling's cell place; `check` wildcard rows (no verdict depends). Carriers are test-mutator's (rules.md (e) 1 to 4).
- Pointer locals as roots (`const struct P *q = p;`) are refused by the lint (no type); item 1 does not name the form. A test that writes one turns the lint stage red until it is added.

No `counsel` call (0 of 3). No permission denied. No process of mine left.
