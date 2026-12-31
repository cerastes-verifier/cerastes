# S10 common dossier: verdict path, trusted base, known gaps

W = `/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10`. Target `16b59a7724` (W's HEAD has the same
`src include scripts tests doc third_party`; line numbers are of that tree). Corrected from
`internal/pending/s10/planning/survey-surface.md`. **How to run things: `W/internal/pending/s10/tools/README.md`**
(the bench: `attack.py`, `sweep.py`, `memrun`); the frozen build is `W/build/s10/frozen/eval/`.
`[inferred]` marks a conclusion from reading; nothing here was run.

## 1. What "verified" needs

| Gate | Where |
|---|---|
| Silicon prints one banner, one success line, no stray line, no error entry, exit 0 | `src/driver/silicon_output.cpp:251-284` |
| no mapped failure, no user error, no fault hook | `src/driver/pipeline.cpp:85-110`; line printed 111-116 |
| front end returned 0, back end ran, program encoded, at least one function | `src/driver/verify_main.cpp:990-1026` |
| all readings and pragma gates pass | `verify_main.cpp:1028-1298` |

- Status 0 verified (also `--help`, `-h`, `--version`), 1 errors, 2 refused or nothing to verify, 3 tool failure,
  inconsistency, interrupt, fault hook (`verify_main.cpp:90`). A crash may end in 139 with no message (a 500-member
  structure; the handler at `verify_main.cpp:495-505` has no alternate stack).
- Silicon (`src/driver/silicon.cpp:75-93`): `-Xss256m ... --numberOfErrorsToReport 0 --numberOfParallelVerifiers N`,
  plus `--exhaleMode=2` exactly when the text declares a predicate. No `-Xmx`, no Silicon or SMT timeout; only the
  driver's `--timeout` (default 300 s). Tool paths are compiled in, checked only by `access()` (`:823-831`).
- Status 3: timeout, signal, no start (`pipeline.cpp:55-69`); unknown message or reason, SMT timeout, no position,
  no map row, ambiguous rows, another reason than the row's (`src/driver/report.cpp:220-334`); warning, stack trace,
  second verdict, exit 0 without success line (`silicon_output.cpp:253-281`); malformed map (`report.cpp:151-193`).
- An `internal` row that fails beside a user error of the same function is a note, status 1, never 0
  (`report.cpp:345-362`).
- **One warning is skipped** before the verdict: Silicon's axiomatisation warning on a `pf_` function
  (`silicon_output.cpp:207, 231`); the unresolved expression becomes an arbitrary value.
- No path from a tool failure, unknown message or missing file to "verified" was found [inferred].

**Options that change what is proved** (parser `verify_main.cpp:251-434`): `--std=c23|c++20` (default by
extension); `-I` (a program read differently in the build's order is refused, 1158); `-D` (reserved names refused,
`src/driver/edg_args.cpp` `macro_refusal`; `-DNDEBUG` allowed; `-U` refused); `--stdlib=`, `--compiler=` (the
second **runs the named program**, 230-248); `--strict-init`, `--strict-owner` (extra refusals only);
`--cerastes_verify_selftest=<hook>` (332-351, 158-181): **any user can pass it**; fault hooks end in 3, but
`library_fixture`, `vlibc_source_fixture`, `system_fixture`, `include_evidence` may end "verified" with extra trust,
and the line names them (1300-1321).

## 2. The trusted base

**`inhale` (one site):** `src/viper/emit.cpp:551-552`, "the least share over a range (record 0081 item 1)": a fresh
amount equals the smallest permission over a non-empty range, attained at a witness.

**Bodiless methods** are the real assumptions: tagged `cerastes:trusted-contract` (`emit.cpp:761`), with
`decreases _` (termination assumed, `:802-805`). Lines of `src/vir/lower.cpp`:

| Family | Sites | Assumes |
|---|---|---|
| `alloc_<t>`, `alloc_<struct>` | 1361, 2118 | fresh block, uninitialized, full permission |
| `alloc_arr_*` | 1466, 1610, 1715, 2055 | same for arrays, plus length facts |
| `zero_arr_*` | 1498, 1631, 1748, 2071 | every element zero and initialized |
| `copy_arr_*` | 2018 | element copy between distinct blocks |
| `program_start` | 2269 | initial globals, literals, const shares, argv |
| C function without a body | 43713 (reasons `src/backend/encode.cpp:12327-12335`) | the contract: vlibc, another unit, system file |
| function-pointer externals | `encode.cpp:43514` | unconverted targets satisfy the type's contract |
| typed heap views | `encode.cpp:50916` | `malloc`/`calloc`/`free` of one type |

The freeze methods `fz_*` have bodies (`lower.cpp:1826, 1935`) and are proved.

**Prelude** (`src/viper/prelude.cpp`): memory model and `domain Block` 188-251 with **four axioms**, 217-223
(`loc_inv`, `loc_nonnull`, `member_inv`, `member_lv`; records 0028, 0033-0036). `ARGV_LIVE` (0075), `rank` (0088),
globals and literals are uninterpreted without axioms. Arithmetic and bit functions 16-186 and 314-438, sequences
253-298, `str_fz` 300-312 have bodies. Axiom-free ghost domains per `__wf` method: `emit.cpp:738-757` (0061). Lean
models (another lane, older tree) show the axioms, trusted families and `inhale` satisfiable, not that the encoder
matches the model.

**vlibc:** `third_party/vlibc` (`8034236e`); `tests/vlibc/trusted_contracts.txt`, 36 entries: `stdlib.h` 15,
`string.h` 21. `include/cerastes.h:135-185` declares the specification functions, never defines them; the encoder
gives their meaning. No trusted lemmas: a lemma without a body is refused (`lower.cpp:43461`).

