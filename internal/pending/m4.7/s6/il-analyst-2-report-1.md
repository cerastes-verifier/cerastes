# il-analyst-2 report 1 (M4.7 s6): spike S64, two different nullable predicates in one clause list

**Outcome: S64 passes, build item 22's "two of two predicates" half.** Right programs verify, wrong twins fail, states
are feasible, and the leak rows need no change. [R] **One difference from the plan's line (c)** (yours to judge; I see
no soundness question): equal non-null pointers fail at the **held row** of the second predicate, not at the pair row,
and no program can reach the pair row's failure; it fails only in a hand-made state.

Paths: A = build/m4.7/s6/il-analyst-2 (src/base.c, base.vpr(.map), gen.py, iso.py, fix/, logs/, sil.sh, where.py).

## Method [R]
- Today's build = `build/cerastes` of this tree (session 5's), copied to `A/bin/`. `A/src/base.c`: `nodes` and `marks`,
  two nullable list predicates over one `struct node` (same body shape, each with a count getter), `keep`, `zip`
  (recursion passing both next pointers), returns, callers. Emitted through the `silicon_timeout` hook.
- `A/gen.py` replaces the 15 strict pair rows `assert a != b` by `assert (a != b) || (a == null)`: nothing else
  changes (`diff base.vpr fix/weak.vpr`). `fix/weak_probes.vpr` adds `if (nd) { assert false }` (nd unconstrained) at
  60 points (start of each body, after each call). `A/iso.py` appends hand-made states to `fix/iso.vpr`.
- Silicon as the driver runs it (`--exhaleMode=2`, 16 provers), each through `memrun`, 2 at a time at most; 12 to 16 s
  per file.

## Today's false alarm (cerastes's unmodified emission, `logs/base.log`, categories from the map) [R]
`permission` "passes the same pointer for `nodes(a)` and `marks(b)` to `keep`, which needs both, but they may be the
same object" (base.c L164, both null), the same for `zip` (L124 the recursive call, L175), and "promises `nodes(a)` and
`marks(b)` on return, but they may be for the same object" (L109, L128, L135).

## Runs with the weak row (fix/weak.vpr: 8 errors, all intended; 16 s) [R]
| Plan line | Method(s) | Result |
|---|---|---|
| (a) both null, call and return | `c_both_null`, `c_zip_empties`, `keep`, `ret_empty` (returns `nodes(NULL)` beside `marks(m)`) | verified |
| recursion, next pointers may both be null | `zip` | verified |
| (b) one null, either side; both non-null | `c_one_null_a`, `c_one_null_b`, `c_distinct` | verified |
| (c) equal, not null | `c_same_nonnull` (`keep(x, x)`) | fails at `perm(P_marks(x)) >= write`: "calls `keep`, which needs `marks(x)`, which this function does not hold" |
| (c) at a return | `ret_same` (`ensures nodes(m) && marks(r)`, returns `m`) | fails at the held row of `marks(r)` |
| (d) one instance held only | `c_holds_one_null`, `c_holds_one_list` | each fails at the held row of `marks(b)` |
| (e) not returned: leak, null too | `drop_q`, `c_leak_null` (both null) | fails at `forperm x [P_marks(x)] :: false` (`leak`) |
| (e) a second unit | `extra_unit` (extra `fold nodes(NULL)`) | fails at `perm(P_nodes(a)) <= write` and at its `forperm` (`leak`) |

Probes (`logs/weak_probes.log`): 53 of 60 `assert false` fail; the 7 that do not are dead by construction (2 after
`abort`, 5 after the intended failing held row). [R]

## Why the pair row is not observed in (c) [R, logs/iso.log]
In a program, holding `P(x)` and `Q(x)` for `x != null` is impossible (each unit brings the whole liveness cell), so
the second held row fails first; Silicon then drops the path, so the pair row is not reported. Today's strict build
reports the same single held error for `keep(x, x)` (base.vpr 897).
| Hand state | Result |
|---|---|
| `iso_pair`: both predicates and ONE liveness cell over `x != null` (every held and liveness row passes) | fails at the pair row only |
| `iso_nopair`: the same without the pair row | Silicon: "precondition of f_keep might not hold ... insufficient permission to access lvloc(block_of(x)).lv" (would be `internal`) |
| `iso_null` / `iso_null_nopair`: both null, both units | the call goes through, with and without the row; state feasible |
| `iso_callee_nulls`: the callee's `requires` inhaled with `a == b == null` | feasible (`assert false` fails) |
| `iso_blocks`: both units inhaled as cerastes does | Silicon proves `block_of(a) != block_of(b)` for non-null; feasible |
| `iso_sameblock_units`: `a != b`, one block, both units | infeasible (`assert false` passes): no caller can give it |
| `iso_sameblock_onecell`: `a != b`, one block, ONE cell | every row passes, Silicon's exhale fails |

## Your two questions
1. **Do the two predicates' leak rows need a change?** No. [R] Each predicate has its own `forperm` exemption and its
   own `perm(P(x)) <= write` per handed pointer; with one instance per predicate the bound stays `write`, also with
   both null (`keep`, `ret_empty`, `c_both_null` verify; (e)'s twins fail).
2. **Can Silicon's exhale fail behind rows that pass?** Not in a state cerastes can produce. The only shared resource
   of the two units is the liveness cell; when both units are held, each was inhaled with its own cell, so the blocks
   differ (`iso_blocks` [R]) and the two exhales are independent. The one failing state found
   (`iso_sameblock_onecell`, `iso_nopair`) has two instances sharing one cell, which needs a unit without its cell:
   no inhale of cerastes writes that [I].

## Consequences for Part L
- [I] The weak pair row of two different predicates is a backstop that no program can fail: dropping it changes no
  test verdict, so expect a surviving mutant in `viper_mutate.py` there (and no test can pin its message). Keeping the
  row as item 22 writes it is what I recommend; the lint should still require it.
- [I] Implementation: the weak form applies only when the clause list holds **exactly two** instances (three keep the
  strict rows), of different user predicates, both `pbody.nullable`, neither a list predicate; `counted_pair`
  (`lower.cpp`, same predicate, loop only) is a separate test. In a loop two different predicates stay refused.

## Tests for the test-mutator (c23 and c++20; messages above, categories as today)
1. `tests/memory/pred_pair_two_preds.c`, verified: `keep` with both empty, one empty on each side, both non-empty;
   `zip`; a function returning `nodes(NULL)` beside `marks(m)`.
2. negative `..._same_pointer.c` (`permission` at `keep(x, x)`, the held message).
3. negative `..._held_one.c` (`permission`, `keep(a, b)` holding `nodes(a)` only).
4. negative `..._leak_null.c` (`leak`: `ensures` hands back `nodes(a)` only).
5. negative `..._extra_unit.c` (`leak`: an extra `fold nodes(NULL)`).
`A/src/base.c` holds all of them (it needs the `< INT_MAX` value clause and `count(rest) < INT_MAX` for the getters).

Not run: C++20, a tree as the second predicate, the real encoder, lowering and lint (the rows are spliced text), a
driver run of the weakened program. Processes: none of mine left.
