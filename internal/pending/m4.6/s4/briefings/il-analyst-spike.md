# il-analyst-spike, M4.6 session 4: question 617's design spike on `strcmp`'s quantified-permission cost

Read first: `build/m4.6/s4/briefings/common.md`. Then: `internal/questions.md` questions 615 and 617 (the owner's
answer: "pin it, spike next"); `build/m4.6/s4/from-s3/il-analyst-spike-report-1.md` and `-report-2.md` (session 3's
spike: which caller shapes are slow, the Z3 statistics: 79 % of 6.8 M instances in Silicon's `qp.psmValDef*`) and its
scratch and tools copied to `build/m4.6/s4/from-s3/il-analyst-spike/` (`tools/tom.py`, `tools/sil.sh`,
`tools/silqi.sh`); record 0075 items 3 to 7 (the string atom as a range, `str_fz`), item 14 (the contracts, the helper
`__vlibc_bytes_equal` with its two `ensures`, the measured table and the listed limit); `internal/notes/m4.6.md`
"Session 3" (strcmp's clean times). You are the second il-analyst: **no file of `src/`, `tests/`, `scripts/` or
`doc/`**; everything under `build/m4.6/s4/il-analyst-spike/`. Role name: `il-analyst-spike`.

## The question

`strcmp` (vlibc's `<string.h>`, record 0075 item 14) is slow to verify in its callers: two string parameters 42 to 65
s, two range parameters 105 to 145 s, two local arrays 215 to 435 s, a caller of `strcmp` and `strlen` in one
expression over two string parameters 102 to 226 s and over three past 300 s. The cost is Silicon's
quantified-permission machinery. The tests near or past 300 s are in `tests/long/vlibc/` and some forms are left out
(`internal/pending/m4.6/s3/left-out/`). The spike asks whether **a different Viper encoding of the same rows** (or a
Silicon option) brings the slow shapes down, with no new trust.

## Outcome table (decided before you start; an outcome outside it is reported, not acted on)

| Outcome | What follows |
|---|---|
| **Go (encoding):** a hand-made Viper form of the same contracts that verifies the two-local-array `strcmp` caller (`tests/long/vlibc/string_strcmp_equal.c`'s shape) **under 60 s clean**, its must-fail twin still failing at the same row, the two-string-parameter caller no slower, with **no `inhale`/`assume`, no axiom, no new trusted text** | the orchestrator asks the owner at once, with the cost: which record items and lint rules change, which existing programs' Viper and maps change, sessions |
| **Go (Silicon option only):** an option of the pinned Silicon that does it | the owner's question too: it changes every program's run (a corpus timing would be needed) |
| **No-go** within the time box | the limit stays listed (record 0075 item 14), home M8 (performance); your report is the evidence |

**Time box: 3 hours of wall clock from your first Silicon run.** Candidates to weigh first on paper (pick at most
three to measure; say why): fewer quantified-permission chunks per array at the call (the callee's two string atoms,
`__vlibc_bytes_equal`'s `reads_range` preconditions and `str_fz`'s wildcard read over the same cells merged or
avoided); `str_fz` without its wildcard read precondition but with the same meaning; the helper over a sequence of the
cells taken once (`Seq[Int]`) rather than over the heap; a Silicon option that touches the QP snapshot maps
(`third_party/silicon`'s option list: read it, never edit it). Use the encoder's real Viper as the starting point:
generate it through the regeneration hook (`--cerastes_verify_selftest=silicon_timeout --keep-vpr=...`) with
`build/m4.6/s4/frozen/s3end/cerastes` (or the base binary `build/m4.6/s4/base/bin/cerastes` once its README exists),
then edit copies by hand.

## Phases

1. **Now (no Silicon):** read, generate the starting Viper for the measured shapes (two local arrays; two range
   parameters; two string parameters; the `strcmp`+`strlen` caller over two string parameters), write the candidates
   and their hand-made Viper, and a plan of the runs. Write `il-analyst-spike-report-1.md` and hand back. The
   orchestrator gives the go for phase 2 when the machine is quiet (other agents' test runs would spoil the times).
2. **On the go:** Silicon **one run at a time** (`setsid timeout`, the driver's Silicon command line as `tools/sil.sh`
   has it), `uptime` before each run, a time above load 4 marked as an upper bound; the baseline form first, each
   candidate and its twin after it. After every run: `ps` for z3/java of yours, kill the group. Write
   `il-analyst-spike-report-2.md` with the table and the outcome row it lands in.
