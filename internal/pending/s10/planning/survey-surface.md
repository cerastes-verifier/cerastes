# S10 survey: the verdict path, the trusted base, tools and gaps

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s10`; F = `/home/matt/Documents/cerastes/formalizations`; P = `W/internal/pending`.

**State [read]**
- W is at `7faf9ae71b`, the same commit as worktree m4.8. The handoff names `16b59a7724` as the commit to evaluate; the two commits after it say "documents only".
- **W has no `build/` and no binary.** Build it with `scripts/bootstrap.sh --build-only`. `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/cerastes` (Dec 31 03:40) exists; I did not check its stamp.

## 1. The verdict path

"verified" needs all of these [read]:

| Gate | Where |
|---|---|
| Silicon's output is one banner, one success line, no stray line, no error entry, exit status 0 | `W/src/driver/silicon_output.cpp:266-284` |
| No mapped failure, no user error, no fault hook | `W/src/driver/pipeline.cpp:85-110`; line printed 111-116 |
| Front end returned 0, back end ran, program encoded, at least one function | `W/src/driver/verify_main.cpp:990-1026` |
| All readings and pragma gates passed | `verify_main.cpp:1028-1298` |

**Exit codes** (usage text, `verify_main.cpp:90`) [read]
- 0 is verified, and also `--help`/`--version`. 1 is verification errors. 2 is program or option refused, or nothing to verify. 3 is tool failure, internal inconsistency, interrupt or fault hook.
- A crash may also end in 139 with no message (Audit D, B6: 500-member structure). The crash handler has no alternate stack (`verify_main.cpp:495-505`).

**Silicon's command** (`W/src/driver/silicon.cpp:73-95`) [read]
- `java -Xss256m -jar silicon.jar --z3Exe z3 --numberOfErrorsToReport 0 --numberOfParallelVerifiers <1..16> [--exhaleMode=2] program.vpr`
- `--exhaleMode=2` is added exactly when the text declares a predicate.
- No `-Xmx` and no Silicon or SMT timeout. The only limit is the driver's wall clock (`--timeout`, default 300 s), which kills the process group.
- Clean environment (185-186), private 0700 directory. Tool paths are compiled in and checked only with `access()` (`verify_main.cpp:823-831`), not by hash.

| Event | Result | Where [read] |
|---|---|---|
| Timeout, signal, cannot start | 3 | `pipeline.cpp:55-69` |
| Unknown message or reason; SMT timeout | 3 | `W/src/driver/report.cpp:220-229` |
| No position or another file; no map row; ambiguous rows | 3 | `report.cpp:230-234, 253-258, 277-281` |
| Reason other than the one the row checks | 3 | `report.cpp:319-334` |
| Warning, stack trace, second verdict | 3 | `silicon_output.cpp:253-277` |
| Axiomatisation warning on a `pf_` function, before the verdict | **ignored** | `silicon_output.cpp:207, 231` |
| Exit 0 without the success line | 3 | `silicon_output.cpp:267-270` |
| Malformed map | 3 | `report.cpp:151-192` |
| `internal` row fails beside a user error of the same function | 1 with a note, never 0 | `report.cpp:345-362` |

I found no path from a tool failure, unknown message or missing file to "verified" [inferred from the code above]. Exit 0 without a proof exists only as in Surprises 1 and 2.

**Options that change what is proved** (parser `verify_main.cpp:251-434`) [read]

| Option | Effect |
|---|---|
| `--std=c23\|c++20` (281) | language; default by extension, `.c` is c23, else c++20 (420-423) |
| `-I` (352) | user directories; a program read differently in the build's order is refused (1158) |
| `-D` (383) | reserved and cerastes names refused (`W/src/driver/edg_args.cpp`, `macro_refusal`); `-DNDEBUG` allowed; `-U` refused |
| `--stdlib=` (292), `--compiler=` (296) | which C++ library is read; the second **runs the named program** (230-248) |
| `--strict-init` (313), `--strict-owner` (317) | extra refusals only (`W/src/backend/encode.cpp:44595-44609`) |
| `--timeout`, `--keep-vpr` | never the proof |
| `--cerastes_verify_selftest=<hook>` (332-351) | **any user can pass it**; closed list 158-181; fault hooks end in 3 |

Four hooks may still end in "verified", and the line names them: `library_fixture`, `vlibc_source_fixture`, `system_fixture`, `include_evidence` (1300-1321).

## 2. The trusted base

**(a) `inhale-ok`** [read]: one class, one site.

| Reason | Sites | Assumes |
|---|---|---|
| "the least share over a range (record 0081 item 1)" | 1: `W/src/viper/emit.cpp:551-552` | a fresh amount equals the smallest permission over a non-empty range, attained at a witness |

The real assumptions are the bodiless methods. Each is tagged `cerastes:trusted-contract` (`emit.cpp:761`) and has `decreases _` (termination assumed, 802-805) [read].

| Family | Sites in `W/src/vir/lower.cpp` | Assumes |
|---|---|---|
| `alloc_<t>`, `alloc_<struct>` | 1361, 2118 | fresh block, uninitialized, full permission |
| `alloc_arr_*` | 1466, 1610, 1715, 2055 | the same for arrays, plus length facts |
| `zero_arr_*` | 1498, 1631, 1748, 2071 | every element zero and initialized |
| `copy_arr_*` | 2018 | element copy between two distinct blocks |
| `program_start` | 2269 | initial globals, literals, const shares, argv |
| C function without a body | 43713; reasons `encode.cpp:12327-12335` | the contract: vlibc, another unit, or a system file |
| Function-pointer externals | `encode.cpp:43514` | unconverted targets satisfy the type's contract |
| Typed heap views | `encode.cpp:50916` | malloc/calloc/free of one type |

The freeze methods `fz_*` have bodies (1826, 1935) and are proved.

**(b) Prelude** [read]: `W/src/viper/prelude.cpp`
- Memory model and `domain Block`, 188-251. **Four axioms**, lines 217-223, records 0033 to 0036; domain record 0028.
- Uninterpreted, no axiom: `ARGV_LIVE` (0075), `rank` (0088), globals, literals.
- Arithmetic and bit functions, 16-186 and 314-438; sequences 253-298; `str_fz` 300-312. All have bodies; their postconditions are proved.
- Axiom-free ghost domains per `__wf` method: `emit.cpp:738-757` (0061).
- The lane has Lean models at `fceea164a0`: the axioms and the alloc, zero, copy, start and heap families are satisfiable (`F/docs/mf-t1.md`), and so is the inhale (`F/docs/mf-t3.md`). Neither covers the link from encoder to model.

**(c) Trusted contracts** [read]: the submodule is checked out in W (`8034236e`). List: `W/tests/vlibc/trusted_contracts.txt`, 36 entries.

| Header | Entries |
|---|---|
| `stdlib.h` | 15 (9 standard, 6 `vlibc_` twins) |
| `string.h` | 21 (8 standard, 8 twins, 5 pure helpers that are verified) |

- `W/include/cerastes.h` declares 16 C specification functions plus the `cerastes_seq_*` operations. They are declared, never defined, and get their meaning from the encoder.
- There are no trusted lemmas: a lemma without a body is refused (`lower.cpp:43461`). I found no `real.h` in vlibc.

**(d) The lint**: `W/scripts/lint_viper.py`, about 135 `lint_`/`check_` functions. Families (my grouping of its header, 5-330, and function names) [read]:

| Family | Rule |
|---|---|
| Assumptions | `inhale` only as the least statement; tagged bodiless methods; four exact axioms |
| Position map | every check line has a row |
| Termination, jumps | `decreases` everywhere; no backward goto; no jump into a block |
| Flags | set only right after a write |
| Amounts | bounded `Perm` formals; snapshots; lends; no stray `wildcard` |
| Token, leaks, owners | `tok` positions; `forperm` rows |
| Quantified rows, lengths | fixed row shapes; counts tied to allocations |
| Predicates, walks, lists | fold, wand and loop row shapes |
| Pure functions, `__wf`, ghosts | admitted facts and shapes |
| Const, literals, argv | reduced shares |
| Function pointers | dispatcher, externals, cells |
| Tokens | allow-list of Viper tokens |

`check.sh` runs it at 246 and 276 under `set -e`, so a failure stops the check. **It never runs on a user's program** (`W/internal/decisions/0081-least-share-over-a-range.md:35`).

**(e) `f__wf`** [read `W/internal/encoding.md:403-405, 444-448`; `W/internal/notes/standing.md:99-101`]
- Each function with a contract gets a second method that checks the contract itself.
- It has no heap: each read of memory becomes a ghost formal (`hv_..`, `hvq_..`).
- It asserts that every read is owned, clause by clause, under the earlier clauses.
- It assumes facts: aliasing values are equal, a `reads` value is unchanged, two `owns` in one list differ.
- Those facts were tested by looking for counterexamples, not proved. A false one would accept an ill-formed contract. The lane lists the proof as unit T5 (`W/internal/notes/formalizations.md:100`).

## 3. Tools

About 10 s a verifier run on small pointer programs (52 runs in 512 s, record 0088); string programs 35 to 85 s; the limit is 300 s [read].

| Task | Command | Notes |
|---|---|---|
| Verify | `<build>/cerastes verify f.c --std=c23` (or `c++20`) | `// mode:` and `// verify-options:` are read by the harness only |
| Keep Viper | add `--keep-vpr=/abs/f.vpr` | writes `.vpr.map` too; without a path it writes `<stem>.vpr` in the current directory |
| No Silicon | also add `--cerastes_verify_selftest=silicon_timeout` | expect status 3 and "did not finish within 0 seconds" |
| Lint own Viper | `CERASTES_JOBS=1 python3 W/scripts/lint_viper.py f.vpr` | needs the `.map` beside it |
| Many tests | `python3 W/scripts/regen_vpr.py --out <new dir> -j N --only <paths>` | only files with `expect:` headers; whole tree about a minute (`process.md:172`) |
| Contracts that run | `python3 W/scripts/run_contracts.py --sweep --level 1 [dir]` | see below; minutes |
| `mutate.py` | `python3 W/scripts/mutate.py <dir>` | mutates C of verified tests |
| `viper_mutate.py` | `--vpr-dir <dir> <tests>` | drops or weakens Viper rows |
| `rejections.py` | `<out-file> [--base <file>] [--bin-dir <dir>]` | records and diffs what each rejection test reports |
| `memrun` | `P/m4.7/s5/tools/memrun <cmd>` | 34 GB a session, 12 GB a run; `P/m4.8/tools/memrun` is 12/9. Rename the slice |
| `stopours.sh` | `<pid>`, `--match <text>`, `-n` | `P/cxx-library/s3/tools/` finds its own worktree; the `s15/s6` copy has the s15 path hard-coded |
| `watchdog.sh` | `P/m4.6/s3/watchdog.sh <seconds>` | kills orphaned z3/java of **any** cerastes tree; below 2 GiB of memory and swap it kills the largest Silicon |

