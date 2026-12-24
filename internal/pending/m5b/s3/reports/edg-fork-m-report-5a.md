# edg-fork-m-2, report 5a (2026-12-24 04:58Z): lane O assembled, checks before the audit

## Outcome
**Tip: `cerastes-m5b` = `26e955d4da1febaa6a1ec73c5476c6e133de47cd`** (worktree `.claude/worktrees/m5b-fork`, clean,
not pushed, `cerastes` not moved). **Binaries for the audit: `$S/m/tip1-bin`** (copy of `$S/m/stock/bin` at that tip; nobody
changes it). Native stock build, 0 `warning:` lines after each pick. All checks pass, **with one thing to decide: the
recorded output of one existing test case changes** (`GH-spec-only-inst` case 7, below).

## The picks [R: `$S/m/pick-<commit>.txt`]
| lane O | on `cerastes-m5b` | on its parent | on itself (`cpfe` and `cpfe-cp`) |
|---|---|---|---|
| `649fef21d8` | `bba3d6ac3a` | `-mixed-call` 10 of 12 fail (`-ok` 4 pass) | all pass |
| `e9d95bf775` | `4f7c76c78c` | 24 fail (`-mixed-value` 18, `-c` 4, `-gnu` 2; the two `-ok` files pass) | all pass |
| `eca3cf4e09` | `61be6747a7` | 3 of 3 fail (`-ok` passes) | all pass |
| `98cce6083a` | `26e955d4da` | `-mixed-template-ok` 4 of 4 fail | all pass |

- No conflict. `ext_intf.rst` and `expr.c` merged automatically; `git range-diff` shows each of the four as `=`.
- `060146232f` is left out: nothing of it is in the tree (`ext_intf.rst` keeps "a using-declaration alone", `decls.c` has
  no `check_using_not_spec_only`), and no test or note of the four relies on it (their `using` lines name sets that hold a
  function of the program).
- Authors and messages unchanged, no trailer, no `cerastes` string in an added line.

## All `GH-*` tests, `m/base-bin` (the merge) against `m/tip1-bin` [R: `$S/m/ghdiff.py`, `$S/m/ghdiff-tip1-{cpfe,cpfe-cp}.txt`]
246 files, 1579 cases; outputs and exit codes compared, `cpfe` and `cpfe-cp` alike. 12 files differ: 11 are tests of this
session, and **`GH-spec-only-inst.sft.cpp` case 7, an existing test**.
- The error is unchanged; the warning `line 65: variable "k" was declared but never referenced` is gone.
- Cause [R: built `dccb4db94c` (warning there) and `dccb4db94c` + the `src/` diff of `bba3d6ac3a` (gone)]: **`649fef21d8`**.
  [I] the error now comes from overload resolution, so the instantiation and `k`'s initializer are erroneous.
- The test's recording `.GH-spec-only-inst.rto/default.7.1.txt` holds the warning, so **Run T will report this case as an
  output mismatch in both configurations**. A pass/fail runner cannot see it.
- **Recommend:** re-record that one case with `-W` in Run T's recordings commit, listed with its reason. I do not commit it
  without your yes. The expected diagnostics (`match_regex`) are unchanged.
- The runner's "not met" lines in those logs are its own limits (per-case `;fn` options, `--il_display` under `cpfe-cp`);
  they are the same under both binaries.

## The new tests in the verifier's mode forced [R: `$S/m/forced-tip1.txt`]
17 files (all added since the merge), `cpfe`: C++ with `--clang_version=210108 --no_defer_parse_function_templates
--instantiate=used`, C with `--clang_version=210108`: **0 failures**. `cpfe-cp` has no
`--no_defer_parse_function_templates`, so C++ is not run there in that mode (C passes).

## For you
- "a fix comes on top": none is on `m5b-o` among the commits you named. If one must be in before the audit, name it.
- `$S/o/upstream-section.md` (left as it is) still describes `060146232f`: the list in the heading of 5.n, the **What**
  bullet "a using-declaration that names only spec-only entities is the error", and in **Implementation** / **Tests**
  `decls.c` (`check_using_not_spec_only`), `GH-spec-only-using-name` and `-ok`. "five pending-change notes `20` to `24`"
  is four: 20, 21, 22, 24.
- Cosmetic: lanes C and O used the same note numbers (`gh-spec-only-20-implicit-declaration` / `-20-mixed-call`,
  `-21-structured-binding` / `-21-mixed-value`). The file names differ; nothing collides.
- The box scripts and run J's failing cases are copied here (small reads, all before 05:00Z); EDG's image is pulled by the
  pinned digest.
- Not run: `edgy`, any recording comparison, a documentation build, an audit.
