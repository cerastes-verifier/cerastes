# T-S (M4.5e1f s1, Step 0): the least statement at calls, one row per shape

Frozen base `S/frozen/base` (57ece29be0). Files per shape: `S/test-mutator/t-s/<shape>/`: `<shape>.c` (symbolic count, main and smoke),
`<shape>_w.c` (three slots, witness), `*.c23|c++20.vpr[.map]` (base), `*.inhale.vpr` (edited: the lowering's target and the lint's
fixtures), `*.smoke<i>.vpr` (probe after statement i), `*.witness.vpr`, each with `.origin`, `.vpr.out`, `.vpr.time`.
Tool: `S/test-mutator/minform.py` (usable for copies, `--copy`); edits `ts_edit.py`; runs `sil.sh` (3 at a time, memrun); reader `ts_collect.py`.
Statement text: plan §3 item 1 as written (one `inhale`, tag "record 0081 item 1"), directly before the amount's binding.
Keeping call: `keep_slot` (`reads(*x)`, `ensures live(x)`) on an element that is not the first, TWICE (one keep alone does not fail today:
the slot keeps half and the callee's one read atom takes half of the first slot's share, which still fits).

| Shape | range lent (statements) | base (c23 and c++20) | edited c23 / c++20 | smoke probes (c23) | witness | Silicon s: base c23/c++20 | Silicon s: edited c23/c++20 | witness s | Outcome |
|---|---|---|---|---|---|---|---|---|---|
| scalars | `reads_range(p, n)` int (2) | permission@L24 | verified / verified | 2 of 2 reported | verified | 3.9 / 4.1 | 10.1 / 4.7 | 4.8 | row 1: build |
| offset | `peek(&p[1], n - 1)` (2) | permission@L24 | verified / verified | 2 of 2 | verified | 5.6 / 4.0 | 6.1 / 6.5 | 5.9 | row 1: build |
| string buffer | `char` `reads_range(p, n)` (2) | permission@L24 | verified / verified | 2 of 2 | verified | 5.9 / 5.9 | 5.5 / 4.8 | 4.9 | row 1: build |
| structures per leaf | `reads_range` over `struct P {x, y}` (4) | permission@L29 | verified / verified | 4 of 4 | verified | 5.3 / 5.3 | 12.0 / 6.6 | 25.6 | row 1: build |
| array-member leaf | over `struct W {int a[3]; int n}` (4: leaf `a` with inner `j`, leaf `n`) | permission@L29 | verified / verified | 4 of 4 | verified | 7.3 / 6.8 | 7.1 / 8.5 | 14.8 | row 1: build |
| rows | `reads_range(a, n)` over `int a[][3]` (2, inner `j`) | permission@L24 | verified / verified | 2 of 2 | verified | 4.3 / 4.2 | 5.9 / 9.0 | 11.9 | row 1: build |
| matrices | over `int a[][2][3]` (2, inner `j`, `l`) | permission@L24 | verified / verified | 2 of 2 | verified | 5.2 / 5.5 | 6.8 / 6.5 | 8.3 | row 1: build |
| array parts of `reads` | `total(s)`, `reads(*s)`, `struct B {int a[4]; int n}` (2) | permission@L28 | verified / verified | 2 of 2 | verified | 4.0 / 4.1 | 6.2 / 5.8 | 5.7 (four slots) | row 1: build |
| guarded atom | callee `n == 0 \|\| reads_range(p, n)` (2; probe `!(g && C > 0)`) | permission@L26 | verified / verified | 2 of 2 | verified | 6.0 / 4.5 | 4.8 / 4.9 | 6.8 | row 1: build |

- Every shape is the table's first row: the base reports `permission` at the call, the edited text verifies, every smoke probe is reported (no other
  error beside it), the witness check verifies. No shape is in rows 2 to 5; no "stop: unsound".
- §5: every edited time is within 1.5 x base + 10 s (largest: structures, c23, 12.0 s against 5.3 s).
- Control on the witness check (2 runs, not in §7): `lm` fixed to slot 0's share (`toolcheck/{scalars,member_array}.badwitness.vpr`) fails the bound
  assert and then the marked row, so the witness asserts can fail and the witness runs are not vacuous.

## Three rows added for the advisor's read (record 0081)

| Shape | range lent (statements) | base (c23 and c++20) | edited c23 / c++20 | smoke probes (c23) | witness | Silicon s: base | Silicon s: edited | witness s | Outcome |
|---|---|---|---|---|---|---|---|---|---|
| element atom, array leaf | `peek_elem(p, 1)`, `reads(p[i])` over `struct W {int a[3]; int n}`, range_reads caller (2: leaf `a`, inner `j`; `C` = the atom's count, `t__3 := 1`; leaf `n` keeps its first slot) | permission@L28 | verified / verified | 2 of 2 | verified | 9.4 / 9.2 | 9.6 / 9.8 | 9.3 | row 1: build |
| string atom | `look(s)`, `cerastes_string(s)`, from the caller's own string parameter (2) | permission@L20 | verified / verified | 2 of 2 | verified | 7.1 / 4.9 | 7.6 / 6.4 | 6.4 | row 1: build |
| scalars beside a predicate | the scalars shape, plus a `CERASTES_PREDICATE` over `owns_block` that a contract names (2) | permission@L36 | verified / verified | 2 of 2 | verified | 5.8 / 5.3 | 6.2 / 6.0 | 6.3 | row 1: build |

- The row form `reads(a[i])` over `int a[][3]` is refused (`unsupported_annotation`: "an atom on a row"), so the element row uses the struct form.
- String atom: the count is a `t__<n>` local, as T-A says: `t__2 := (offset_of(p_s__0) + sl_s__0) - offset_of(t__3)` (the ghost length from the bound
  value) and `C` is `t__4 := t__2 + 1`; the fields are `v_schar`/`d_schar`. The atom spelling is `cerastes_string(s)` (there is no `reads_string`).
- Predicate: the body of `cell` must be `cerastes_owns_block(q)` (an `owns` body is refused, M8). The driver's command line was read from the running
  process (`toolcheck/driver-cmdline.txt`): `--numberOfErrorsToReport 0 --numberOfParallelVerifiers 16 --exhaleMode=2`; the edited, smoke, witness
  and base Silicon runs of this row used exactly those (`sil_drv.sh`).
- `minform.py` gained `--inner-only` (an element atom: only leaves with an inner binder) and matches a first slot whose lower bound is an offset sum
  (`x.off`), which the nine earlier shapes did not have.
