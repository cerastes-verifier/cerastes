# The lint survey (Explore, Opus, read-only; 2026-12-26)

The agent's report, verbatim. Line numbers are `main`'s at `437e6667b9`.

Lint survey for M4.5e1f, main at 437e6667b9.

**Conventions.** `L`, `T`, `M`, `TM`, `TT` = `/home/matt/Documents/cerastes/cerastes/scripts/` + `lint_viper.py`, `test_lint_viper.py`, `lint_mutate.py`, `test_lint_mutate.py`, `test_viper_tokens.py`. [R] = read, [I] = inferred, [P] = read and confirmed by calling the lint's functions in memory, through `python3 -c`, on about 20 fixture and spike files. I ran no corpus lint, build, test or verifier. One read-only grep began with a `cd`, against your rule; nothing changed.

## 1. Architecture and gates

- **Entry:** `main` L:30451 → `lint_files` → `lint_file` L:30335, which runs the text rules and then the token check. The text rules are `lint_vpr` L:27091 → `_lint_vpr_variants` L:27128 → `_lint_vpr_once` L:27219-27549. [R]
- **No registry:** `_lint_vpr_once` calls about 80 `lint_*` functions by hand. [R]
- **Reading:** line-based regexes over `split_source` (code and comment per line), with no Viper parser. Some rules return a `.view(src)` that rewrites the lines they accepted for later rules. [R]
- **No closed statement list for ordinary bodies.** An unassigned `var mv: Perm` and `var wv: Int` pass. [P]

**Gates on the two planned lines**

| Gate | Refuses them? |
|---|---|
| **Token allow-list**, `/home/matt/Documents/cerastes/cerastes/scripts/viper_tokens/allowed.txt`:6 ("must never appear"), `token_check.py` rule (e) | **Yes, every file** [R] |
| `forall` shapes, `lint_quantified_rows` L:18860; `QUANT_STMT_RE` L:14467 has no `inhale` | **Yes, always, the lower-bound line**; the witness line passes [P] |
| `_string_call_problem` L:22102 (about 22139): only asserts, assignments and case splits between the ghost-length binding and the call | **Yes, both, at every `reads` string argument** [P] |
| Dispatcher `statement` L:28199 (about 28271) | **Yes, inside `fnptr_call_<k>`** [P] |
| `fn_row_problems` L:29104 | **Yes, the lower-bound line over a function-pointer table** [P] |
| RO4 L:24570-24575 | **Yes, where the base local is tied to a tagged `const` array** [P] |
| `ro_boundary` L:24149 | **Yes, where a call also carries a holder's rows** [P] |
| Kept walk L:26209 | Yes in the step [P]; also give-back and entry-to-loop [I]. Not elsewhere |
| Landing L:29744, 29770 | Yes [P], but call rows do not stand there [I] |
| `_held_lend_context_ok` L:25428 | Yes, if an inhale carries a held-group term `perm(..) - (..)` [P] |

**Other executable mentions that do not refuse them** [R]
- The tag rule, L:27275-27282.
- Raw-text gates, L:27286-27291. They read the comment too, so the reason may hold no `"`, `@`, `/*` or `*/`. [P for `"`]
- `[` L:27304; digit glue L:27313.
- Token field, L:4856 and 11109: only lines naming `tok`.
- Duplicate `acc`, L:7766.
- Keyword spacing, L:10146: needs `inhale (`.
- User quantifiers, L:16338; pure functions, L:19362.
- `LIT_` lines, L:23516; `ARGV_LIVE`, L:25126.
- `_KEPT_STATEMENT_RE`, L:25867: read only behind `assert ` (L:26101).
- Delimiter sets, L:599, 28487, 28790.

The remaining mentions are docstrings or messages.

## 2. Rules on a call's rows

**No rule recognizes the zero-form row group.** I dropped the shape, first-slot, liveness, `none < t`, `t < write`, marked, flags and liveness-sum rows one at a time, and the lint accepted each. [P] Only offset calls require their shape row.

| Rule (records) | (a) local in amount | (b) inhales inserted | (c) first-slot row dropped | (d) marked rows first |
|---|---|---|---|---|
| `lint_perm_locals` L:3909, with `_range_amount_inner` L:3452, `_range_amount_slot_ok` L:3496, `_struct_range_minimum_ok` L:3434, `_site_amount_inner` L:3361, `_min_leaves` L:3338 (0038.9, 0060.6, 0063.8, 0064.7, 0065.8) | **Violates** [P] | ok | ok | ok |
| `_capped_dividend_ok` L:3514, literal holders (0075.10) | **Violates**, same grammar [I] | ok | ok | ok |
| `lint_offset_calls` L:15441 (0065.8) | ok | ok if every bound reads `offset_of(A) + T` | ok | **Accepted, but the rows leave its window** (Surprises) [P] |
| `lint_quantified_rows` L:18860 (0059.7, 0060.16, 0064.17) | ok | **Violates** | ok | ok [P] |
| `_string_call_problem` (0075.6) | ok | **Violates** | ok | ok [I] |
| `lint_held_lends` L:25831 (0075.9) | with a term on the line, only names `t__N` or `amt_N` pass; `mv` fails [P] | see item 1 | ok | ok |

