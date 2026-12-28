# il-analyst, report 1 (M5b keep-written, half A, a1, A0)

## Outcome
T-V (first pass), T-O, T-U and T-N are written: `S/tables/{tv1,to,tu,tn}.md`. **§2 cannot go into record 0084 as it
stands:** verified tests hold constants that no clause of C1 accepts (T-O, "Findings"). T-U: all five bugs reproduce on
upstream `6c9d69db9f`. T-N: nothing blocking, but one candidate wrong verification needs a prover run.

## For the orchestrator, in order
1. **F6, the widest (STOP as written):** an enumerator used as a whole initializer, element or `case` label with no
   conversion (`enum E y = A;`, `{RED, BLUE}`, `case U0:`) is a bare constant that keeps only the name (no expression:
   `make_sym_constant_operand`, `exprutil.c` 8715 to 8726; field 0 by M5). 84 constants in 42 test files, 20 of them
   `verified` [run]. Proposed: the fork keeps there the `enk_constant` expression of the enumerator that a converted use
   already has, so (a) applies. Not a (g) row by name and value (unsound when an expression was lost). **This is my
   proposal only: counsel has not seen F6 (found after its call).**
2. **F1 to F4 (STOP as written), with counsel's wordings in `to.md`:** function-name strings (every `assert()`);
   `static_assert` messages and attribute strings (C3 excludes them by holder); run-time elements, designators; the end
   pointer of a range `for` (2 tests).
3. **`int{}`, `E{}`** get the zero from `value_initialization` and then a cast flag: T-C must list
   `scan_braced_init_list_cast` (`expr.c` 30863) as keeping value 2, else a verified test is refused. Value 2 must be set
   after `make_value_initialized_constant` returns (the zero is converted).
4. **O1, possibly unsound and older than this row, NOT run** (counsel, by reading): `sizeof(decltype(
   __PRETTY_FUNCTION__))` appears to verify with the front end's count; g++ 16's differs. Needs `cerastes verify` of
   `unsigned long f() CERASTES_ENSURES(r, r == 18) { return sizeof(decltype(__PRETTY_FUNCTION__)); }`.
5. **F5 (not a stop):** `enum F : unsigned { A = 1 }` and kin become refused unless the field is carried through
   `decl_spec.c` 5676. No test holds one; it is ordinary code.
6. **Counsel's O2, O3 (rule text, no program known):** C1 (e)'s "covers its members" holds only for a reader that reads
   the list behind the expression (`unfold_aggregate` returns the folded list for `c ? S{1} : S{2}`); clearing a
   container's field must clear its members'.
7. **T-I and T-V's second pass:** `--il_display` omits file-scope types, constants and expression nodes that only a
   function's region refers to (the bound referrer constants among them). `cmp2.sh` does not see them; my tool completes
   the display under gdb (needs a `cerastes-fe` with debug info: `tv.py --fe`).

## Counts
17,344 runs, 0 failures (after reruns with the system fixture and vlibc source directories); 184 groups, every constant
assigned to a T-O row.

## Limits
Sites marked [read] in `to.md` were not seen under gdb. The `ck_dynamic_init` kind list is counsel's, not checked by me.
Whether cerastes accepts or refuses anything was never run (no prover). `explicit(bool)`'s refusal is read only.

## Counsel (1 of 3)
`S/counsel-report-il-analyst-1.md`: Q1 function-name strings: a "C3 only" (g) row with a narrower condition than mine
(excludes compound literals). Q2: exclude by holder, not mark. Q3: dynamic init walked by kind; field designators only;
an empty aggregate needs value 2 on itself; an address target is covered but its bytes are judged; `&U::n` refused.
Q4: the range-`for` count as a "C3 only" (g) row found by structure. All of it changes 0084's text: yours.

## Files
`S/tables/{tv1,to,tu,tn}.md`, `S/tables/{to,tn,tu}/` (probes), `S/il-analyst/tools/` (`tv.py`, `ildisp.py`,
`gdbcomplete.py`, `mklist.py`, `tvgroup.py`, `torows.py`, `cons.py`, `tn.py`, `bt.sh`), `S/il-analyst/tv1.tsv`.
Nothing of mine is running. A cleanup command built on a shell variable was refused by the harness's safety check; I
removed my own files by literal paths instead; `S/il-analyst/tmp/` (empty) remains.