**The sweep** [read `run_contracts.py`]
- Takes `verified` tests with a `main` that run in C++20 mode.
- Builds each with g++ 16, `-std=c++26 -fcontracts -Wall -Wextra -Werror`, at O0 and O2, with and without `CERASTES_RUN_CONTRACTS=<level>`, and compares the runs.
- **Sanitizers are off.** `--flags='-fsanitize=address,undefined'` adds them to both builds, but a report that appears alike in both counts as `same` (543-562). It is no oracle for undefined behaviour unless you read `--report`.

**Whole-tree proof tools**, `P/m4.8/s3/tools/`

| Tool | Does |
|---|---|
| `side.sh`, `sides.sh` | build and regenerate each side |
| `cmpall.py` | each joined file equals its owner's |
| `classify.py`, `meet.py` | sort and count the residue |
| `counts.py` | no proof row lost |
| `guarded_order.py` | one guarded shape of 0088 |
| `astcheck.py`, `doccounts.py` | scripts and documents joined |
| `inv/` | five inverse tools |

They name `worktrees/m4.8` in their paths. `astcheck.py` and `doccounts.py` load a `lines.py` that is not saved there.

**Sanitizer scripts** [read]
- No script in `W/scripts` does it.
- Nearest in the tree: `P/m4.8/s3/mutate/programs/exec.py` (gcc ASan+UBSan, clang MSan and integer variants). It is written for mutants and needs its own `load` module.
- Nearest complete one: `F/experiments/mf-oracle/oracle.py` (`discover`, `sweep`, `resume`, `report`; `--case <test path>`). It is tied to a manifest of tests at `fceea164a0`.