Record 0067 supplies the G and R families, not a call rule. Order D over the whole spike file raised no finding. [P]

**Your specific questions**
- **`perm(` under a quantifier:** no rule names it. It fails because the `forall` matches no shape. `perm` is banned by name in loop invariants (L:3909), guards (`GUARD_BAD_RE`, about L:3228), user quantifiers (L:16338) and pure functions (L:19362). [R]
- **Declared but never assigned:** no general rule; only `hsl_` snapshots, L:4598. [R]
- **Local names:** no general rule. The kept-walk net claims `w_<letters><digits>_<n>` (L:25869), so `w_v_4` would trip it. [P]
- **`Perm` locals assigned exactly once:** not general. It is required for snapshots (L:16185) and capped locals (L:3547). [R]

## 3. Adding a shape

**Best small example: commit 0094e2f709 (question 1421).** [R]
- **Lint:** 177 changed lines; `read_return_unfolds` and helpers, L:29886-30037.
- **Tests:** `ReturnUnfoldTests` T:45074, 13 methods. Fixtures are encoder output in `testdata/return_unfold/`; mutants are inline edits.
- **Battery:** 45 lines, `return_unfold_mutants` M:3189, 7 classes; `ReturnUnfoldClassTests` TM:2576, 2 methods.

**Closest design:** `lint_held_lends` L:25831. It accepts an exact text, then rewrites it to the old one. S15's freeze (38060d9205) is much larger: 914 lint lines and 44 classes today.

**Classes**
- A class is a name in the tuple `CLASSES` (M:384; 426 on main) plus a generator returning `Mutant` records.
- Families are slices between two names, so position matters. `generate` M:5036 dispatches.
- Tests pin the class set, counts per fixture, and that every mutant is refused.

**Time**
- `test_lint_mutate.py` alone took 37 minutes (`internal/pending/s14/s1/lint-owner-report-1.md`:21).
- Both lint suites took 486 s at 16 jobs in an S15 session 1 lint-owner report.
- I found no recorded wall time for a corpus battery; one ran 31,565 mutants (`internal/pending/s15/s1/lint-owner-c-report-1.md`:26).

**Record 0067 on assumed facts** [R]

| Item | Content |
|---|---|
| 1 | G family: tags, trusted methods, axioms, assumed quantifiers and facts, `Perm` discipline. Never weakened |
| 9, 10 | "Survivor" and "killed" defined; a part owes twins for its new row shapes |
| 12 | Positions that always stay refusals, including every `requires` |
| 15 | Inhale-exhale pair, strings, block comments, `\r`, glued digits, `define` |
| 16 | Each new check row needs a killed mutant |
| 17 | Token check and allow-list; one thing per line |

**No item says what a tagged `inhale`'s formula must be.** Other tags are pinned: axioms by exact text (L:1062), domains by record (L:1034). L:17171 covers only `requires` facts of `__wf` methods.

## 4. S15, the pin move and M4.5e1f

S15's worktree is clean at 9604346b7e. `m5b` does not touch the lint: its commits change `test_run_tests.py` and `system_fixture` headers, and its worktree adds 4 lines there and one header. [R]

| Function or rule | S15 so far | S15 later (plan) | Pin move | M4.5e1f |
|---|---|---|---|---|
| `ROBlock`, `ro_*`, `lint_read_only`, `ro_body` | **yes**, most hunks | **yes**: G2 leaves, Parts A and P | no | maybe, RO4 and boundary |
| `_lint_globals_rows` | yes | yes, Part P | no | no |
| `lint_held_snapshots`, `_held_lend_rows`, new `held_cell_row` | **yes** | likely [I] | no | maybe |
| `_lint_vpr_once` | yes, one message | likely [I] | no | **yes**, new call |
| `lint_freezes` | no (built in session 1) | yes, Parts A and M | no | no |
| `lint_string_atoms`, `_string_call_problem` | no | likely, Part S [I] | no | **yes** |
| `lint_perm_locals` and amount grammar | no | Part M possibly [I] | no | **yes** |
| `lint_quantified_rows`, `lint_offset_calls`, dispatcher body, `fn_row_problems` | no | no | no | **yes** |
| `CLASSES`, `generate`, ends of T and TM | **yes** | yes | no | **yes**, textual conflicts |
| `allowed.txt`, `test_viper_tokens.py`, `viper_mutate.py` | no | `viper_mutate.py` | no | **yes** |