**`f__wf`** (`internal/encoding.md:403-405, 444-448`): a second method checks each contract. It has no heap; each
read is a ghost formal (`hv_..`) asserted owned under the earlier clauses, and it **assumes** facts: aliasing places
hold equal values, a `reads` place keeps its value, two `owns` of one clause list differ. These were tested by
counterexample, not proved (`internal/notes/standing.md:99-101`): a false one accepts an ill-formed contract.

**The lint** (`scripts/lint_viper.py`): inhale only as the least statement, tagged bodiless methods, the four axioms,
a map row per check, `decreases`, no backward goto, flags, amounts and lends, `tok` positions and leak `forperm`,
quantified-row shapes, predicate and list rows, `__wf`, const and literals, function pointers, tokens. **It runs
only in the project's check (`scripts/check.sh:246, 276`), never on a user's program:** lint every kept `.vpr`
(`CERASTES_JOBS=1 python3 scripts/lint_viper.py f.vpr`, `.map` beside it; `--keep-vpr=/abs/f.vpr` writes both). A
verified program the lint refuses is a candidate finding (plan §3.1); known false refusals: handoff §5,
`internal/notes/s9.md`, Audit J note 6.

## 3. Surprises already seen (report only as a new class)

1. Status 0 without a proof: `--help` anywhere after `verify` (`verify_main.cpp:271-280, 818-821`).
2. User-passable fixtures (§1).
3. The lint never runs for a user.
4. `posix_spawn_file_actions_addchdir`'s result is ignored (`silicon.cpp:150-160`); Silicon gets the relative name
   `program.vpr`, so a failed call would read the caller directory's file of that name. Very unlikely.
5. The skipped warning (§1).
6. The success line omits `-D`, `-I`, strict flags (`pipeline.cpp:111-115`): `-DNDEBUG` removes asserts silently.
7. Unread text under "verified": bodies of pure functions nobody applies (their `CERASTES_CHECK` too); ill-formed
   contracts nothing uses.
8. A self-contradicting contract without a body makes all after the call verify; no page warns of unsatisfiable
   `requires` [inferred from a search].
9. The source is read several times in one run; a file rewritten meanwhile is a recorded gap.
10. A position-map row without a file is accepted (`src/viper/posmap.cpp:26`): wrong place, not wrong verdict.

## 4. Known gaps (do not rediscover; a new program in a known class is one ledger line)

- **`internal/handoff.md` §5, from line 149:** unsound, on the pages: two compilers' macro spellings, reserved names
  a program defines, `-D_GLIBCXX_DEBUG`, own `locale.h` with `-I`; libc++-only C functions; **annotations naming a
  pointer whose object has ended** (loop invariant, pure function, `cerastes_strlen` after `free`); **`!(p <= q)`
  on two nulls**; a contract without a body that contradicts itself; other files breaking the contract (`static`
  local handed out, function typedefs, two structures of one name); what reaches the linker; recursion across files;
  rewritten files; configuration macros off the list.
- **Pages:** `doc/modules/ROOT/pages/verifying.adoc` 1825 (feature macros), 2013 and 2089 (statics across files),
  2056 (headers read differently), 2343 (pasted macros); `annotations.adoc` 441 (typedefs per file), 1701 (ended
  objects); `memory.adoc` 1869 (null orderings).
- `internal/notes/m8.md`, "The deferred list at M4's close" (line 1392; mostly fail closed).
- Records' "Not built" sections (0075, 0076, 0085-0087); S23's forms (plan §5.1).
- `internal/cerastes_bugs/` holds no bug yet (README only).

## 5. Where checks are untested: the mutation run

`internal/pending/m4.8/mutation/`: `README`, `units.tsv` (`state, origin, class, category, message, killed,
survived, ...`), `open.txt.xz` (open units with an example and the tests expecting the message), `forms.tsv`,
`summary.txt`. 1,157 of 1,754 units are `open`: permission 695, function-type:permission 182, exhale 41,
uninitialized 38, lifetime 31, leak 27, precondition 24, out-of-bounds 23, overflow 17, null-dereference 12.
"Open" means no test notices the check weakened, not that a wrong program verifies. Origins are lines of
`lower.cpp` at `6a648313a2`, not of the target, and **that base predates the code of records 0085-0088**: their
new checks were not mutated by this run. `internal/notes/s22.md` lists where nothing of Silicon's own stands
behind a check: null tests of formed addresses, `unsequenced`, leak rows, overflow, liveness amounts, unread flags.

## 6. What earlier audits did not reach

| Audit (`internal/pending/m4.8/s3/`) | Covered | Not covered |
|---|---|---|
| `audit-J/report.md` | 343 programs on the joined tree; none wrongly verified | predicates and list walks in loops beside other rows; function-pointer calls in such loops; ghost statements, lemmas; `--strict-*`; long tier; capped string results; commits after `442d031b66`; five programs hit limits |
| `reports/audit-Q-report.md` | new `forall` positions, 1,606 programs | C++ through Silicon; a one-parameter predicate body with a quantifier under `\|\|` |
| `audit-D/report.md`, `audit-D2/report.md` | `verifying.adoc`, `memory.adoc` | `annotations.adoc` 31-128, 270-808, 2364 to end; ghost code read, not run |
| `reports/audit-L-report*.md` | lint rule for guarded leak rows | any Silicon proof; C++; `do`, nested loops, kept walks |

No audit combined the C++ library row with another row. Six Silicon bug reports (#1045, #1046, #1039, #1016, #656, #573;
shapes in `internal/pending/formalizations/research/04-viper-pipeline.md:128-132`) are **unassessed** (a safety
review stopped the reproduction; only #656, wands in postconditions, is shown outside what cerastes emits). Its differential run (781 programs, no mismatch) used a tree 244 commits older.

ready
