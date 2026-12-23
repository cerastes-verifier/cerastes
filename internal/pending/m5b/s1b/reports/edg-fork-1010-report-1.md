# edg-fork-1010 report 1 (2026-12-23, 14:16Z to 14:21Z)

## Outcome
Both fixed commits are good: `76cfd06573` (on `f6ef17b29e`) and `23c58997bf` (on `0fb5ec0fc8`). No source or
recording change needed. Nothing committed. Not run: EDG's own harness (box only), ASAN, any cerastes build or test.

## Builds [R]
Stock configuration, `tools/edgbuild.sh`, all rc 0: pin `f6ef17b29e`, fix `76cfd06573`, m47 `0fb5ec0fc8`,
fntype `23c58997bf`, tip `7ca74c058a` (in `1010/{pin,fix,m47,fntype,tip}`; `1010/build-all.log`).
The `src/`+`doc/` changed lines and the `tests/` changed lines of both fixed commits hash the same as those of
`dec7d447a6`. The four new tests and recordings do not differ between `76cfd06573` and the tip.

## New tests: parent fails, fix passes [R] (cpfe and cpfe-cp alike; `f6ef17b29e` and `0fb5ec0fc8` alike)
| test (GH-decl-list-attrs) | fails on parent | passes on parent | fix |
|---|---|---|---|
| `.sft.cpp` (6) | 1 2 4 5 6 (accepted) | 3 | 6 ok |
| `-c.sft.c` (12) | 1 2 4 5 6 7 8 10 11 12 (accepted) | 3 9 | 12 ok |
| `-err.sft.c` (2) | 1 2 (regex) | none | 2 ok |
| `-ok.sft.c` (6) | 2 5 (a correct program refused) | 1 3 4 6 | 6 ok |
Their recordings match at both fixed commits.

## Every GH-* test that names r_ attributes [R]
106 files at `76cfd06573`, 120 at `23c58997bf`, each against its parent, cpfe and cpfe-cp, comparing the whole
output of every case (stronger than the regexes). **The only outputs that differ are the four new tests**
(19 cases, the table's failing ones). No other change.
- Recordings that do not match at the fix (15 files at `76cfd06573`, 17 at `23c58997bf`): the same at the parent,
  and at `23c58997bf` the same set and the same output (build time masked) as the tip's build. All are IL listings;
  cause [I]: a native build is not EDG's docker harness (build time and version strings, builtin types). Not re-recorded.
- cpfe-cp: 62 cases rc 4 on both sides, all `invalid option: --no_il_lowering`.
- `sft2.py` / `edgyrun.py` do not know `//options:;fp:;fn:;fp` (GH-spec-only-empty-decl-c looks failed with them);
  with a patched copy, `1010/edgyrun.py`, it is 3 ok on parent and fix.

## Typedef series meets the fix [R]
43 probes (`1010/probes/`, C and C++), default, clang 21 and GNU modes: **`23c58997bf` and the tip give
byte-identical output** in all three modes. `0fb5ec0fc8` agrees on every typedef probe.
- A leading `edg::r_tpre` / `r_tpost` / `r_tany` / `r_pre` / `r_fn` on a typedef, one or several declarators
  (`[[edg::r_tpre(true)]] typedef int f(int), g(int);`, also with `T` or `*p` first or last): an error, never silent.
- Behind a declarator of a several-declarator typedef (first, last, both): an error. Behind the one declarator of a
  one-declarator typedef: accepted, as before.
- Across all probes and modes, parent to fix changes a verdict only from accepted to refused, and only here:

| probe | parent | fix |
|---|---|---|
| `[[r_pre(1)]] void aa(void); [[r_pre(1)]] void aa(void), (*pf)(void), bb(void);` | accepted | `does not apply` (pf) |
| `typedef void F(void); [[r_pre(1)]] F aa; [[r_pre(1)]] F aa, bb; [[r_pre(0)]] void bb(void);` | accepted | `does not match` |
| same with `typedef void F(void) [[r_tpre(true)]];` (`0fb5ec0fc8` pair) | accepted | `does not match` |

  The only refused-to-accepted change seen is the new `-ok` test's cases 2 and 5 (a spurious refusal, gone).
  The second and third rows are the same hole reached through a typedef-declared function: the record draft
  (`internal/pending/m5b/record-drafts.md` 1) describes only the written-declarator form. Worth a line there [I].

## Left behind
Worktrees `1010/wt-*` removed; `m5b-fork-1010` untouched and clean; no process of mine running. The five builds
and dumps stay under `1010/` (2.0 GB): delete when no one needs them.
