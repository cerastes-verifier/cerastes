# il-analyst-l2 report 1 (M4.5e3 s4): Part F3 in the lowering (Commit 5)

Base `abeeeb3ef8` plus the session's working tree.  My file: `src/vir/lower.cpp` only (`lowered.h`, `emit.cpp` unchanged).  Counsel calls: 0.  Part F2 not started.
W = the worktree, S = W/build/m4.5e3/s4, M = S/il-analyst-l2.

## What was changed (all in `src/vir/lower.cpp`)
- `HvqKey` has a kind (`HvqRoot::Formal` or `Global`) beside the number: a global's id and a formal's number cannot make one key.  Formals order before globals, so
  existing ghost and fact order is unchanged.  `hvq_root_if` / `hvq_root_of` (from the root NODE) is the only reader of `Expr::index`; `hvq_root_of_place` does the
  same from a place key.  `hvq_formal_root` and `formal_var` are gone; `hvq_root_term`, `hvq_place_key` are new.
- `fq_from_zero` (= `is_array_global_ref`): no `offset_of` term in `fq_ival` / `fq_slot_from`.  Code modes use the `ga_` local, text unchanged.
- `trigger_of` admits `loc(GB_g(),0)`; `contract_read`: the leaf's structure of a global array, the unindexed `gv[r].x` under a quantifier and its leaf-table word.
- Facts and the condition that keeps other families out of each:
  (a) `has_atom_field`: `site_key(site) == hvq_place_key(key)`, the cell field, and for a leaf `site_holds_leaf` (structure type and leaf path).
  (b) tie only where the element's base IS the global (`array_global_of(addr.a)`: a member, a row, a load has another node) or the place key is the global array's
      (`array_global_of_key`, `gv->x`, slot 0); the key (Global, id, empty root path, leaf, state) must exist, same cell field; `Sub` form none.
  (c) `formal_root` requires `kind == Formal`.
  (d) the atom's place key, a `reads` range that is the whole array (`site_array`), no `via`, unmarked, holds the leaf; interval `0 <= s < N`, N the atom's count.

## Evidence (all run; outputs under M)
- Build `-Werror` clean; clang-format on `lower.cpp` clean (`format.sh --check` named only `check.cpp` when last run; not mine).
- Self-test (M/st3, final source): 6,005 lowering and 1,930 rejection cases, 0 problems; the 11,938 files of S/base/st byte-identical.
- Regeneration, no prover: the git-tracked tests and doc examples that name a quantifier, `pure` or a global-scope array (3,444 `.vpr` and their maps, 6,888 files)
  byte-identical to S/base/vpr.  Limits of this: `S/base/steps.txt` had no `regen rc` line when compared (every file I compared was there); the run used
  `build/cerastes` while others rebuilt it (the encoder's gates included), and 319 files that failed to start during a relink were redone with a frozen copy.
  `lower.cpp` changed after it in comments only.
- Silicon on `fqg_*` (il-analyst-v's cases): all as expected but one, below.
- Six cases of my own (M/priv, a private copy of the self-test): the tie (b) `10 / g[1]`, `10 / gv[1].x` verify; `g[2]` past the quantifier's count, `h[1]`, `gv[1].y`,
  `gv[2].x` past it each fail at one row.
- Real driver (M/probes): `fn_q.c` verifies; `sv.c`: tie on `gv[1].x` holds (no division-by-zero), none on `gv[1].y`, `below(.., 2)` verifies with `gv[r].x`,
  claiming `below(.., 0)` from it gives `postcondition`.
- `lint_viper.py` on the 31 `fqg_*` files of M/st2, `sv.vpr`, `fn_q.vpr`: 33 files clean.

## For the orchestrator
1. `gv->x` under a quantifier over `gv` is refused by `check.cpp`: exit 2, "`*p` in the body of a quantifier of an array argument (... write `p[0]`)" (M/probes/sv2.c).
   Ruling 3 named it part of Commit 5.  The lowering handles it; the gate is the checker's (il-analyst-v2's state lists it).  Refusing is fail-closed.
2. il-analyst-v2's case `fqg_app_quantified_ensures` expects `verified`, gets `precondition` (vpr line 149): the `ensures` applies `first(g)` and states nothing about
   the elements of `g`, so `f__wf` cannot show the callee's quantified `requires`.  The quantifier has to stand in the `ensures` before the application (my reading of
   the case; the other five new `fqg_app_*` are as expected).
3. `main`'s contract (ruling 4): a user sees `permission`, "the contract of `main` reads `a[i]` without owning it" (quantifier), "calls `first`, which reads
   `g[0..3)`, without owning it" (application), exit 1.  A plain `ensures(g[1] == 1)` in `main` gives the same category today (M/probes/main_el.c): older, no atom
   can be written there (`main` takes no `requires`).  No exit 3, nothing widened.  A pin with an M8 home is what is left.
4. `/tmp` hit its quota at about 14:25Z (another session's scratch).  My Silicon results before it had output; the regeneration was stopped and run again with
   `TMPDIR` on the disk.

## Next (Commit 6, F2), when sent on
Table §2 of `S/il-analyst-l/arg-table.md` stands.  `hvq_root_if` is where a member chain gets its root path; fact (d)'s internal error for a member root is still there.
