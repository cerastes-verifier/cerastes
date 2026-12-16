# M4.6 session 2, Part B: the build phase (for the fresh il-analyst-b2 and edg-backend-b2)

Your predecessors designed Part B and handed back at the end of their contexts. Their designs are the agreed
interface: **`build/m4.6/s2/part-b-vir.md`** (the il-analyst's: VIR additions, `check.cpp` rules S1 to S12, the exact
emitted Viper, G1 and G2, answers N1 to N7) and **`build/m4.6/s2/part-b-encoder.md`** (the edg-backend's: spellings,
readers, refusals A1 to A11, T0 to T6, C1 to C5, item 6's shapes, the evaluation order). Their reports and state:
`il-analyst-b-report-1.md`, `il-analyst-b-state.md`, `edg-backend-b-report-1.md`, `edg-backend-b-state.md` (read only:
start your own state file `il-analyst-b2-state.md` / `edg-backend-b2-state.md`; reports `<role>-report-<k>.md`).

**The orchestrator's decisions on the two files' open points** (they win over either file where they differ):
- `cerastes_strlen(p)` is an ordinary `size_t`-valued term (the Int formal `sl_p`) wherever an annotation expression
  may stand in the clauses record 0075 item 4 lists (after the atom in the `requires`; the `ensures`; a loop
  invariant; a `check`; a measure; ghost code): an operand of a comparison or arithmetic, an element index, an
  argument of a `pure` application. As a range's or a quantifier's count only alone or with a constant or parameter
  added or subtracted. As a range atom's offset: refused (M8). Item 4's "any other operand is refused" means the
  term's own argument must be a parameter whose string atom the function's `requires` holds. The encoder's table T5
  follows this (the il-analyst's S6/S7 already do).
- Item 6 (iv): a pointer local initialized from a root and never assigned is built; the walking copy (record 0065 item
  13's tie) is built **last**, only if 0065 item 13's existing tie gives the root without new machinery; otherwise it
  is refused (tag `string`, M8) and reported (a listed deviation).
- Refused (tag `string`): a guarded string atom or one not a top-level conjunct (M8); a string atom beside any other
  atom or marker on its parameter (`must_init`, `owning`, `restrict`: record 0075 item 3); a range-parameter root whose
  atom is guarded or has an offset (C5). Accepted: a `requires` string atom with no `ensures` partner (as range atoms).
- part-b-vir.md §8: **row P** (the marked wildcard permission row before the `str_fz_<field>` application) is built;
  case (ii)'s ghost `(offset_of(p) + sl_p) - offset_of(t)` with the atomic row over the bound pointer is accepted (the
  same number and fact as the record's `sl_p - i` with `0 <= i && i <= sl_p`; the record is amended); the ghost formal
  after every ordinary formal and the bound row NEW-L1 in the prologue are accepted (the lint follows); the optional
  `check` on `LStmt::Assign` is accepted (no existing output may change); no step classifier (N4).

**Order.** Read the design files, your role's briefing (`il-analyst-b.md` §2 or `edg-backend-b.md` §2), record 0075
items 3 to 7, and the code you will change. **Edit `src/` or `include/` only once `build/m4.6/s2/GO-PART-B` exists**
(the orchestrator writes it when Commit 1, Part A, is cut). If you are ready before it exists, write your plan of
edits into your state file and hand back saying so; the orchestrator resumes you with the go. The il-analyst-b2
writes the VIR additions (headers, builders) **first** and says in its state file when they compile, so the
edg-backend-b2 can build against them; a change to the interface goes through the orchestrator.
