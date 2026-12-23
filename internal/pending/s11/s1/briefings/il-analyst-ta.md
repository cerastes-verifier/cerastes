# il-analyst (S11 session 1), phase 1: table T-A (75 minutes, read-only)

Read first: `$S/briefings/common.md`. Role `il-analyst`: report `$S/il-analyst-report-<k>.md`, state
`$S/il-analyst-state.md`, scratch `$S/il-analyst/`. **Machine share: you, the lint-owner and the auditor share 1 verifier
run**; probes through `$S/frozen/base/` once its README exists (edg-backend is building it; read code meanwhile).

**This phase edits nothing under `$W/src`.** You are the holder of `src/vir/lower.cpp`, `src/vir/check.cpp` and the
self-test cases for this session: you build Part A after the orchestrator files the record (Commit R) and resumes you.

**Read:** the plan §2 (19a and table T-A, all of it), §3 "Part A"; record 0065 item 19 with its bullets "Array-allocated"
and "Loops" and both "As built (session 5 ...)" paragraphs (`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`
lines 920 to 926 and 955 to 1031); record 0047 item 10; record 0060 item 11; record 0054 item 3;
`internal/pending/s11/planning/cold-read.md` (its site lists), `spikes.md`, `tools/add_cell_place.py` and one pair of
`spike2/`; `internal/pending/m4.5e2/s5/reports/il-analyst-report-8.md`.

**Deliver table T-A**, in `$S/il-analyst-report-1.md`: **every** site in `src/vir/lower.cpp` (and `check.cpp`, if any)
that knows "a pointer local of an array-allocated type has no cell place", and every reader of a heap value place
(`pl.value`, `whole_place`, `cell_less`, the case splits, a user invariant's read chain and its `uninitialized` clause and
framing assert, the written sites' rows, `flag_follows`, the owners' clauses). The plan names the sites it knows (lines as
of `6e27aaf7`; the file is unchanged since): start from those, then search for the ones it does not name, and say how you
searched (the greps), so that "every" can be checked. For each site:
1. what it does for a cell place in a unit **without** the array; 2. what it does today in a unit **with** it; 3. what it
must do; 4. **the kind of Viper line it adds or changes** (V-A's kinds 1 to 4 of the plan's §1; a kind the four do not
cover is said plainly, with an example line); 5. the outcome row of T-A it falls under.

Decide in particular, with the argument written out:
- **`flag_follows`'s early return for an array-allocated pointee** (about lines 32366 to 32375, trap T7; also 32488): does
  it go? It goes only if you show the clause is the one a unit without the array has, for a block of one slot, and that
  no n-slot block can reach it.
- **the skip `pl.heap && pl.ptee == h.ptee`** (about 28265 to 28269): where conjunct 4 goes, and what else that skip hides.
- **the place's position**: the `tk_` ghost's name is needed before the guards, but its declaration and assignment stay
  where they are; no line of the base may be removed or moved. Show the order of the emitted entry block for
  `spike1/s01_member_local_unit.c` and `spike1/s18_array_and_member.c` as it will be.
- a site where both places would claim one read or one row (T-A's second outcome).
- whether anything in a unit **without** the array would change (that is a stop).

An outcome of the third row (a row, ghost or invariant kind 0047 item 10 does not have; a base line removed or moved; a
change in a unit without the array) is a **stop**: report it first.

End with the implementation order you will follow for the plan's sub-steps 1 to 5 and the exact list of line kinds
edg-backend needs for `classify_va.py` (each with a regular shape and an example). Then, if time is left in the 75
minutes, start T-C's reading (plan §2, table T-C); T-C itself is due during Part A. Hand back.
