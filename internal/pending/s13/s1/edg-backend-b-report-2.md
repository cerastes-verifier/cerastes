# edg-backend-b report 2 (S13 session 1): item 18's mode of `tools/unnest.py` (to 16:14Z, 2026-12-24)

**Outcome: the mode stands, 23 of 23 hand-made faults are refused, and the run over il-analyst-b's corpus regeneration is NOT run (no such tree stands yet).** [R] = run or read this session.

## To run it (no Silicon, seconds)
`python3 S/tools/unnest.py --item18 S/f1/vpr <Part V's regeneration>` (Part F's tree as the base), or `--both S/base/vpr <final tree>` (items 17 and 18 together). The default mode is Part F's, as before.
Expected changed, by T-V: `own_list_strict_owner_direct`, its `_leak` twin, `negative/own_list_limit_load_deref`, `negative/own_list_limit_switch`, plus the new tests. A program whose source is edited between the two trees shows as unexplained (as the 3 flipped doc examples do in `f1/unnest.log`).

## What it accepts (everything else is "NOT item 18")
- A removed block is `if (<head>) { unfold acc(Q(V), write) }`, V a chain, with the head built from the path (root, each link, the first link cell of V's node from Q's declaration), each step a link to the predicate unfolded, one `unfold.failed` `internal` row whose text names a chain of that length from that variable, no row on head or `}`.
- Or a variable's inserted `unfold` whose map position is a `switch` in the C source.
- Placement: in the statement's run of `unfold`s (variables first, a chain after its shorter prefix, none twice), right before a row of the statement's source line; and the statement reads each removed chain's value (temporaries written out).
- Then both files go through item 17's inverse and must be equal, vpr and map. With `--item18` a fold's depth may rise only in a method that lost a block; it never falls.
- The base must hold no chain block.

## Not checked by it
- A block that SHOULD be there and is not (tests, Silicon).
- How far a depth rises (only that the method lost a block).
- A holder's first step against a predicate (its structure has none); the read check covers a wrong index there.
- A statement spread over lines whose first row is not on its first line would be refused (fail closed; none seen).

## Runs [R]
- 18 probes (il-analyst-b's 14 and 4 of mine: a `switch` on a variable and on a chain, a tree, a three-node chain), `cerastes-f1` against his binary of 11:12 (new reader): 17 changed, 1 unchanged, 0 unexplained; `--both` against `frozen/base`: the same.
- On his earlier binary (11:06, old reader) the mode refused the 4 deep chains for the map text `(s->head)->next`: the fault of report 1, caught by this check too.
- Faults: `edg-backend-b/mutate18.py`, "problems: 0" (a conjunct of each kind, the unfold over another path, head and body over another link, another predicate, the block behind its statement, before the variable's, at another method's end, doubled, the shorter prefix dropped, six map faults, a variable's `unfold` before no `switch`, a depth rise with no block, a base with blocks).
- Default mode over `base/vpr` and `f1/vpr` again: output identical to `f1/unnest.log` (174 files changed, the same 6 refused, all edited sources).
- `edg-backend-b/strip_corpus.py S/f1/vpr`: all 5032 inserted blocks already in the corpus are read, 0 refused.
- `--item18 S/f1/st S/il-analyst-b/st` (self-test Viper as it stood): 5222 shared cases identical, 6 new.

The Part F version is kept as `edg-backend-b/unnest.part-f.py`.
