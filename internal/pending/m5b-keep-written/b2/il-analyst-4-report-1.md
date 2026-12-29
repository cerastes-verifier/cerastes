# il-analyst-4, report 1 (M5b keep-written b2, 2026-12-28)

Paths below are under `build/m5b-keep-written/b2/`.

## Outcome

- **Item 1** (deduced types, file-scope deduced objects, `__alignof__`/`sizeof` of types; also `decltype(E) v = E`, deduced return
  types, `new auto`, `auto &&`): on dev2 no accepted program has another object type in gcc 16 or clang 21, **except** `__alignof__`
  of a function type (ALERT 1). `auto &&` and `new auto` are refused. On dev9 (`check/ded-dev9.log`): 0 alerts in every program, C and C++.
- **Item 2** (lengths of literals): `il-analyst-4/lengths.md`. Without a raw prefix all three agree (length and bytes) if the
  source is well-formed UTF-8. Raw literals differ in a `#define` replacement list (newline, splice) and wherever backslash,
  blanks, newline stand in one.
- **Item 3:** `check.py` on dev7 and dev9: 0 alerts, C and C++. The three lifted groups are gone from the over-refusals; what
  matches their patterns still is refused by design (a function type under `sizeof`; a null arm of a refused spelling).
- **dev8 + p3all** (your re-probe): nothing that I tried verifies wrongly. 211 differing literal rows x 5 readers: 0 accepted on
  each. 1,701 reader programs (9 literals x 9 placements x 21 readers): p3all accepts only argument forms whose lengths agree.
  The two halves were probed apart there; then **asm1** (the assembled tree, built while I ran): 211 rows x 5 readers and the
  1,701 reader programs, 0 accepted of the differing forms; the probes of alerts 1 to 4 are all refused; controls are accepted.

## Alerts sent (all verified by a run of a binary)

1. `__alignof__` of a function type: 1 here and gcc, 4 clang (C). Closed in dev7.
2. A raw literal with newline or backslash-newline in a `#define`: other contents and length; `char b[sizeof(M)]` verified 5
   against 4 on base. Also on a stock upstream build.
3. A `u8` literal with bytes C0 AF behind a macro: 2 here, gcc 3, clang rejects. Also: through a macro, prefixed and raw literals
   were already accepted as a bound on base (record 0084 C3 (ii) says ordinary only).
4. Raw literal with backslash, BLANKS, newline: gcc drops the blanks (6 against 9); verified as a macro argument on base and p3,
   and directly on dev6. It corrects my alert 2's "as an argument agrees".

## For you

- EDG drafts in `drafts/`: **0048** (raw literal in a `#define`), **0049** (splice blanks restored after the newline, GNU/Clang
  emulation), **0050** (`__typeof__` of an lvalue drops qualifiers, C, emulation only). All reproduced on unmodified upstream
  `6c9d69db9f` (my own build, not `edg-backend-F/edg-up`, whose source was the 0046 worktree). `internal/edg_bugs/README.md`
  needs their three index lines. 0047 in `internal/edg_bugs` is another agent's (the file that cannot be opened).
- Over-refusals that stay on dev9 and are not of the three lifted groups (`check/over-dev9.txt`, `check/cls-dev9.txt`): comma,
  other null spellings, `u8` in C, calls through a function pointer (`r_fp()(1)`), `c ? a : a` over arrays, `c ? nullptr :
  nullptr`, `(void*)0` as an arm in C++.
- dev8 refuses every raw literal with a line end as a bound, also direct ones on which all three agree (over-refusal, by rule).

## Deviations and what was not run

- The drafts' numbers changed twice as told (first 0047, now 0048 to 0050).
- Added programs beyond the briefing (`decltype`, return types, `new auto`, `auto &&`, the literal readers).
- Silicon ran only for the few confirming probes; everything else under the hook. No `run_tests.py`, no EDG suite, no `-std=gnu*`
  lengths, no `#`-made strings in the length table (record's own 40,488; a small set in the reader sweep). No counsel call.
- A deduced-types run on dev7 was stopped half way when dev9 was named (C part done, 0 alerts in what it printed).
- Removed at the end: my upstream worktree and build (`git worktree remove` in the EDG clone) and scratch directories.

## Rerun

    il-analyst-4/check/run-check.sh <frozen name> [jobs]      # il-analyst-3's check.py, out in check/out-<name>
    il-analyst-4/check/run-deduced.sh <frozen name> [jobs]    # check/ded-<name>
    python3 il-analyst-4/lit/verify_rows.py <frozen dir> <out.tsv>; python3 il-analyst-4/rd/readers.py <frozen dir>...
    python3 il-analyst-4/lit/lengths.py <cerastes-fe> <out.tsv> [--macro 0|1|2]; lit/sum.py, lit/tab.py
    python3 il-analyst-4/tf/types.py <frozen dir> <out.tsv>
    (all with TMPDIR=il-analyst-4/tmp after `. build/env.sh`)
