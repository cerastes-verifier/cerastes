# S17 Contracts that also run: an opt-in turns cerastes's contracts into C++26 contracts that an ordinary compiler checks at run time (one session): plan

Planned 2026-12-24 on `main` (`f0b325fa4b`). In the repository: `.claude/plans/s17-contracts-that-also-run.md`.

## Context

**Why.** Under an ordinary compiler every contract macro of `<cerastes.h>` expands to nothing. Peter Dimov's suggestion (the owner,
2026-12-24): C++26 has a standard place for contracts, so one annotated program can also check them while it runs. Reading standard
contracts in `cerastes verify` is another item (Part B, beside M6) and not part of this session.

**What a user gets.** `g++-16 -std=c++26 -fcontracts -DCERASTES_RUN_CONTRACTS=1 ...` stops the program at the line of a
broken precondition or check; `=2` adds postconditions. Without the define nothing changes, for any compiler.

**What cannot change.** `cerastes verify` reads the same declarations as before, so no verdict moves. No file in `src/` changes;
**a need to change `src/` is a stop** (§6).

**The owner's answers (2026-12-24, the planning's dialog):**
- **1300 Scope: two levels.** `1` runs preconditions and checks, `2` postconditions too.
- **1301 `old`, `forall`, ghost sequences: never a false stop.** A clause that comes out false after it reached a value that cannot be
  evaluated is not reported.
- **1302 Predicates: test for null.** False for a null pointer, else true ("not contradicted", never "holds").
- **1303 Full check: S17's own, on clang4,** when no other cerastes check runs there.

**Settled by the planner, for the owner's review** (none touches verification):
- **1304** The run-time forms are a second header, `include/cerastes_run.h`, which `cerastes.h` includes only under the opt-in. The
  text of `cerastes.h` stays as it is, inside an `#else`.
- **1305** A contract reached while another clause is being evaluated is not judged. Otherwise a pure function whose contract names itself
  never ends, and a recursive one costs quadratic time or worse.
- **1306** Nothing is judged in constant evaluation (`if consteval`): the "unknown" mark needs a thread-local variable.
- **1307** C++ with the opt-in and no `__cpp_contracts` is an `#error`; so is a value other than 1 or 2. In C the opt-in does nothing (C has
  no contracts, and one `-D` often covers a mixed project); the page says so.
- **1308** `cerastes::old` is `= delete("write cerastes_old(e)")` under the opt-in: as a function it would evaluate its argument at exit,
  where the object may be freed. `cerastes::forall` is not offered (`cerastes verify` rejects it too).
