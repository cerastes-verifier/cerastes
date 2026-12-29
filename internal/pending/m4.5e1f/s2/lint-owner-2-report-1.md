# lint-owner-2 report 1: the lint's third form of `lint_least` (M4.5e1f session 2, Part P)

Done: written, run, green on what I ran. Not run: the three whole suites (yours, below). 0 counsel calls. No build. 2026-12-29T05:10Z.

## Files
- `scripts/lint_viper.py`: the loop form, a block before `lint_least` (`_least_place`, `_least_loop_rows`, `_least_part`, `LeastPlace`); `lint_least` dispatches on the binding's
  target (`kr_`, `kav_`/`kad_` whose value holds a `lm__`); the gate also takes `kr_`/`kb__`; a second sweep for `kr_`/`kb__` words. Call and copy forms unchanged.
- `scripts/lint_mutate.py`: 17 classes `kr-*` (`KR_CLASSES`, `kr_mutants`).
- `scripts/test_lint_viper.py`: `LoopLeastTests`. `scripts/test_lint_mutate.py`: `LoopLeastClassTests` (**not in my file list**; lint_mutate's self-test, nobody else's: check it).
- `scripts/testdata/least/loop_{guarded,parts,heap,main,nested}.{c,vpr,vpr.map}` (git add -N done) and README; `.vpr` and `.map` identical under p2 and p3.
- `S/tools/lint_battery.py`: takes `KR_CLASSES`, adds `loop-token-*` (every token of every loop-form line), skips the call mutants for a loop's binding.
- `scripts/check.sh` is modified in W and is not mine.

## The rule, as built
- Range place: two statements (value, flag; one receiver and range), `kr := ((G && (C > 0)) && (L < A)) ? L : A` (A: a `Perm` formal or the entry's `amt_0 := write / 2`),
  `assert none < kr` right behind it (in `if (G) {` for a guarded place), `kr` declared once and assigned once.
- `kb__n`: one `:=`, above the statements in their block; the rows must be the statement's text with its value written out.
- Before the `while` (only entry-kind lines between, `label lh_<loop>` among them): exactly one marked row per field at `kr`; every snapshot of the loop bound before its
  first entry row; no other amount on that leaf and range. One permission conjunct per field at `kr` under `G`; at least one back-edge row per field, directly in the body
  (or in `if (G) {` there). The sum form's addend only in entry and back-edge rows, only the sibling array part's `kr`, its condition rebuilt from the sibling's terms.
- `kr_`/`kb__` anywhere else in the file: refused.
- Heap part: one statement, `kv := (none < lm) ? lm : perm(B.f)`, one `:=`, one marked row at `kv` before the `while`; view `perm(B.f)`.
- View: statements, `kr`/`kb` lines blank, `kr` read as `A` on the accepted rows.

## What ran
| Check | Result |
|---|---|
| p3 self-test files (S/orch/st-p3), the 87 that pass the gate | 87 clean; the base lint refuses all 30 with a loop form |
| 78 p3 Viper of new/changed tests and the keeper loop tests | clean but the two element files below; `main_args_callee_consumes*` included |
| own shapes (do-while, call in the condition, `continue`/`break`, two `for`s, offset with `kb`, guarded division) | 4 files clean |
| `loop_*` fixtures | 5 clean; base lint refuses each |
| `LoopLeastTests` + `LeastStatementTests` | 59 OK |
| `LoopLeastClassTests` | 2 OK (every `kr-*` mutant refused by a record-0081 message) |
| battery on the 5 loop fixtures | 3,387 mutants, 18 clean, all in `loop_heap` |

The other 6,100 self-test files do not pass the gate (no changed code path); not linted by me.

**The 18 survivors** are lines the older rules own, and the base lint accepts the same change on the base text (spot-checked 7 of the kinds with `S/lint-owner/heapbase.py`):
the case split `if (kv > none) { }` (6: a hint, no claim); the guard and count of the part's permission conjuncts (8); the count and name in the part's back-edge rows (4).
My form ties the part's binding and entry row only, as 5b says.

## FOR YOU: the element-atom tests (not fixed; the briefing's "report the lines")
`tests/memory/range_loop_least_element.c` and `tests/memory/negative/range_loop_least_element_vacuity.c`: 7 problems each, in p3's Viper lines 155, 156 (permission conjuncts
over two binders `k, j`), 159 (flags kept: `forall` and `old[`), 160 (range), 161 (values kept: `forall` and `old[`). These are decision 0059 item 8's conjuncts over two
binders for an element atom at an offset: the older loop-conjunct rule does not have them. The BASE binary's Viper of the same program is refused on the same five
conjuncts (lines 135, 136, 139, 140, 141), so it is a gap from before Part P. Admitting them means widening the older rule (flag, range and value conjuncts are not in my
form), so I did not. Drop the two tests (and any other loop over an element atom with an array member), or give the rule its own item.

## Run the three suites
    bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s2/tools/lintfinal2.sh
It writes its own checksums to S/orch/lintfinal2.sha. The files now:
    69a234521907dde1193f0c3e12e322c06f3e65e8388ec22c48c98ccfe3251f27  scripts/lint_viper.py
    3ee0a9cb02ab5e0c814531acec2d1b6d09433521bb7d864c32c25d680ef7d545  scripts/lint_mutate.py
    5f2aa907d8e168c403583e4e968d54443408d18eb2294841c6a155b3be1520d1  scripts/test_lint_viper.py
    88656c8ff3b349b4c245ef845da4b617ae7dcec7cd4cb7c20a9c1c7c9ac3e5a9  scripts/test_lint_mutate.py
    d03eb3948c4bb2ac0f6f253eb681735c4867599716907f654a1459f860e25c2a  scripts/viper_tokens/allowed.txt
    c5785b39884432d3f839627ce8704a646b9995c08b94a0aaaae8aaf65788917b  scripts/test_viper_tokens.py

## What no lint can see
1. Whether a place should have taken a snapshot (the keeping call, the time rule): one left at `amt_k` is the base text.
2. Whether `A` is this place's atom's amount and whether the range and a `kb__` term are the C++ atom's: they are tied to the loop's own rows, not to the source.
3. A heap part's least of `none` leaves the part unheld with no row failing at the loop; its conjuncts and back-edge rows stay the older rules'.