## 4. Outside corpora and oracles

- **(a) Safe C: no local clone.** I searched directory names under `/home/matt/Documents` to depth 7. `W/internal/notes/references.md:372-409`: read at `d63276dbc`; 605 files; 477 free of threads, atomics, floats and unions; 406 use its annotations; 254 call variadics; some are correct controls.
- **(b) CH2O: present.** `F/build/dependencies/ch2o` at `1afb3f6`: tests 24 defined, 26 undefined, 270 undefined-ellison. Also 25 small ports in `P/m4.8/s1/ch2o/`, with outcomes in `W/internal/differential.md`.
- **(c) F0: no result.** All six Silicon reports are "Blocked": an automated safety review stopped the reproduction (`F/docs/silicon-assessment.md`, Dec 27). Only #656 (wands in postconditions) is shown to be outside what cerastes emits.
- **(c) F1: done, Dec 27**
  - `F/docs/mf-session3.md`, `mf-session5-oracle.md`: 781 programs (714 C, 67 C++), 7,609 route outcomes, 1,558 comparisons all matching, no sanitizer finding, no interpreter verdict of undefined behaviour in a program.
  - `F/docs/f1-driver-expansion.md`: 72 generated-driver inputs over 18 files, all passed.
  - Limits: baseline `fceea164a0` is 244 commits behind W; 2,627 verified files without `main` are outside; 272 programs met a tool limit.
