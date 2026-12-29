# T-P: loops after a keeping call (il-analyst, survey; 2026-12-29 UTC from 03:22Z)

Tree: W at 9591cb2729. Line numbers are of src/vir/lower.cpp at that commit. Probes: S/il-analyst/ (run with S/frozen/base/cerastes).

## (a) Where a loop takes an amount from a range's first slot or from `amt_k`

Range places (`range_places`, 31730; one `RangePlace` per leaf; built once per loop at `loop()` 34865):

| kind | amount (bound where) | rows that read it |
|---|---|---|
| parameter `reads_range`: scalars, struct leaves, rows, matrices, at an offset, guarded, element atom `reads(p[i])`, string atom | `rp.amount = amt_<atom->amount>` (31820), a formal of the method | entry rows (`range_marked_rows` 31690 from 35756), 2 permission conjuncts per leaf (35839, 35843), back-edge rows (36655 to 36662) |
| array part of a `reads` structure (parameter or held global struct) | `amt_<k>` (31764); `owns` on a `const` member: `owns_share` = write/2 (31769) | the same |
| global array `reads(g)` | `amt_<k>` (31820), base the bound local `ga_g__0` (probe glob_reads.vpr 133 to 146) | the same |
| `main`'s argv (synthetic `reads_range`) | `amt_0`, a LOCAL assigned `write / 2` after program_start (40662) | the same |
| heap array part (`HeapArr`, pointer locals) | `kv`/`kd` (`kav_...`) := `perm(first slot)` in `entry` (35731, 35733) | entry rows 35772, conjuncts 35889 to 35900 (and `kv > none` in framing), back edge 36527 |

**A written range atom of a loop invariant does not exist.** It is refused: probe written_range.c, "`cerastes_reads_range` in a
loop invariant (a range atom written in an invariant: M8, decision 0065 items 1 and 14 ...) is not supported"
(src/vir/check.cpp 11475). Record 0065 item 14's text is its spike's expectation; it was not built. The note in
internal/notes/m4.5e1f.md that item 6 must place it has nothing to place. Written atoms that exist are cell atoms
(`owns(*q)`, `reads(*q)`, `live(q)`, `owns_block`): their amounts are `perm` of their own cell (34108), no range's first slot.
Local arrays and `ArrayPlace` take `write` or the constant share: no first slot.

`entry_range_places` (18803) builds its own places and never sets or reads `amount` (hit tests only).

## (b) Replace `RangePlace::amount` once in `loop()`?

Yes. The only readers of the field are `range_row_amount` (31645, 31647, 31684: the place's own and every other
place's) and the two conjuncts (35839, 35843). `inv_ranges_`, `wb_ctx_.ranges` and the framing readers use base, bounds
and guard only. One rewrite of `ranges[i].amount` right before the entry rows (35754) covers entry rows, conjuncts and
back edge. No reader must keep `amt_k`. All snapshots must be assigned before the first entry row (the sum form reads the
others' amounts). Heap parts need no reader change: only the assignment of `kv`/`kd` changes.

Not covered, fail closed, as item 6 says "owned places unchanged": a `const` array member of an `owns` atom is held at
write/2 and stays at write/2 after a callee kept part of one element (false alarm at a loop, as today).
`range_const_array_after_keep_pin.c` is not a loop: it is a CALL lend of a `const` global (read-only blocks, Part Q).

## (c) Nested loops

The inner loop runs `loop()` again, builds its own places from the atoms (amount `amt_k` again) and so takes its own
statement and snapshot. Names: `lm__<n>`, `lw__<n>` from `fn_.nleast` (unique in the method), `kr_<i>__<loop number>`
(`fn_.nloop`, unique). In the outer body Silicon holds only the outer snapshot, so the inner least is over that; `kr`
outer is a local not assigned in the loop, so what is known of it stays known inside.

## (d) Is each entry row lowered once per path?

Yes. `loop()` has one caller (`stmt`, `case Stmt::Kind::While`, 27967); the body is lowered by one `stmt()` (36497);
`entry` is appended to `out` once (36398). Nothing lowers a loop again (T-A section 8 for every statement); landings are
moved, not copied; a kept walk's loop and the loops inside it have `fn_.in_walk` and keep the first slot; a predicate
loop carries no places. The `var` declarations of an inner statement stand in the outer body's braces: fresh per entry.

## (e) `M`: what form

What soundness needs: nothing from `M`. The entry and back-edge rows are `assert`s that demand the SUM at each shared
slot (`range_row_amount`); any `kr` is checked there, and `none < kr` is checked. `M` is only about which correct
programs get through.

- **Fixed `M`** (`min(amt, lm / M)`): refuses programs that verify today. Two read ranges, a `return` in the loop body
  that owes both at `amt_k`, a keeping call anywhere else: nothing kept at their slots, yet `kr = amt / 2`.
- **`M` by the block** (`block_of(p) == block_of(q) ? lm / 2 : lm`): the unknown-aliasing path still halves; on it two
  disjoint or partly overlapping ranges of one block verify today (the sum form has the block AND the interval test) and
  would fail a `return` inside the loop. Narrower regression, not none. With three places a sum of ite's divides.
- **Proposed: divide only where the place itself lacks its amount:**
  `kr := (g && n > 0) ? ((lm >= amt) ? amt : lm / M) : amt`, `M` = 1 + the places `range_row_amount` would add for this one
  (static). Where `lm >= amt` for every place, every `kr` is `amt` and every row is today's. Where `lm < amt` for a place,
  today's marked row of that place fails in any case (it demands at least `amt` at every slot), so **no program that
  verifies today can be refused**, whatever `M`. With nothing kept `lm >= amt` holds for every place (each slot holds at
  least the place's own amount). Fail closed where it is coarse (two places of one block, one kept and one not: the rows
  may fail). It is a change of item 6's formula text (`min(amt_k, least / M)`), so the orchestrator's decision.
- Alternative (the calls' time rule, `many_read_atoms`): take the statement only where no other read range place of the
  field may meet; then `M` = 1 and `min(amt, lm)` is enough. It gives up more correct programs; whether loops need a time
  rule is for the measurements (wrong programs). It composes with the proposed form.

Two array members of one structure (one `reads(*s)` site, two parts): never one block, counted by the sum form's static
`M` = 2. Only the proposed form (and the time rule, which counts sites) leaves them at `amt`.

Heap array parts need no `M` (their guard keeps them apart from every other place): `kv := (C > 0) ? lm : perm(first)`.
Where today's program verifies, every slot holds at least `perm(first)`, so `lm == perm(first)`.

## (f) Which programs could regress

Every loop in a function with a keeping call whose places are read ranges or heap array parts, also a loop BEFORE the call
and a loop that the kept range does not concern. With the proposed form the rows are equal in value to today's there
(`kr == amt_k`), so what is left is Silicon's work: (1) proving `lm >= amt_k` from the bound and the witness (the planning's
`loop_after_keep.min.vpr` verified in 8.7 s, but that needs no such proof for a `return`); the shape to measure: a loop
before the keeping call with a `return` inside, and a postcondition that owes the range back; (2) the time of quantified
chunks that may be one block, on WRONG programs (two read ranges, a cell atom of the field beside the range, a structure);
(3) the statement's `perm` terms per leaf (a structure range with many leaves: two statements per leaf per loop).