**Plan for sessions 3 to 5:** 3 = Parts A and Z (read-only and frozen arrays); 4 = Parts S and P; 5 = Parts M and D. Lint content is at plan lines 250-289.

## 5. Other consumers

- **`viper_mutate.py`:** never mutates an `inhale`. Rows match `CHECK_LINE_RE` (assert, requires, ensures, invariant) and `exhale` has its own class. `ROW_KEYWORD_RE` :1075 also omits it, so new-shape accounting misses it. "Killed" means fewer or new errors, or a verified mutant. Deleting an `inhale` leaves the local free, so `none < t` should fail: killed as `new`. [I]
- **`viper_tokens`:** knows the keyword and refuses it; trailing comments are fine. The change touches TT:181, 186, 312, 335, 607 (keyword count), 614 and 758; check :348. The corpus test fails on an unused entry, so the entry must land with the first emitting program.
- **`run_tests.py`:** no grep for `inhale` in emitted text. It maps "Inhale might fail" to `inhale.failed` (:1112), as does `/home/matt/Documents/cerastes/cerastes/src/driver/silicon_output.cpp`:26. An `inhale` line needs no map entry.
- **`regen_vpr.py`, `rejections.py`, `object_identity.py`:** no effect.
- **Lint tests asserting that an inserted `inhale` is refused:** T:7489, 7952, 8347, 9050, 12139, 32850, 33122. They hold if the new rule is exact.

**`check.sh` stages** (`build/vpr` is written by stage 7)

| # | Stage | Does |
|---|---|---|
| 1 | edg tree | submodule check |
| 2 | vlibc tree | submodule check |
| 3 | build | bootstrap, build only |
| 4 | lint | shell, format, paths, headers, docs, `mutate --validate` |
| 5 | edg configuration | config, options, vlibc headers |
| 6 | harness self-test | all `test_*.py` |
| 7 | tests | `run_tests.py` |
| 8 | viper lint | **reads `build/vpr`** |
| 9 | vir self-test | Silicon and lint over `build/vir-selftest`; minimum case counts :210-211 |
| 10 | token table | **reads `build/vpr`** (full check only) and the self-test |
| 11 | walker oracle | goldens against the IL print |
| 12 | run-time contracts | GCC 16 |
| 13 | docs | build and examples |

## 6. Silent traps

**What the tag rule checks (L:27275-27282):** for each code line, the first `inhale` or `assume` needs a comment ending in `cerastes:inhale-ok` plus any non-blank reason. Nothing else.

**Accepted today by the text rules** [P]
- `inhale false` in a loop body, before a call, before `label l_end`, and in a `__wf` method.
- `inhale acc(.., write)`, and a tagged `assume false`.
- Two inhales behind one tag (the token check would catch that one).

`internal/notes/m4.8.md`:482 already lists "a tagged `inhale` with any reason text". Only `allowed.txt` stops these now, so **adding `kw inhale` removes the last barrier unless the shape rule lands in the same commit**.

**What the rule must pin.** The later marked rows still check the amount, so the danger is an unsatisfiable assumption. [I]
1. Exact text of both lines, paired and adjacent; any other `inhale`, and every `assume`, refused.
2. The guard `N > 0`. Without it an empty range assumes false.
3. The same base, bounds, count and field in both lines, the call's own, with none reassigned in between.
4. The witness's own bounds.
5. **Fresh locals per site.** Reusing `mv` after permissions change can assume two different minima, which is false.
6. Each local appears only in its `var` line, its two inhales and one amount. Never in an invariant.
7. Place: directly before that amount, in a bodied `f_` or `fnptr_call_` method; not in `__wf`, trusted or prelude methods, landings or kept steps.
8. No `acc`, no heap value, only `perm` of that cell; a fixed reason text.

## Surprises

1. **Order D silently disables an existing check.** `lint_offset_calls` reads only from the shape row to the call. With marked rows moved above it, a row missing its offset is accepted; in place it is refused. [P] `call_mutants` (M:892) uses the same window, so the battery would lose those mutants too.
2. **String `reads` arguments use the same first-slot amount** (`testdata/part_s/str_calls.vpr`:191-193), so the change reaches `strlen`-like calls.
3. **The emitter has no `Inhale` kind** (`src/vir/lowered.h`:244).
4. **Record 0060 needs amending:** item 6 says "`perm` cannot stand under a quantifier"; item 8 says order D "is not built".
5. **Array copies keep their own first-slot minimum**, `array_copy_call_problem` L:12996, outside the described scope.
6. **Design suggestion** [I]: a view like `lint_held_lends` that checks the group, blanks the inhales and puts `perm(first..)` back would leave most item 1 gates untouched. It must then own the tag check, and RO and function-pointer rules that read the original text still need care.