- Plan: `F/.codex/plans/mf-f1-oracle.md`; `cerastes/.codex/plans` does not exist. Later lane sessions (C08 to C25) are proofs; its handoff reports no wrong verification.
- `W/internal/cerastes_bugs/` still holds only its README ("none yet").

## 5. What no audit reached

| Source | Not covered |
|---|---|
| `W/internal/notes/s10.md`, last section | where two rows meet: predicates and list walks in loops; function-pointer calls in such loops; ghost statements and lemmas; `--strict-*`; long tier; capped string results; C++ library with any other row |
| s10.md, 2211 | the freeze's exit row states element 0 only: a freeze of N-1 elements is seen by the lowering and the lint, not Silicon |
| s10.md, S23 | dead pointers in annotations; `!(p <= q)` on two nulls (known, unsound for annotations) |
| s10.md, C++ library | reserved names a program defines before a system header (known, unsound) |
| 0085 "Not built", l. 42 | heap places' values; matrix member through a pointer; `*p` against a local's store. No "audits did not reach" section |
| 0086 "Not built", 98-113; l. 124 | three keeping calls; conditional arguments that read memory; structures of 450 cells crash. **Audits: C++20 by sample, `--exhaleMode=2` not run**, Part C without mutation |
| 0087 "Not built", 265-276 | F3, F4; closures for borrowed structures; replaced middle owners. No audit section |
| 0088, no such heading; 2b-2f and "As built" (to 197) | nested members undecided; neither lint nor inverse tool sees one meaning of `<` written for the other; a guard that reads memory after a store |

| Audit (`P/m4.8/s3/`) | Covered | Says it did not |
|---|---|---|
| J `audit-J/report.md` | 343 programs on the joined tree; none wrong verifies | the s10.md list above; commits after `442d031b66`; five programs hit limits |
| Q `reports/audit-Q-report.md` | the new `forall` positions, 1,606 programs | C++ through Silicon; one-parameter predicate body with a quantifier under `\|\|` |
| D `audit-D/report.md` | verifying.adoc, half of memory.adoc | rest of memory and annotations pages |
| D2 `audit-D2/report.md` | rest of memory.adoc | annotations.adoc 31-128, 270-808, 2364 to end; ghost code read, not run |
| L `reports/audit-L-report*.md` | lint rule for guarded leak rows | any Silicon proof; C++; `do` and nested loops; kept walks |