- **1309** Audits and advisor run on Opus (Fable's limit; no new verification semantics here). No Fable read is owed.
- **1310** The page is the documentation; no tutorial chapter (record 0049 item 4 is about verification concepts).

## What was measured (2026-12-24; g++ 16.0.1 of 2026-03-22; compiled from standard input; nothing was executed)

| Fact | Consequence |
|---|---|
| A by-value parameter named in a `post` must be `const` in every declaration, `p` in `*p` too | the two levels |
| 600 of 3,500 eligible positives with a prototype header, `-Wall -Wextra -Werror`: **573 build at level 1, 241 at level 2**; 332 of the 359 failures are the `const` rule | the numbers the sweeps are compared with |
| The rest at level 1: ghost names in a check (`steps` is not declared), `cerastes::forall`, few others | listed on the page, not built |
| **A lambda does not parse inside `pre` or `post`** | no try/catch and no second evaluation of a clause: hence rule 1301 |
| `old` as an "unknown" that counts as true: `old(x) > 0 ? A : B` and `r == (a && x == old(x))` stop correct programs | reproduced; the flag of §2 is needed |
| Mixed arms (`? *n == old(*n) - 1 : *n == 0`) need the unknown to convert to `bool`, and to `bool` only | with a wider conversion `len(old(p))` would run on a made-up value; now it does not compile |
| `operator==(const T&, unknown)` alone fails: C++20 tries the reversed form | define all three overloads of each operator |
| A `post` was not judged in constant evaluation, even a wrong one | `static_assert` proves nothing about postconditions: **run the programs** |
| A contract on a later declaration only: `declaration adds contracts to ...` | `<vlibc/stdlib.h>` does not build with the opt-in; bare `<stdlib.h>` does, and verifies the same |
| `-std=c++26` alone compiles contracts and does not link; `-fcontracts` is needed | the documented flags are both |
| `auto f(int) pre(...) -> int` and contracts on virtual functions are refused | listed on the page |
| A `const T&` or pointer-to-const parameter draws `-Wmaybe-uninitialized` for `owns(x)` with `x` unset | the atoms take a plain `void*` |
| 667 `verified` programs in C++20 mode have a `main` | the oracle of §3, Part C |

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S17, from Step 0 (.claude/plans/s17-contracts-that-also-run.md)`.
- **Worktree** `.claude/worktrees/s17`, branch `s17` (made by the planning). No submodules and no build yet: `git -C <worktree>
  submodule update --init --reference` against the main checkout's modules, then `scripts/bootstrap.sh --build-only`. Session directory
  `S = build/s17/s1`; kept reports in `internal/pending/s17/`.
- **M4.7 session 7 and S13 are live.** Nothing of their worktrees, branches, lanes, slices or containers is touched. No `cd` into another
  worktree: `git -C` and absolute paths. They edit `src/`, `scripts/lint_*.py`, `scripts/check.sh` (S13: the VIR minimums),
  `annotations.adoc` and `memory.adoc`: S17 stays out of the first two, and adds only its own lines to the others. If either
  reaches `main` before S17's full check, merge `main` first (never a rebase).
- **Machines.** This workstation is loaded (about 80 on 32 threads): at most 4 verifier runs, each through `memrun`
  (`internal/pending/m4.7/s5/tools/memrun`) with the slice name `cerastes-s17.slice`; g++ jobs at most 8. clang4: §5.
- **Read at start:** this plan; `internal/handoff.md` §1 and §4; record 0008 (all, 11 KB); record 0006 items 5 and 9;
  `doc/modules/ROOT/pages/ordinary-compilers.adoc`; `include/cerastes.h`.
- **Step 0, before any code** (the orchestrator, about ten small programs; results in `S/step0.md`):
  1. `docker pull gcc:16.1` here (else `gcc:16`; note the exact version). **The released 16.1 is the reference; the pre-release is what this
     machine finds** (clang4's container: look; its Ubuntu 26.04 should have the same package)**.** Every program below runs with both.
  2. The exact text and exit status of a violation (`pre`, `post`, `assert`), and the line it names for a macro used in a user's file.
  3. Whether a lambda parses in `pre`/`post` in 16.1. If it does, the design stays: it must work with both.
  4. The expansion of §2 at `-O0` and `-O2`, with `f(NULL)` on `cerastes_owns(*p)`: the null test must survive the optimizer.

## 1. Scope, with each form's consumer

| Built | Consumer |
|---|---|
| Level 1: `REQUIRES`, `PRE`, `CHECK`; level 2: `ENSURES`, `POST`, with and without a result name | the owner's row; answer 1300 |
| The atoms with the null test, `cerastes_strlen` computed, the unknown value, sequences (`cerastes_seq_*`, `cerastes::seq<T>`) as unknowns | answers 1301 and 1302; 124 test files name `cerastes::seq<T>`, and a call of an undefined member is a link error |
| `scripts/run_contracts.py`: tests that run, and the sweep | acceptance (§6); M4.8 and S10 can run the sweep again |
| The page section and three examples | invariant 8 |

**Not built** (each a compile error that names the line; the way out is to compile that file without the define, or to
write the attribute under `#ifdef __CERASTES__` as the page already shows): contracts on virtual functions; before a trailing return
type; only on a later declaration; a non-`const` parameter in a postcondition; ghost names in a clause; `cerastes_old` as a function
argument, before `->` or `.`; `&x` of a local passed to a predicate that takes a pointer to non-`const`. Nothing runs for
invariants, `decreases`, `fold`, `unfold`, ghost code. Real entry values for `old`: M8. vlibc's headers under the opt-in: the next vlibc session.

## 2. The design (record 0008, "Amended by S17", filed as Commit R before code; pointers in 0006 items 5 and 9 and 0016)

**`include/cerastes.h`:** after the attribute detection and the fail-closed guard, one branch:

```cpp
#if defined(CERASTES_RUN_CONTRACTS) && defined(__cplusplus) && !defined(CERASTES_ATTRIBUTES_) && !defined(__CERASTES__)
#  include "cerastes_run.h"
#else
// today's text, unchanged
#endif
```

**The opt-in cannot reach the verifier,** twice over: the branch is closed under the front end, and every `CERASTES_*` define is already
refused, in the source (`is_protected_macro_name`, `src/backend/annotation_checks.cpp`) and as `-D` (`is_cerastes_name`,
`src/driver/edg_args.cpp`). So the define belongs on the ordinary compiler's command line only; the page says so, and both refusals get a pin.

**`include/cerastes_run.h`** includes nothing, has the licence header, and refuses direct inclusion (no `CERASTES_H`), `__CERASTES__`, a
missing `__cpp_contracts` and a level other than 1 or 2, each by `#error`. Its parts, in `cerastes::detail_`:

1. **A clause:** `pre(cerastes::detail_::nested_() || cerastes::detail_::clause_{}(static_cast<bool>(E)))`, the same for `post` and
   `contract_assert`.
   - `nested_()` is true in constant evaluation and while this thread is evaluating a clause; `E` is then not evaluated.
   - `clause_` sets that state and clears `touched_` in its constructor (which runs before the argument) and resets the state in its destructor,
     so a predicate that throws leaves nothing behind. `operator()(bool b)` returns `b || touched_`.
   - Both flags are `inline constinit thread_local bool`.
2. **`CERASTES_ENSURES(p)` and `(r, p)`** are told apart by `__VA_OPT__`, as the prototype did. A clause with a bare comma (`f<a, b>(x)`) needs
   parentheses and fails to compile without them.
3. **`unknown_<T, Ghost>`:** `cerastes_old(e)` and `cerastes_old_value(e)` are `unknown_<__typeof__(e), ...>{}`; `e` is never evaluated.
   - Every arithmetic, bitwise, comparison and shift operator, and `!`, `-`, `~`, `*`, `[]`, gives an unknown; three overloads per
     binary operator.
   - Conversion to `bool` (a template constrained to exactly `bool`) sets `touched_` and gives true. No other conversion, except that
     `Ghost` unknowns (sequences, their length and elements) convert to `T`, set `touched_` and give a zero value.
4. **Atoms.** `cerastes_owns(x)` and `cerastes_reads(x)` are macros over the address of the place (`__builtin_addressof`, passed as `void*`), so
   nothing is loaded. `cerastes_live`, `_owns_block`, `_owns_range`, `_reads_range`, `_string`, `_owns_string`, `_zeroed` and
   `_owns_vlibc_block` test their pointer. No atom may stand under `!` in a program that verifies (record 0037), so "true" never makes a
   correct clause false. `cerastes::owns(place)` and `cerastes::reads(place)` take a reference and answer true.
5. **`cerastes_forall(f, ...)`** sets `touched_` and gives true, without calling `f`. `cerastes_strlen(s)` counts to the terminator.
6. **Sequences:** the operations that build one set `touched_` and give a null value of the sequence type; `cerastes_seq_len` and `_at` are `Ghost` unknowns; the
   members of `cerastes::seq<T>` do the same.
7. Everything else (`INVARIANT`, `DECREASES`, `FOLD`, `UNFOLD`, `GHOST`, `LEMMA`, the markers, `PREDICATE`, `PURE`, `cerastes_unfolding`)
   is what an ordinary compiler gets today.

**What the record states plainly.**
- *Never a false stop* means: for a program that `cerastes verify` accepts, no clause stops it. *Known remainder:* arithmetic on a ghost value
  handed to a pure function that divides by it. If the sweep or the audit finds another, it is fixed or listed.
- *What is lost:* in `*p == cerastes_old(*p) + 1 && r > 0` a wrong `r` is not reported. Put it first, or in a clause of its own.
- *A guard of item 4 goes:* with the opt-in, a specification function called from ordinary code links and answers. Only `cerastes verify`
  still refuses it.
- *One setting for a whole program:* an `inline` function compiled both ways breaks C++'s one-definition rule.

## 3. The session

**Commit R** (orchestrator): the record text above, after the advisor's read.

**Part A, the headers** (edg-backend): `include/cerastes_run.h`, the branch in `include/cerastes.h`; `scripts/format.sh` and
`object_identity.py` (`DEFAULT_ALLOW_UNCOVERED`) learn the new file. Clean under `-Wall -Wextra -Werror` at `-O0` and `-O2` with both compilers.

**Part B, tests that run** (test-mutator), beside Part A from §2's text:
- `scripts/run_contracts.py` reads lines in a test's header, beside the usual `// expect:` lines, which `run_tests.py` keeps checking:
  ```
  // run-contracts: ok                       (both levels; `1 ok` or `2 ok` for one)
  // run-contracts: 2 stops post @ L14       (the kind and the line of the violation, and no other output)
  // run-contracts: 2 refused must be const  (does not compile, with this text)
  ```
  It takes the compiler from `build/env.sh` or `--cxx`, builds at `-O0` and `-O2`, runs in a temporary directory with a time limit. **Canary first:**
  one program that must stop and one that must not; if either is wrong, every result fails. On Linux with GCC 16 or later the lane must work;
  an older GCC, or none, prints one note. On macOS the canary decides (Homebrew's GCC was not tried).
- `--sweep [dir ...] --level N`: every `verified` test with a `main` in C++20 mode, built with and without the opt-in; same exit status and
  output required; the ones that do not build are counted by their first error.
- `scripts/test_run_contracts.py`: the parser, the canary, and that **every macro and function `cerastes.h` offers also exists in
  `cerastes_run.h`** (a later addition cannot be forgotten), with a twin that removes one.
- `check.sh`: a stage `run-time contracts` after `walker oracle`; `STAGES` of `check_parts.py`: `static`. `tests/README.md`: the grammar.
- `tests/run_contracts/`, each program a small `main`, each correct one (`expect: verified`, `native-ok`) with a wrong twin that stops:
  - value contracts with and without a result name; `f(NULL)` on each atom, C and C++ spelling; `n == 0 || owns_range(p, n)` with `(NULL, 0)`;
  - a list predicate that walks a list; a getter; a pure function with its own contract, and one whose contract names itself (must end);
  - `old`: plain; as a `?:` condition with either arm true; in a negated `&&`; in `r == (a && ...)`; of a member of a freed block; a false conjunct
    before it (stops) and after it (does not: the documented loss);
  - `forall`, `!forall` in a pure function's `ensures`; `cerastes_strlen`; both spellings of a sequence;
  - an uninitialized local under `owns`; a `constexpr` function used in a constant expression; a predicate that throws, then a second call;
  - refused: a non-`const` parameter at level 2 (and `ok` at level 1), a trailing return type, a virtual function, a contract on the later
    declaration only, `cerastes::old`, level 3, `-std=c++20`.
- Two pins under `tests/annotations/negative/`: the define in the source, and `#include <cerastes_run.h>` directly.

**Part C, evidence** (il-analyst), after Part A's first version:
1. **The proof that nothing else changed.** For a file that holds only the `#include`, `-E -P` and `-E -dM` before and after are identical: clang, g++ 16 and
   g++ 15, C23 and C++20, and the cerastes front end's preprocessor. Then the Viper: §5, run 3.
2. **The sweeps,** both levels, both compilers. **A verified program that is stopped is either a mistake of the header or a wrong verification.** The first is
   fixed; the second goes to the owner at once (§6). Report the numbers for the page and the record.
3. For interest, no gate: how many `error` twins with a `main` stop at run time.

**Audit** (soundness-auditor, `model: opus`): one round on the snapshot of A and B, before Commit 1. It attacks: a correct program that stops,
crashes, hangs or prints something else; a way for the opt-in to reach `cerastes verify`; an operator or conversion that lets an unknown
escape without the flag; a result of the lane that proves nothing. Then one re-read of the fixes.

**Commit 1:** headers, script, tests, stage. **Split point.**

**Part D, the page** (orchestrator; examples by the test-mutator): in `ordinary-compilers.adoc` a section "Contracts that also run": the command; the two
levels; what each macro and each predicate becomes (two tables); the lost conjunct with its example; what does not build and the way out; the
cost; one setting per program; a run that does not stop proves nothing. Corrected there: "Specification functions are declared, not defined", "It
includes no other header", "The header has no `#error` of its own". One pointer in `annotations.adoc`, one line in the developer guide's testing page. Examples in
`doc/modules/ROOT/examples/ordinary-compilers/`: `run_contracts.cpp`, `run_contracts_stop.cpp`, `run_contracts_order.cpp`. **Every message the page quotes is
copied from a run.** Commit 2. **Split point.** Then §5's box runs and the close.

## 4. Ensemble

| Agent | Files | Work |
|---|---|---|
| orchestrator (Opus, `xhigh`) | records, `doc/` pages, `CLAUDE.md` (one command line), status, handoff, commits | Step 0, Commit R, Part D, the close |
| edg-backend (Sonnet) | `include/`, `scripts/format.sh`, `scripts/object_identity.py` | Part A and its fixes |
| test-mutator (Sonnet) | `scripts/run_contracts.py`, its self-test, `check.sh`, `check_parts.py`, `tests/`, doc examples | Part B |
| il-analyst (Sonnet) | nothing in the tree; `S/` and `internal/pending/s17/` | Part C, on frozen copies of the headers |
| soundness-auditor (`model: opus`) | reads only | the audit and one re-read |
| advisor (`model: opus`) | reads only | two calls: the record before Commit R; the evidence before the close |

Nobody else is added. Reports: `S/<role>-report-<n>.md`. The orchestrator alone calls the advisor.

## 5. Test budget (all of it)

1. Here, repeatedly while developing: `scripts/run_contracts.py`, its self-test; no Silicon.
2. Here, at most 4 at once: `run_tests.py` on `tests/run_contracts`, the two pins and the page's examples.
3. clang4, in the session's own container (`docker run --init --memory`, the recipe `internal/pending/m4.6/s11/briefings/full-check.md`, lane
   `~/cerastes-s17`): `scripts/regen_vpr.py --out` with the base's headers and with S17's, by the same binaries;
   `scripts/vprdiff.py` must show **every file identical**.
4. The sweeps: here, 8 jobs, both levels, both compilers.
5. **The full check, once,** after the last code change, in that lane: `CERASTES_LONG=1 scripts/check.sh`, 24 jobs (no cap from 21:00 to 05:00 UTC).
   First `uptime`, `free -g`, `docker ps`: if M4.7's or S13's check is running there, wait. Name the commit it ran on. A single Silicon time limit
   under load is run alone before anything else is concluded.

## 6. Questions, stop rules, acceptance

- **Questions** from 1311: the advisor first; one that blocks goes to the owner by the handoff's §4 (push, text, 15-minute timer; never the dialog).
- **Stops:** a change to `src/` or to an existing `expect:` line; a verified program that breaks its own contract because the verifier is wrong (keep the
  program, tell the owner at once, give it a home, do not fix it here); any `.vpr` that differs in run 3; 16.1 and the pre-release so
  different that one header cannot serve both.
- **Not a stop:** a form that does not build. It is listed.

**Acceptance.**
1. Without the define: identical preprocessed text (Part C 1) and identical Viper (run 3).
2. `tests/run_contracts` green with g++ 16.1 and with this machine's g++ 16, at `-O0` and `-O2`.
3. Sweep: no verified program is stopped or behaves differently, at either level; at level 1 about 95% build (573 of 600 with the prototype); every
   refusal falls under a cause the page lists.
4. The audit has no open blocking item; the page's messages are copied from runs.
5. The full check is green on the commit that is handed over.

**Close:** the status entry, the handoff, `plan.md`'s Done row, `internal/questions.md` (1304 to 1310 and later), `internal/notes/standard-contracts.md` (Part B
keeps what it needs), the cleanup on both machines (the container and lane on clang4, the `gcc:16.1` image here, the slice). The owner merges and pushes.

## 7. What the planning session leaves (after approval; documents only; one commit on `main`; nothing pushed)

1. This plan as `.claude/plans/s17-contracts-that-also-run.md`; the branch `s17` and its worktree from that commit.
2. **`plan.md` back under 45 KB** (it was 45,900 bytes): row 12 says "planned" and names the plan; the finished rows 4 (S11) and 10 (S16) and M4.6's
   scope row shrink to "done", record and plan, their text moved verbatim to `internal/notes/done.md`. Rows 2 and 6 and their
   neighbours (row 1 among them) stay untouched: M4.7 and S13 edit them, and a change on the next line is a merge conflict.
3. `internal/notes/standard-contracts.md`: Part A becomes a pointer to this plan; the measurements above are added, since Part B needs them.
4. `internal/handoff.md`: the start command in §2 and one line in §3, no rewrite (M4.7's close rewrites it).
5. `internal/questions.md`: "The planning of S17", 1300 to 1310. `internal/status.md`: the planning's entry. `internal/notes/README.md`: the row's wording.
