# edg-backend-b report 3 (S13 session 1): after Audit F, B1 and N1 (to 16:44Z, 2026-12-24)

**Outcome: `tools/unnest.py` reads the root payload row and closes N1; `internal/encoding.md` says what `lower.cpp` now does (`h.depth > 1`). Nothing open.** [R] = run or read this session.

## unnest.py [R]
- (C2, payloads): accepted at the root only in a fold with nested blocks, right before the root's `fold`, one row per payload and site in order (required there, forbidden in a fold of depth 1); its map entry is read against the root's separation row, as the nested ones are. Dropped from the new file like them.
- N1: a nested fold of a predicate with no root fold in its file is compared with a root fold of the same predicate from any file of the base tree (rows, Viper ids and categories; **not the message texts**). `NOTE:` is gone: `CROSS:` lines say what closed it, `OPEN:` fails the run.

## Runs [R]
- The payload programs, frozen base against a copy of `W/build/cerastes` of 11:41 (C23, no Silicon): 5 changed, 0 unexplained.
- `mutate_rootpay.py`: 9 of 9 refused (row dropped at a call and at a return, doubled, over another payload, behind the fold, before the nested blocks, map text, map row, in a fold of depth 1); the unmutated pairs pass.
- The auditor's `mut_unnest.py` at every nested row (`mut_n1.py`, with one library file in the base copy): 243 of 243 drops refused, the 59 of the two folder programs included.
- Default mode, `base/vpr` and `f1/vpr`: the same 174 changed and 6 refused as before (edited doc sources); 10 files `CROSS`, 0 `OPEN`.
- `--item18 f1/vpr il-analyst-b/vpr`: rc 0, 8 files of 4 programs, as his report. `--both`: the same 6 refused. `mutate18.py`: 23 of 23 still refused.

## One thing for the next proof [R]
Both trees of an `--item18` run must be built WITH B1's fix. `f1/vpr` and `il-analyst-b/vpr` as they stand predate it: they hold `own_deep_payload_beside_site.c` and the two `record_also_site` programs without the root row (identical in both, so
`--item18` skipped them and passed), and the tool now refuses that form when it reads such a file. Regenerate both; a fixed tree against an old one would show those programs as unexplained.