**Attack areas, my order [inferred]**
1. Predicates (hence `--exhaleMode=2`) with S19's lends and S21's loop owners.
2. Callbacks inside loops that carry permissions.
3. Ghost code beside owners.
4. `f__wf`'s assumed facts.
5. Partial freezes of const arrays.
6. The six Silicon reports: pure postconditions, wildcard getters, kept walks.
7. C++20-only sequencing.
8. Verified files without `main`.

Open gaps already on record (do not rediscover): `W/internal/handoff.md`, section 5; `verifying.adoc:1825, 2013, 2056, 2089, 2343`; `annotations.adoc:441, 1701`; `memory.adoc:1869`.

## 6. The mutation lists (`P/m4.8/mutation/`)

| File | Bytes | Content |
|---|---|---|
| `README` | 3,822 | method, what was not measured |
| `summary.txt` | 1,317 | counts |
| `units.tsv` | 250,612 | one row a unit |
| `open.txt.xz` | 33,428 | open units with an example and the tests that expect the message |
| `forms.tsv` | 98,287 | forms without a kill inside killed units |
| `results.jsonl.xz` | 2,677,076 | raw phase 1 |
| `owed-s2/` | six files | unsorted groups of session 2's tests |

**There is a category column**: `units.tsv` has `state, origin, class, category, message, killed, survived, ...`. Filter `state == open`, then by `category`. Origins are lines of `lower.cpp` at `6a648313a2`, not of W.

Open units by category (`summary.txt`; my recount of `units.tsv` agrees):

| Category | Open |
|---|---|
| permission | 695 |
| function-type:permission | 182 |
| exhale | 41 |
| uninitialized | 38 |
| lifetime | 31 |
| leak | 27 |
| precondition | 24 |
| out-of-bounds | 23 |
| overflow | 17 |
| null-dereference | 12 |

- 1,157 of 1,754 are open. An open unit means no test notices, not that a wrong program verifies.
- `W/internal/notes/s22.md` says where nothing of Silicon's own stands behind the check: null tests of formed addresses, `unsequenced`, leak rows, overflow, liveness amounts, unread flags. **Start there** [inferred].

## Surprises

1. **Exit 0 without a proof:** `--help`, `-h` or `--version` anywhere after `verify` returns 0 before anything is read (`verify_main.cpp:271-280, 818-821`). No "verified" line, but a script that reads only the status is fooled.
2. **User-passable fixtures** reach a real "verified" with extra trust (`verify_main.cpp:332-351, 629-687`). The line names them.
3. **The lint guards only the project's tests.** An encoder fault that only the lint sees prints "verified" for a user. The evaluator should lint every kept `.vpr`.
4. **Unchecked `addchdir`** (`silicon.cpp:147-163`): the result is ignored and Silicon gets the relative name `program.vpr`. If that call failed, Silicon would read a `program.vpr` in the caller's directory, and `--keep-vpr` on `program.c` writes exactly that name. Very unlikely; noted in standing.md.
5. **One Silicon warning is skipped** before a verdict (`silicon_output.cpp:207, 231`): an unresolved expression becomes an arbitrary value. Probably safe [inferred].
6. **The success line omits `-D`, `-I` and the strict flags** (`pipeline.cpp:111-115`): a proof with `-DNDEBUG`, where asserts vanish, reads like one without.
7. **Unread text under "verified"** (handoff section 5): bodies of pure functions nobody applies, including their `CERASTES_CHECK`, and ill-formed contracts nothing uses.
8. **Self-contradicting contracts without a body** make everything after the call verify (handoff section 5). I found no warning for unsatisfiable `requires` on the user pages [inferred from a search].
9. **The source is read several times in a run** (front end plus readings); a file rewritten meanwhile is a recorded gap (handoff section 5).
10. **A position-map row without a file is accepted** (`W/src/viper/posmap.cpp:26`): a wrong place in the message, not a wrong verdict.
