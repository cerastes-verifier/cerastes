3 questions: Q1 and Q2 answered; Q3's `live` part goes to the orchestrator. There is a better single mechanism: own amounts at the lend. (`L` = g2-wt/src/vir/lower.cpp, `R75` = record 0075, `lint` = g2-wt/scripts/lint_viper.py; lower.cpp is being edited, so its line numbers may have moved a few lines)

## The better mechanism: own amounts for member sites, in place of 3c and (b) where the argument is the caller's own parameter
- Soundness: fails closed. R75 item 9 (:281-286): the amount is never more than plain `perm(..)`, the callee gives back what it was lent, a non-positive one fails `none < amount`.
- **Why 3c is not enough** (derived, not run): 3c lends (S+a)/2 in the aliased model (S = write/2, a = the caller's amount). A callee that ALSO holds the block takes S on top: S + (S+a)/2 > S+a whenever a < S. So v03 with `getm` reading `A.m0` should still be exit 3, your case 3 for `reads`. It is a common shape and no probe has it (f15-f17 neither).
- **Evidence that Silicon takes it without a split:** f06, before 3c: `get(&p->m1)` lends the same cell `loc(member(v_p,1),0)` beside the same const structure with own amounts, and verifies (before/out/c23/f06.vpr:177). v05 likewise for a scalar block.
- **Inside the record:** R75 :279-281 names `owns` sites and `reads` cells, and its listed limits (:294-301) do not name member sites. Only the code is narrower (`!x.site->path.empty()`, L :20855; comment :20803). The array twin (f11arr) is an unlisted base limit: report it, do not fix it.
- **Do:**
  1. `own_param`: refuse a site with a path only when the function holds no read-only CELL block (no `held_globals` entry that is not an array). No base program changes.
  2. For a `reads` site with a path set `own_live_cell = true`. The present test (up to :21024) needs `cs.path.empty()` of the caller's atom, so a caller with `owns(p->m)` of a field the block lacks would keep plain `perm(lv)`.
  3. Subtract ALL held groups, arrays too: the lint compares the exact chain over every group (lint :26424-26442). It accepts `loc(member(..))` places already.
  4. Keep 3c as it stands (`own_param(x) < 0`): f12 (a pointer from a call) needs it.

## Q1. (c), the loop: settled, build it, with one change
- Soundness: fails closed. The snapshot only shrinks; every invariant row stays checked; place plus groups ask for what was held (R75 :249-254).
- It is "how to build what the record says": R75 :247-248 has "the value and flag snapshots of a parameter's cell place", and `p->m1` is one. The code left it out with `pl.mpath.empty()` (L about :32533).
- **Change:** do not filter `beside` to the cell groups. Gate on "the function holds a cell block", then pass the full `beside`. The record says one term per carried group and the lint wants all of them (lint :26075-26084). Array-only functions keep their text through the gate.
- **The lint must change too** (lint owner, through the orchestrator): `SNAPSHOT_BASE_RE` (lint :26001) reads a bare identifier only, so a member snapshot is not recognized, and the structure-block rule should then refuse the line (read, not run).
- The alternative, split only: your hand/split.vpr fails.

## Q2. (b), the liveness split: advice, do not build it for parameters
- No soundness content (an empty `if`). It is right as far as it goes, but own amounts cover f11, and f09 if Q3 is granted.
- `own_formal`/`own_live_cell`: with own amounts there is nothing to split. If you do build (b), only where `own_live_cell` is false, and skip a root that is a global's or a local's own address (`watch(&P.x)`), else the committed const_stat_*_live tests get new lines.
- For an argument that is no parameter place (`touch(r)`, r from `pick`) (b) may be needed: show the failing program first, as the briefing asks.

## Q3. Case 3: `reads` and `owns` are built by the above; `live` is for the orchestrator
- Soundness: fails closed either way.
- R75 :299 and m8.md:762 list "a `cerastes_live(p)` site of the callee (S3)" as a limit that keeps its text. Lifting it, even for cell holders only, changes the record.
- For your report: "f09b: a `live` lend by a holder of a read-only cell block to a callee that holds it too ends in exit 3 (fail closed; arrays the same on the base, S3 of 0075 item 9). Proposed: `own_live_cell` also for `Live` sites when the function holds a cell block; same soundness argument; needs a line in 0078 item 5."
- Counsel recommends yes: one branch, and it makes (b) unnecessary for f09. Default until then: (b) for `Live` sites only, f09b pinned and listed with S3 (M8). Go on with the rest meanwhile.

## Also for the orchestrator
- 0078 item 5's bullet "Case splits for held cells" says "in a loop and at a result ... branches only". It needs: the call's split (3c), own amounts for member sites, member snapshots in a loop. A clarification, no new rule.
- Must-fail twins: a callee that KEEPS `reads(p->m1)` can print exit 3 beside `permission` (R75's listed limit, :299-301), with either mechanism. Take a twin that is wrong otherwise (a false value claim; an `owns` callee under `reads`). If a committed `const_stat_*` test changes its outcome: stop, do not touch its `expect:`.

## Checked
Read: the code named, R75 item 9, 0078 items 4-6, the lint rules, your probes, outputs and hand Viper. hand/own.vpr differs from hand/split.vpr only in the snapshots and the three splits. No outputs are kept for hand/*, so those verdicts are yours, unverified.

## Needs (your runs, 3 at a time)
1. v03 with `getm` reading `A.m0` (v03h), with 3c only and with own amounts. If it verifies with 3c only, my argument against 3c is wrong: tell me.
2. With own amounts: v03, v07, v10, f02, f05, f09 and f09b (if granted), f11, f12, and f11 with a `long` member beside the `int` block (point 2).
3. With (c): f03, f03c, and one with a const structure AND a const int array held.
4. A const structure of about 8 int leaves: the time, since each leaf adds a term.
5. The lint alone on the new .vpr files, those with 3c's lines included.
