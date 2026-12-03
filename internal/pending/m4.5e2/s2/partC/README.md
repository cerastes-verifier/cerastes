# Part C of M4.5e2, prepared in session 2 and NOT on the branch

Session 2 (2026-12-03) built Part X and closed there by the plan's split rule; Part C (record 0065 items 7 to 10:
pointer arithmetic, differences and orderings in annotations; a range atom at an offset; an element atom; the
quantifier and pure-application bases) moved whole to session 3. Under the plan's "work ahead" rule three things
were prepared for it. **None is audited, none is on a branch, and nothing here was run through the verifier
except the closed-gate proofs and the gate-open probes named below.** Session 3 decides what it takes; the record
(`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`, items 1 and 7 to 10 with their "Amended before
Part C's code" and "S52" paragraphs) is the rule text, and where anything here differs from it the record wins.

## 1. The encoder's half, behind a closed gate

- `encoder-half-e2-edg30.patch`: `src/backend/encode.cpp` only, +847 −91 against Part X's commit `315cbae4`
  (`git apply --check` passes on a clean checkout of it). The same tree is the snapshot `refs/tmp/e2-edg30`
  (`461c3da9c3ca`, parent `6eb6eb61`, path-limited to that file); `refs/tmp/e2-edg30o` (`8261509e038f`) is the same
  with the gate open; `refs/tmp/e2-edg24` (`b9c4a8c4ed86`) is item 7's sites alone. **These three refs must not be
  deleted before Part C is committed.**
- The gate is the new constant `kPointerArithmeticAnnotations`, false in the patch. Closed, it changes nothing:
  `scripts/rejections.py --base` identical (2,758 runs, 4,221 lines) and `regen_vpr.py`/`vprdiff.py` 7,808
  identical, **against the baseline before Flips X** (the patch holds no lowering change, so that is sound, but
  session 3 proves it again on its own baseline).
- What it builds, by record item, and what it refuses: `../edg-backend-report-3.md` (item 7: report 2's sites
  1 to 5 and 11) and `../edg-backend-report-5.md` (items 8 to 10: sites 6 to 10). The site table with every
  line and the findings F1 to F12 is `../edg-backend-report-2.md`.
- **The offset has no VIR slot.** A range atom's offset lives in an encoder side map (`atom_offset_`, written by
  one helper); an atom with an offset is refused at the end of `finish_atoms` ("has no lowering yet"). Report 5's
  section 0 says exactly which lines change when the il-analyst's VIR field lands.
- **What has nothing behind it in `check.cpp` once the gate opens** (report 3 section 5, report 5 section 4): a
  function's `decreases`; a non-parameter base of the value form in a contract; `&m[k]` of a row pointer as a
  value; the forms inside a count or an index; the lowering's partner match, its `owning(n)` merge and its tie of
  two quantifier arguments over one root (each of those three is unsound if the lowering misses the offset).
  Part C's first lowering sub-step closes each with a `check.cpp` rule or a loud lowering site and a case, before
  the gate opens anywhere but in a composed probe tree.
- Open questions of the encoder half, each a rejection by default, for session 3's first advisor batch (report 5,
  Q1 to Q7): `k + p` as a range base; an atom at an offset in a `pure` function's own contract; `p - c` as a
  quantifier or application argument; a global array plus a constant in a `check` or an invariant (folded, so
  refused; a variable offset works); `owns(p[0])` against `owns_range(p, 1)` probably do not pair; C++'s
  `&*(p + 1)` as an argument is refused while C23's is built; a constant negative offset (`&p[-1]`, `p + -1`) is
  built by the encoder and left to the lowering's `0 <= k`.
- It was read by no auditor. Audit rounds C-a and C-b read it with the lowering.

## 2. Tests written from the record, never run

- `tests/memory/ptr_spec_*.c` (6) and `tests/memory/negative/ptr_spec_*.c` (10): item 7's tests (values in
  annotations: `result == p + i`, `p <= r && r < p + n`, `q - p == k`, the ordering as a statement and
  "`!(q < p)` does not give `p <= q`", an invariant that places a walking pointer, a `check`). Their registered
  rows, and the rows their author marked unsure, are in `../test-mutator-report-2.md`. The gate-open probe
  of the encoder half built every form in them (the checker's "not accepted yet" stopped each): none has been
  through a lowering. Copy them back to the same paths under `tests/` when Part C's joined build exists.
- `tests-c-draft/` (42 drafts and a README that registers each file's rows): items 8 to 10 (a range at an
  offset, partners, the element atom, the quantifier and application bases, and a rejected pin per refused form,
  with the tags the gate-open probes printed). The README marks the files that depend on Q1 to Q7 and the rows
  marked UNSURE; the first run on the joined build decides those under question 160.
- Not drafted: Part D's forms (a measure with `p ± i`, atoms in invariants), the quantified row's failing path of
  Part X (the audit's `x18` and `x27`, with Part D), Flips C itself and the four staging pins (question 501).

## 3. Spike S52 and the lint's first reading

- The spike is committed (`9b2df1b9`): 40 fixtures `tests/viper-smoke/memory/s52_*.vpr`, the last two sections
  of `internal/il-inventory.md`, record 0065's table. Its generators, C probes, timings and the three mutant
  files that model a wrong lowering are in `../s52/` (the mutants verify a false claim by design and are kept out
  of the tree).
- `../lint-owner-report-5.md`: what the unchanged lint says about the spike's shapes (270 offset-row lines
  refused at `range_atom_row_problem`; the rest admitted unread), the mutation classes Part C's rules need, and
  what the fixtures write that the lowering should not (`- 0` in a read class; an unparenthesized tie). The
  advisor settled (question 505) that a second, separately pinned production for `offset_of(X) + K` is record item
  25's planned shape and not a loosening, on three conditions that are in handoff §8.

The reports named `../<name>` are in `internal/pending/m4.5e2/s2/`.
