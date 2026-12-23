# lint-owner-5 report 10 (S16 s2): the lint's part of Commit 1m

**Outcome.** The patch is ready. The false refusal (m4.8.md (f)) is closed. The handed-in `commit1m-final.patch` had a NEW false
refusal of its own (not in any earlier report); it is fixed in this patch, so **do not land `commit1m-final.patch` alone**.
No crash on the shape the auditor named. `S2` = `build/s16/s2`, `D` = `S2/lint-owner-5`. [R] = output produced or code read this session.

**Patch:** `D/commit1m.patch` (sha256 87600f7c35b7, 11 files: 4 scripts, 7 new testdata files; it contains the whole of
`commit1m-final.patch`; `git apply --check` on the s16 worktree passes) [R].

## 1. The handed-in patch, read and run
- It applies to 4a2a19c0. No `NameError`: `head` is defined again, and a file with a cell-only cover (`guard/u/u_cell`) lints clean [R].
- **Defect found: a legal contract it refuses that HEAD accepts.** Under a cover with ONE leaf (a `static` struct with one `int`
  member; an `owning struct one *s` parameter), `ensures(r, (c ? 1 : *r) == 5)` was refused ("picks among `1`, which is no chain").
  `leaf_cover_read` (`src/vir/lower.cpp`) returns null below two leaves, so the read of `*r` there is the plain `res.v_int`; the
  patch took every leaf term as routing. HEAD lints both probes clean, the handed-in patch refuses both [R: `D/p/q1_*`, `q2_*`].
  The L3 finding's closure was marked "lower.cpp not read for it".

## 2. The false refusal (done in about 10 minutes of the 60)
`contract_read` writes `D1 ? X.f : D2 ? X.f : ... : d`, `d` = `inv_dummy` (`null`, `false`, `0`); a `Di` may be `res == X`. It was
wider than (f) says: ANY read of such a member in an `ensures` beside the result was refused at HEAD, conditional or not (`s->b == 1`,
`old`-beside-`*r`, a pointer member, a `bool` member) [R: `D/p/q3` to `q7`]. All nine probes and `u_*` lint clean now [R].

## 3. What each hunk admits and refuses (`scripts/lint_viper.py`, over HEAD)
| hunk | admits | refuses |
|---|---|---|
| `_carrier_clause_problems`, `_carried_under_more` (from the handed-in patch) | nothing new | nothing new (moved code, for ablations) |
| `_route_framing_tail`, `_route_framing_link`; `links` leaves such a link out | `res == X ? X.f : T`, X a structure leaf, T = `d` of f's type, or `C ? X.f : T`; anywhere in an `ensures` | as before: another constant, another leaf or `res.f` at the end, a then-arm of another leaf further down, a chain link |
| marking (replaces `_route_reads_leaf`): a conditional with last arm `res.f` is a routed read iff (a) the cover's leaf terms name 2 or more leaves, or (b) its condition is leaf terms only, or (c) its then-arm is a conditional on `res` that is no framing read | a user's `c ? x : *r` / `c ? s->a : *r` under one leaf or none | under (a) every other then-arm (L3 finding 1); under (b) the collapsed chain and the constant-ended chain under ANY cover (also closes L4 point 3); under (c) a chain under a changed condition |
| `_route_cover_leaves` | | counts names, so `res == a \|\| res == b` counts 2 |

Why (b) takes nothing legal: a routed read's condition is `res == <member's address>`, and a contract can take no member's address
(`&s->a` and an array member used as a pointer are both rejected, `unsupported_expression`) [R: two probes].

`lint_mutate.py`: the handed-in `s16-route-then`, plus `s16-route-last` (the chain's last arm replaced by the constant).
Tests: `S16MemberReadTests` (4; testdata `member_read.{c,vpr,vpr.map}`, the lowering's own Viper, no-Silicon hook), one new assertion in
the L3 test, its ablation of `_route_leaf_cover` removed (the function is gone; (b) now refuses that text too), counts in
`test_lint_mutate.py`. No `expect:` line and no golden touched.

## 4. Proofs [R], all `CERASTES_JOBS=1`, final text (`D/final.sha256`)
| proof | result |
|---|---|
| `test_lint_viper.py`, whole (`CERASTES_REQUIRE_E2E=1`) | 2640 OK (1098 s) |
| `test_lint_mutate.py`, whole | 104 OK (196 s) |
| `lint_mutate --new <final> --base <HEAD export> --scope contracts --max-per-class 2`, 58 files (testdata, probes, session 1's `lm`, 20 of abc1's 50 files with a routed read) | 52 clean and mutated; **regressions 0**; every `s16-*` class 0 clean; `s16-route-then` 25 of 25 refused (21 clean at HEAD), `-last` 34 of 34 |
| lint over `abc1/vpr` | 12996 files clean |
| lint over `abc1/st` (as FILES: the directory has no MANIFEST) | 4890 files clean |
| 1006 sample `.vpr` of session 1 (`guard`, `lm`, `lint-owner/*`, `audit-l3`, `audit-l4/t1`), HEAD against final | newly clean: `u_leaf`, `u_none` only (both right). Newly refused: 22 files, all Audit L3/L4 mutants of the then-arm. No other line differs |

`check.sh` runs no `lint_mutate --base`: it runs only `test_lint_mutate.py`. The base run above is the audit's form.
`lint_mutate` counts no regression on a file HEAD's lint refuses (the member-read files among them).

## 5. Still clean, for the auditor
- A routed read replaced WHOLE by a member's framing read (`(res == a ? a.v : 0)` for `(COND ? chain : res.v)`): it is the text of
  `s->a`, so no text rule can refuse it. HEAD refused it. This is the one new admission of a wrong-if-mutated text; no class for it.
- `res == a ? b.v : d` (then-arm another leaf than the condition's) is no link and is judged by no rule, as at HEAD.
- Else-arm respellings, two edits (`t13`, `t14`, `t19`, `n3`), and Audit L3's notes 3 to 5 (`k1`, `k2`, `k9`, `k10`), as before.

## 6. Lines for the orchestrator (`internal/notes/m4.8.md`)
- delete (f): closed by Commit 1m;
- in (d) delete "a user's own `c ? s->a : *r` in an `ensures` where no leaf can cover" (admitted now); the other three stay [I: not probed again].
- record 0055 item 3's sentence on the lint ("a routed read under exactly its own leaf terms") stays true.

No process of mine is left. `S2/lint-wt` stays (scripts changed, uncommitted); its `third_party` symlinks are removed again.
