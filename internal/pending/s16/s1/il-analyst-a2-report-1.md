# il-analyst-a2, report 1 (S16 s1, lane A, question 727): rule A (the narrower drop) is built; every proof of the briefing gave the expected result

Paths: `S` = `build/s16/s1` of the s16 worktree, `A` = `S/lane-a`. [R] = read in code or in output produced this session.

## Diff (lane A worktree `A`, branch `s16-a`, not committed)
- `src/vir/lower.cpp` [R]: `cov_of` takes an optional `std::vector<CovTerm>* terms` (implicit atom, leaf path, condition), filled inside its loop;
  `closure_cover` returns `ClosureCarry {carried = C, uncarried}`; new helpers beside it: `same_site_tree`, `is_null_test_of`, `closure_shape`,
  `carries_block`.  Readers: contract conjunct (`true` for a body where every term carries, else `!C ==> clause`), leak exemption (none where every
  term carries, else `g && !C`), `block_returns` (`g && !C`, was `false`).
- `src/viper/selftest_cases77.inc` (new, `git add -N`): 12 cases `s16a_*`; `src/viper/selftest.cpp` +2 lines.
- NOT mine in `A`: `internal/encoding.md` (its new paragraph agrees with what is built), `tests/memory/owning_*`.

## Proofs [R]
- Build clean under the build lock; `scripts/format.sh --check`: 142 files conform.
- Self-test: 4850 lowering cases, 1418 rejections, 0 problems (`S/il-analyst-a2/st.log`).  Against `S/base/st`: exactly the three cases of
  `va-selftest.txt` differ, plus the 12 new ones.  `classify_va.py`: 13 / 13 / 26 lines (closure_dropped, closure_once, pick_leak), kind `carried`.
- Silicon on the 12 new cases: 12 passed (`S/il-analyst-a2/sil.log`).
- Regeneration: 12882 files, 0 missing.  `vprdiff.py`: 12820 identical, 10 differences = the five programs of `va-list.txt` in both modes, 52 only
  new.  `classify_va.py --list va-list.txt`: 5 changed, 5 listed, 0 outside, 0 failing, 182 lines all `carried`: **13 per return** (`fresh_leak` has
  three returns: 39), maps identical.
- The five programs run on the frozen binary: 22 passed, 0 failed (10 runs and native-ok), no `expect:` edit.  So the 13th (separation) row under
  `<guard> && !C` changes no outcome.  Times against base were not compared (the log holds none).
- Probes (c23, one run each, `S/il-analyst-a2/out/`): p1 `leak`, p2 `leak`, p2b `leak`, p4 verified, p5 verified, b1 `permission`, b1o
  `permission`, b2 verified, b3 verified, st1 verified, st2 `permission`, d4 `permission`: T-A's "narrower drop" column, all twelve.  4 to 6 s each.
  d4 reports a second error, `d4.c:16: leak` in `use` (base: the `permission` alone).  d4's `use` receives `*r`'s block where `r != &c` and drops
  it: the same class as 727, not a false alarm (my reading of the program).
- Emitted Viper of p1 p2 p2b p4 p5 b1 b1o b2 b2b b3 st1 st2 equals the hand-edited "clause as written" forms (`il-analyst-a/hand/*.N.vpr`): 0
  changed lines each (b2b was not run under Silicon).
- Frozen: `S/frozen/a1/` (SHA256SUMS, README).  `A/build/{cerastes,cerastes-fe,cerastes-vir-selftest}` are now links into it: **remove them before
  any rebuild of lane A** (a linker could write through a link).

## Self-test cases (each with text checks on the guards)
| pair | what it pins |
|---|---|
| `nobody_uncarried_free` / `_leak` | `int **` owning parameter, no body: clause as written; the drop is `leak` |
| `nobody_carried_free` / `_drop` | carried, no body, `requires p == NULL`: `!C ==> clause`; the drop is `leak` |
| `body_uncarried_held` / `_unheld` | body hands the block over (rows under `g`, exempt under `g`); `&g` is `permission` |
| `body_carried` | every term carries: conjunct `true`, rows under `g && !C`, no exemption |
| `body_mixed` / `_unheld` | leaf cover, one owning and one plain leaf: C = the carrying leaf alone |
| `body_two_atoms` | two statics of two struct types, one carries |
| `body_other_shape` | a clause of the covering place under an extra guard is no carrier: both stand, `permission` |
| `no_cover_leak` | no implicit atom: unchanged |
The `_leak`/`_drop` twins and `_unheld` twins fail for one program change; `body_mixed_unheld` expects two errors (the return row and the
separation row, since `&g` is not known apart from `s.a`'s block).  The cases were not run against the base lowering.

## Attack first (auditor)
1. `carries_block` / `closure_shape`: whether a block site can pass the shape test and not hand the block over where `j` covers.  `b' != b` is
   required; a user-written clause of the exact shape counts (also on a marked leaf, where the closure pass closes nothing): the record's "read from
   the sites".
2. A verified body whose every term carries: conjunct `true`, rows under `g && !C`.  Callers get nothing, so on a path without C the body's held
   block must end in the leak row (it exempts nothing there).
3. The mixed case: `*r` read through record 0054 item 7's routing inside `!C ==> clause`; callers' cost (test-mutator-a needs.md: about 40 s for two calls).
4. For M4.7's Merge M: `cov_of` gains a parameter and two pushes (`leaf_eqs.emplace_back` belongs in its `Cover::Leaf` branch); there a static
   local's carried cover on a body-less function has no pairwise row, so identification must not miss (the closure's clause shares `j`'s guard nodes).

## Finding, not from this change (not fixed; outside my scope)
Two `static` locals of one struct type with an `owning` field, `ensures(r, owns(*r))` returning `&s` or `&t`: `internal check: well-formedness of
the contract of pick` (exit 3) on the frozen base and on a1 alike (`S/il-analyst-a2/p/two.c`).  Fail closed.  Whether a known row covers it I did not
check.

## Decisions needed
None.  Processes: none of mine left running.  No Silicon run of `tests/memory/owning_*` new tests (test-mutator-a's).
