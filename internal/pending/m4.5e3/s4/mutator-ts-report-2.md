# mutator-ts report 2 (M4.5e3 s4): the forms report 1 had not fixtured

**All four show the expected behaviour. No wrong twin verified without a planted fault. No stop.** Hand-built Viper (rows copied from
today's emitted forms, the block term swapped per `il-analyst-l/arg-table.md`), not emitted, not linted. Generator
`mutator-ts/gen_ts4.py`; `mutator-ts/table-fx.txt` 113 of 113 ok (reports 1 and 2 together); vacuity probes of the 8 new verifying
fixtures all reported (`vac5/out`). Times 7 to 20 s. No output was empty or verdict-less after `/tmp` filled; TMPDIR is now in `S/tmp`.

## 1. F3: applications over `g` in a contract (site: the range atom over `loc(GB_g(), 0)`)
| fixtures | expected and seen |
|---|---|
| g_apps_own (body writes `g[1] := 0`), g_apps_reads, g_apps_caller | verified |
| g_apps_own_fail, g_apps_reads_fail | 1 @ POST |
| g_apps_caller_fail (`g[0] == 5`) | 1 @ PRE |
| g_apps_noatom_one (no atom on `g`) | 1 @ FRAME, the f__wf row `false`; the method itself takes the guard's default |
No keep fact (iii) for a global argument; the f__wf ghosts are `hva_<m>__<g>_<st>(loc(GB_g__0(), 0), n)`.

## 2. Item 10 at a global
g_appq (contract and f__wf, `reads(g)`) verified; g_appq_fail 1 @ POST; g_appq_row_right (nothing said about `g`) 1 @ PRE;
g_appq_row_planted (that row left out) **verified**: the wrong contract passes, so the row needs its own must-fail test.

## 3. `apply_inv` over `s.a` and `p->a` (`s == sum_to(x, i)`, long long)
m_sum_loop_sa, m_sum_loop_pa verified; `*_write_fail` (the body writes the summed slot) 1 @ USER; `*_past` (count 5 at `i == 4`)
1 @ FRAME and nothing else: the framing row at the body end fails first and is assumed, so the count and bound lines are never
reported. **For the test writers: a count past the array in an application is `permission` in a loop and `precondition` in a
`check`, not `out-of-bounds`** (seen with the tool today on a named array: `proxy/past_loop.c`, `proxy/past_chk.c`).

## 4. `main`'s own contract: no correct program is affected
- `main` cannot have `requires` (`contract_on_main`) and cannot `ensure` `owns(g)` without it (0063 item 7), so no atom on a global
  stands in its contract: any read of a global there is already `permission` (tool, today: `proxy/mainc.c`, "the contract of `main`
  reads `g[1]` without owning it").
- main_app, main_fq (the F3 forms in `main__wf`): 1 @ FRAME; the count line is never reached (the path ends at the failed row).
- Hypothetical only (main_app_framed, main_fq_framed): were the framing row to pass, the application's pointer-shape and count rows
  would fail for want of `len(GB_g)` (shape is an `internal` row by 0062 item 7), and the quantifier would be fine. So il-analyst-l's
  limit 8.4 needs no edit unless something starts to frame a global in `main` without an atom.

## What I got wrong before the run
g_apps_noatom (two applications, predicted 2) was a bad fixture (its method kept a real inclusion); dropped, g_apps_noatom_one
stands for it. Counsel calls: none. No process of mine is running.
