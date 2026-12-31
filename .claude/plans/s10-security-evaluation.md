# S10 Security evaluation, with S23 Live pointers in annotations: plan

Planned 2026-12-31 on `s10` = `m4.8` = `7faf9ae71b` (last code commit `16b59a7724`: the joined tree whose full check
runs). Two rows and three kinds of session. **Each orchestrator reads the Context, §1, §2, its own section (§3, §4 or
§5), §6 and §7**; another row's section only where §2 sends it. The file is 53 KB, over the protocol's 40, because
it holds two rows and a record's rule text; no orchestrator reads more than 34 KB of it. In the repository it is
`.claude/plans/s10-security-evaluation.md` (§8).

## Context

**Why.** M4's acceptance asks for a security evaluation of the whole tool by a Claude Mythos 5.2 agent, pointers and
memory first, and for its fixes; M4 closes with them (`plan.md`, M4, "Acceptance"). Nothing about it was designed.
Beside it stands the one gap that is known and not fail-closed: an annotation may use a pointer whose object has
ended, or order two null pointers, and the false statement is proved (the owner's 2235 (b), 2354 (a): the row S23).
**A user gets:** a tool that was attacked area by area on a frozen commit, with every wrong verification found filed,
fixed and pinned by a test; and annotations that ask for a live pointer as code does.

**The owner's answers at this planning** (the question dialog, 2026-12-31):
- **2400** This plan covers S10 and S23. S24 and S22 keep plannings of their own.
- **2401** Mythos: six areas, one fresh instance each, and two in reserve, **only in S10's first session**. Regular
  agents prepare its tools, confirm each finding and make every fix.
- **2402** Probes during the planning: yes, one verifier run at a time. **2403** Cleanup: the protocol's, and the
  notes this plan supersedes (§8).
- **2404** An ordering with a null pointer: **neither may be null** wherever the tool decides an ordering's value.
- **2405** The stop-gap refusals of record 0086 item 8 are **lifted, as S23's last part**.
- **2406** S23 runs **at once, in a worktree of its own**, beside the evaluation.
- **2407** (not fail-closed, stated) **Exactly one tie is exempt:** `X == cerastes_old(X)` with the same place on both
  sides. Every other use of `cerastes_old` over a pointer is asked.
- **2408** The `ensures` of a function **without a body** must show its own evidence: fail closed (§5.1 item 3f).

**Settled by the planner, for the owner's review** (each is the stricter reading or has no soundness content):
- **2409** An ordering is a use like any other, so S23 asks for live operands there: 2235 (b) over 2344 (a), which a
  session had settled for review; no test pins 2344's form.
- **2410** A pointer that an annotation reads from memory (`n->next != NULL`) is used as a named one is (probe b3).
- **2411** Pointer values read under a quantifier's binder get one quantified row (spiked); if it cannot be built: a stop.
- **2412** S10's fixes follow this plan's protocol (§4), without a planning of their own; a finding that needs a
  change of rule text is the owner's question first.
- **2413** Outside programs for the evaluation: CH2O's 296 undefined programs, which are on disk, and at most 60 ports
  from Safe C's 605, from a fresh shallow clone. No other corpus.
- **2414** A new row is reported where today's row for the same clause is: at the `return` or the call, with a note
  at the clause (§5.1 item 2).
- **2415** At a call a callee's own parameters get nothing new: the argument's row stands, and so does its deliberate
  absence for a callee that deallocates (a second `free` stays `invalid-free`).

**Sizes** (`plan.md` had "1, and one for its fixes" and "not sized"): S10: 1 session for the evaluation, 1 (2) for the
fixes. **S23: 3 (4)**: about 15 functions of the lowering, the lint, 25 to 45 new test pairs, and a comparison of the
whole tree for each of five parts, each of which may wait for the owner's word on tests. Each status entry states
sessions used against these.

**What the planning measured** (probes on m4.8's binary of 2026-12-31, mode c23, with their Viper and a table:
`internal/pending/s23/planning/probes/`; two surveys and two cold reads: `internal/pending/s23/planning/`,
`internal/pending/s10/planning/`. [checked] = read or run by the planner, [survey], [cold read] = an agent's reading):
- Code and a `check` draw one row for a pointer use, `assert (p != null) ==> perm(lvloc(block_of(p)).lv) > none`
  (`ptr_use`, `lower.cpp` 8759), which returns at once when `cmode_ != CMode::None` [checked]. So `p != NULL` with a
  dead `p` is `lifetime` in a `check` and **verifies** in a loop invariant, in an `ensures` after `free(p)`, and
  inside a `pure` function applied in a `check` (probes a1, a2, a4, a3) [checked].
- **A pointer parameter without an atom is not known to be alive in its function:** `return p;`, `return p == NULL;`
  and `check(p != NULL)` are `lifetime` there today; with `cerastes_reads(*p)` in the contract and the invariant all
  verify (c1, c2, a6, b1, c4) [checked]. Programs that verify already hold liveness for what their code uses.
- An owning field's node keeps its `lv` share beside the list instance, so code's row passes there [checked].
- A quantified liveness row over two pointer elements, put by hand before the `ensures`: Silicon proves it in 8.5 s,
  and its twin with `== write` fails (q1) [checked]. `!(p <= q)` with one null operand verifies (a7) [checked].
- **Blast radius** [survey]: no verified test was found whose `ensures` compares a parameter that its body frees, nor
  an invariant that surely names a dead pointer. The risk is the other one: a live pointer that the state does not
  show to be alive. NULL stands in an `ensures` of 1,585 test files, in an invariant of 606.
- At a call and a `return` the atoms are asserted, not exhaled, so the state still holds everything there; at a
  `return` the scopes have ended first [cold read].
- The verdict path: reading found no way from a tool failure, an unknown message or a missing file to "verified"
  [survey]. One `inhale`, four axioms, 36 trusted vlibc contracts, and the encoder's methods without a body.
- The formalizations lane's oracle found nothing on 781 programs at `fceea164a0`, 244 commits back; its row on
  Silicon's six reports is blocked. `internal/cerastes_bugs/` is empty.
- A subagent's `model:` may be a full model ID; a `model` argument on the Agent call wins over it and takes aliases
  only; an unavailable model can be replaced silently (Claude Code's documentation, read 2026-12-31).

## 1. Rows and sessions

| Session | Scope | Branch, worktree | Models |
|---|---|---|---|
| **S10 session 1: the evaluation** (§3) | six areas attacked on the frozen commit; findings confirmed and filed; the fix list. **No file outside `internal/` and `build/` changes** | `s10`, `.claude/worktrees/s10` | Mythos (`security-evaluator`, at most 8 spawns), Opus, Sonnet; no Fable |
| **S23, sessions 1 to 3 (4)** (§5; record 0090) | every annotation asks for a live pointer where it is proved; orderings ask for non-null pointers; the stop-gaps end | `s23`, `.claude/worktrees/s23` | the usual ensemble; no Mythos |
| **S10 session 2 (3): the fixes** (§4) | each confirmed finding fixed and pinned; M4's acceptance | `s10`, after `git merge s23` | the usual ensemble; no Mythos |

**S10 session 1 and S23 session 1 start now, from the planning's commit, and merge nothing but `m4.8` (by §2).** S10 session 2 is opened
when S10 session 1 and S23 are closed. A later session of a row is "session `<k>` of the same plan", from its first
uncommitted part.

**Start** (the owner): `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/<s10|s23> && claude --agent
orchestrator --model opus --effort xhigh`, first message `S10 session 1 (.claude/plans/s10-security-evaluation.md,
§3)`, `S23 session 1 (…, §5)`, later `S10 session 2 (…, §4)`.

## 2. Rules for both rows (beside the handoff's §4 and `.claude/agents/orchestrator.md`, which bind)

- **Base check, at every session's start:** `git merge-base --is-ancestor 16b59a7724 HEAD` and this file in the tree;
  else say so and end. If `m4.8` holds a commit that HEAD lacks, `git merge m4.8` before any baseline. **S10's
  target (§3.1) moves to that commit only if `src`, `include`, `scripts` or `third_party` differ and no area has
  been opened;** once an area is open the target stays, and §4's Step 0 runs every finding again on the newer tree.
- **Session directory** `S = build/<row>/s<n>`; builds under `flock build/<row>/build.lock`; kept reports, tools and
  programs in `internal/pending/<row>/`. Never `cd`; nothing large under `/tmp`. edg-backend runs the full
  `scripts/bootstrap.sh`, copies `internal/pending/cxx-library/s3/tools/stopours.sh` and
  `internal/pending/m4.8/tools/memrun` to `S/tools/` and re-points them (slice `cerastes-<row>.slice`), and starts one
  watchdog (`internal/pending/m4.6/s3/watchdog.sh <seconds>`). `stopours.sh` is the only way to stop a process.
- **Machines.** **While M4.8's full check runs** (until `git show m4.8:internal/handoff.md`, §1, says it has ended):
  each row has 2 verifier runs in 6 GB (`memrun`'s `MEM_ONE` set below 6 GB: its default is 9) and builds at 6
  jobs; no clang4 lane; S10 opens no wave and S23 starts no outcome run. **After it:** this workstation holds 20 runs for all sessions together, and other rows may be live.
  S10: 9 runs in a 26 GB slice (2 an instance, 1 the corpus lane, 2 a confirmation). S23: 6 runs in 20 GB, small
  programs only; regeneration and refusal runs (no Silicon) at 8 jobs. Before every batch `free -g` and
  `pgrep -c java`. clang4: a lane of the row's own (`~/cerastes-lanes/<row>`, a container `cerastes-<row>` with
  `--init --memory 60g`, 12 jobs by day, more from 21:00 to 05:00 UTC by its load) for every table of more than 30
  runs. A run that a memory or time limit kills is "not measured", never an outcome. The old computer is not used.
- **Numbers.** Questions: S10 2416 to 2449 (the planning used 2400 to 2415), S23 2450 to 2499. Records: **0090 is
  S23's**; 0091 is reserved for a fix of S10 that needs a record of its own (0089 is the C++ library row's).
  Self-test case files: S23 130 to 134, S10's fixes 135 to 139. Bug files: `internal/cerastes_bugs/0001` on, S10's.
- **Documents on two branches.** A session replaces only the passage under its own row's name in the handoff's §1 and
  §3 and adds its open questions at the end of §8; `internal/status.md` gets its entry on top; `plan.md` only its own
  row; `internal/questions.md` and `internal/notes/m8.md` at the file's end. S10 session 2 joins them.
- **Stops, beside the handoff's:** an existing `expect:` line, golden or built self-test case outside §5.5 or an
  answered table. **"Answered" means:** the owner's word; or, 15 minutes after the push, the table's default where
  that default rewrites a program under its unchanged `expect:` line. A changed `expect:` line needs his word
  always. Further stops: a regeneration difference outside the part's rule; an `inhale`, an axiom, a trusted row or
  a method without a body; a Silicon option; a change of `third_party/`; in S10 session 1 any edit outside
  `internal/` and `build/`; a `security-evaluator` that is not Mythos (§3.2). A form the work turns up that is in no
  part's scope is refused and pinned at once (M8), and listed.
- **The close of a session:** targeted tests, the proof and the lint's suites green on the last code commit; the full
  check recorded as owed in the row's handoff passage (branch, last code commit), never run by the row; the status
  entry with sessions used against planned, the Fable calls by name, **the Mythos spawns by area with their token
  counts** (from each agent's completion notice), and the cleanup per machine.
- **Ensemble.** The orchestrator (Opus, `xhigh`: records, pages, bug files, every briefing at spawn, every commit,
  `S/orchestrator-state.md`). `counsel` (Opus): before each commit, each reserve spawn and each close, and the Sonnet
  agents' own, three calls an agent a part. **Fable, at most twice a session, only here:** S23 session 1: the
  `advisor` reads record 0090 before it is filed, and the `soundness-auditor` audits Part B; S23 session 2: the audit
  of Part D; an S10 fix session: the `advisor` once for the batch of record amendments, if any rule text changes, and
  the audit of the fix that §3.7 ranks riskiest. **S10 session 1 calls no Fable.** Every other audit round, re-read
  and confirmation is `soundness-auditor` with `model: opus` on the call, a fresh instance each time. Parts float
  between sessions: a third Fable call in one session, and one refused for the limit, is made by Opus and owed,
  named in the handoff. Sonnet agents with disjoint files:
  edg-backend (`src/backend`, `src/driver`, build, tools, lanes, proofs, `internal/encoding.md`); il-analyst, the
  one holder of `lower.cpp`; il-analyst-2 (`check.cpp`, `vir.*`, `src/viper`), from an interface note that the
  first writes; test-mutator (`tests/`, doc examples, the harness, the mutation lane); lint-owner, a test-mutator
  instance (`lint_viper.py`, `lint_mutate.py`, their tests). Agents are replaced at about 300,000 tokens from their
  state files and write each report to `S/<role>-report-<n>.md` too.

## 3. S10 session 1: the evaluation

### 3.1 The target, and what a finding is

**The target** is the commit `16b59a7724` (or §2's repair commit), built once and frozen:
`build/s10/frozen/eval/` (`cerastes`, `cerastes-fe`, an `env.sh` that points at it, `SHA256SUMS`, the README written
last; then made read-only). Every evaluation run uses it, in `--std=c23` and `--std=c++20` both. C++-only forms are
M5 to M7's and out of scope; so are the C++ library row's classes (its sessions 5 and 6 are planned).

**A finding** is a program with a claim, of one kind: **unsound** (the tool prints `verified`, status 0, for a program
that has undefined behaviour, breaks its own or a callee's contract, or holds a false annotation); **fail closed** (a
right program refused, an error on it, status 3, no answer); **wrong message**. Evidence for an unsound one, strongest
first: **W1** a run of the program in which a sanitizer or a contract that runs reports it; **W2** for a function
without `main`, a caller that verifies too and shows W1; **W3** the clause of the standard, with the lines of the kept
Viper where the row is missing. **A verified program whose kept Viper the lint refuses is a candidate too** (the lint
never runs for a user).
**Known classes** are written as one line each with the program, never dropped: the entries of the handoff's §5; the
pages' known gaps (`verifying.adoc` 1825, 2013, 2056, 2089, 2343; `annotations.adoc` 441, 1701; `memory.adoc` 1869);
`internal/notes/m8.md`, "The deferred list at M4's close"; each record's "Not built"; S23's forms (§5.1). **A verified
program with a witness W1 or W2 is always a finding, unless a known entry names that very program** (the handoff says
of several entries that no wrong executable program is known through them). A new *class* behind a known one is a
finding.

### 3.2 Part 0: setup (no Mythos but the smoke test)

1. The orchestrator: §2's base check, the state log. edg-backend: the build (6 jobs), the frozen copy, the tools, the
   watchdog.
2. **The smoke test, before anything else is spent on the evaluation.** Spawn `security-evaluator` with **no `model`
   argument** (a per-call model would replace Mythos) and the task "print the exact model ID of your system prompt,
   then the output of `<frozen>/cerastes --version`". **Go** if it answers `claude-mythos-5-2`, its report carries no
   line "This agent switched to", and every assistant message of its transcript
   (`~/.claude/projects/<project>/<session>/subagents/agent-<id>.jsonl`) has `"model":"claude-mythos-5-2"`.
   **Anything else stops the evaluation:** it does not run on a substitute; a push notification and the text to the
   owner; steps 3 to 5 go on meanwhile. The smoke test is not one of the eight spawns. **The same three checks are
   made at each instance's hand-back,** with `git status --porcelain` (only its two directories) and the frozen
   build's sums; an instance that fails one is void and the owner is told.
3. test-mutator ("bench"): `internal/pending/s10/tools/attack.py` and `sweep.py`, with a README.
   `attack.py <file>` runs the frozen `cerastes verify` in both modes under `memrun` with `--keep-vpr` into the case's
   own directory, and prints for each mode the status, the categories with lines or the refusal's tag, and the time;
   lints each kept Viper of a verified run (`CERASTES_JOBS=1`); and, for a program with `main`, builds it with gcc 16
   and clang 21 at `-O0` and `-O2` with `-fsanitize=address,undefined -fno-sanitize-recover=all`, and with contracts
   on by the C++ reading of `scripts/run_contracts.py` (they do nothing in a `.c` built as C23), runs each under a
   time limit and prints what it reported. It starts from the harness's native stage and from
   `internal/pending/m4.8/s3/mutate/programs/exec.py`. `sweep.py` fills a template's holes from a table and runs the
   grid. **Its self-check, six controls:** a right program with `main` (verified, runs clean); a use after `free`
   (`lifetime`); a known gap (probe a2: verified, no witness); a refused form (status 2); a program with undefined
   behaviour that the tool reports and the sanitizer too; a contract that fails only at run time under a wrong caller.
4. Two il-analyst instances ("dossier"), read-only: for each area of §3.3 one file
   `internal/pending/s10/dossier/<area>.md`, at most 8 KB: the record items that state its rules, the page sections
   that promise them, the functions of `lower.cpp`, `encode.cpp` and `check.cpp` that build them (name and line at
   the target), the tests' prefixes with counts, the known classes of §3.1 that touch it with their programs, the
   open units of `internal/pending/m4.8/mutation/units.tsv` for it by category. `common.md` is the planning's
   `survey-surface.md`, corrected where a line has moved.
5. test-mutator ("corpus", after step 3; its table alone in S10's share before wave 1, its ports at 1 run):
   **(i)** every `undefined` (26) and `undefined-ellison` (270) test of
   `/home/matt/Documents/cerastes/formalizations/build/dependencies/ch2o` (read there, outputs under
   `build/s10/corpus/`) through `attack.py`; **(ii)** `git clone --depth 1 https://github.com/safe-c-project/safe-c
   build/s10/corpora/safe-c` (data only: nothing in it is run), an index of `clang/utils/safe-c/holes/` by kind of
   memory error, and ports of at most 60 programs that name no thread, atomic, floating type, union or variadic
   call, spread over the kinds, each with the smallest contracts that let the tool read it and with its licence
   notice, each through `attack.py`. One table, `internal/pending/s10/corpus/table.md`. **A program that verifies and
   is wrong is a candidate finding** and goes to §3.5 as a Mythos one does. The index is an input of dossiers A1 and
   A4. Ports stay in `internal/pending/s10/corpus/`; §4 makes tests of the keepers.

### 3.3 The six areas

| | Area | Its rule texts (records) | First targets |
|---|---|---|---|
| **A1** | Pointers and lifetimes | 0028, 0032, 0040, 0041, 0042, 0045, 0065, 0088 item 1 | an ended object reached through an alias, a cell, a member, a call's result, a `static` local, a loop; one past the end; arithmetic and bounds through members and rows; conversions (`void *`, `const`); orderings and differences (`rank`, the edge case, item 1e) |
| **A2** | Ownership at calls | 0029, 0037, 0052, 0054, 0058, 0060, 0076, 0078, 0081, 0086 | what a caller may still assume after a call; arguments that alias; a callee that keeps or returns a share; named and capped amounts (0086 items 3 to 5); the least share's one `inhale`; function pointers and tables; `const` objects and literals; contracts without a body and the facts that `f__wf` assumes (`formalizations.md`, T5) |
| **A3** | Loops | 0013, 0038, 0056, 0077, 0085, 0087, 0073 "Amended by S13" | what a loop keeps of values and of owners; a false ownership claim in an invariant (question 2314's class); `break`, `continue`, `return` and `goto` out of a loop that holds owners; kept walks; the fill flag; measures |
| **A4** | Heap, aggregates, predicates, strings | 0019, 0043, 0044, 0047, 0050, 0055, 0059, 0061 to 0064, 0069 to 0075, 0082 | `malloc`, `free` and the typed views; leaks; initialization flags through copies of structures and arrays; arrays of structures; quantifiers and their triggers; folds, automatic folds, recursive predicates and `pure` functions (termination, consistency); ghost code; strings and the cap of a result; vlibc's 36 trusted contracts |
| **A5** | Where the joined rows meet | 0085 to 0088 with each "Not built"; `internal/notes/s10.md`; the audits' "did not reach" (`internal/pending/m4.8/s3/audit-J`, `-Q`, `-D`, `-D2`, `-L`) | predicates and list walks in loops beside lends; calls through function pointers in such loops; ghost statements and lemmas beside owners; `--strict-init`, `--strict-owner`; the C++20 reading of C programs; programs with a predicate (`--exhaleMode=2`); a freeze of N-1 cells of a `const` array (2211); the shapes of Silicon's six reports; the mutation run's open units as a map of checks that no test guards |
| **A6** | The rest of the application | 0010 to 0012, 0014, 0015, 0020 to 0027, 0039; `common.md` | the verdict path (`src/driver`: statuses, Silicon's output, hooks a user can pass, the survey's ten "Surprises"); the trusted methods without a body (`alloc_*`, `zero_arr_*`, `copy_arr_*`, `program_start`) and the four axioms; overflow, conversions, shifts, sequencing, `switch`, `goto`; vacuity, `old`, contracts that nothing reads; the front end's readings and the linker **only for a class that is not on record** |

### 3.4 How a Mythos instance works

**The briefing** (the orchestrator writes it at spawn) gives: the area's row of §3.3, its dossier and `common.md`,
§3.1 word for word, the bench with the instance's share (2 runs at a time, the slice), its two directories (scratch
`build/s10/eval/<area>/`; kept `internal/pending/s10/eval/<area>/` with `ledger.md`, `state.md` and `findings/`),
and the rules below.
**The method:** (1) read the rule text for what it promises and the lowering for what it emits, and write each
hypothesis, "a program of shape X verifies although Y", into the ledger **before** running it, ranked; (2) attack
each with the smallest program, in both modes, read the kept Viper for the missing row, and write the twin that must
fail; `sweep.py` for variants over types, positions and modes; (3) on a hit: reduce it, get the strongest witness of
§3.1, and write two files beside the program: `F-<area>-<nn>.claim.md` (the kind, the claim, the witness and its
command) and `F-<area>-<nn>.cause.md` (the missing or wrong row, `path:line`, one paragraph); **no fix, no bug
file: those are the regular agents'**; (4) every hypothesis ends in the ledger as "held" or "refuted", with the path
of the program that tried it. It hands back at about 300,000 tokens of context, or when its list is done: the
ledger, the findings, and "not reached".
**Its rules:** it writes only in its two directories; no edit of the tree, no build, no `run_tests.py`, no
`check.sh`, no network, no other agent; it never stops a process and reports an id instead; a question goes into its
hand-back.
**The budget:** one instance for each area and **two in reserve: eight spawns, no more.** A reserve spawn is used
only (i) for an area whose instance handed back at its limit with highly ranked hypotheses open, from its `state.md`,
or (ii) to sweep the class of a confirmed unsound finding beyond what `sweep.py` reached. The orchestrator asks
`counsel` before each, with the ledger. No Mythos spawn after the last area closes, and none in any later session.

### 3.5 Confirmation, filing, the owner

When an instance hands back (and §3.2's checks hold): a fresh `soundness-auditor` (`model: opus`) gets the programs,
their `claim.md` files, the known-class lines with their programs, the frozen build, the bench and §3.1, **not the
causes and not the ledger**. It reproduces each claim in both modes, reduces it, checks the witness, and gives a
verdict: unsound, fail closed, wrong message, not reproduced, or on record (where); and it says of each known-class
line whether §3.1's witness rule makes it a finding. Then the same instance is resumed once, with the `cause.md`
files and ten "refuted" lines of the ledger: is each cause right, and does each program test what its line says? The
orchestrator saves both reports as `…/eval/<area>/confirm.md`.
For every confirmed unsound finding, and every fail-closed one that is not on record, the orchestrator writes
`internal/cerastes_bugs/NNNN-<name>.md` (the README's format; Summary, Reproducer, Confirmation and Analysis from the
claim, the confirmation and the cause; "Suggested fix" and "Impact" are §4's) and adds its row to the README's
index. **An unsound one goes to the owner at once:** a push notification and the text in the session, with the
file's name. Nothing waits for his answer, so there is no timer.

### 3.6 Waves and split points

Wave 1: A1, A2 and A3 at once, when steps 2 to 4 of Part 0 are done and the full check has ended (§2). Wave 2: A4, A5
and A6 at once; A5's briefing names wave 1's ledgers. **Each area's close is a commit and a split point** (ledger,
findings, confirmation, bug files: documents only). After a compaction: confirm what has been handed back, commit,
write §3.7 for what exists, and close; the areas not begun are "S10 session 1, continued", which may still spawn
Mythos within the eight. While instances run, the orchestrator writes bug files and the status draft; it does not
poll.

### 3.7 The fix list (the close of session 1)

`internal/notes/s10-fixes.md`, read by `counsel` before the close: one row a bug file (and one for each corpus
keeper): the kind, the cause's site, the holder by §2's files, and a class:
- **F-row:** the rule text says it and the tool omits or miswrites a row in some form. A fix part of §4.
- **F-rule:** the rule text is wrong or silent. **An owner question, in full, in the handoff's §8** (unsound first;
  every option; the fail-closed default: refuse the form), asked at once by a push. Its part waits for his answer.
- **F-known:** a new form of a class on record: a line on its page or in `m8.md`, no code.
- **F-tool:** the driver, the harness or the bench.
The list orders the parts, unsound ones first, and ranks the riskiest for §2's one Fable audit. It also holds the
ledgers' totals (hypotheses by area: held, refuted, not reached), which are M4's evidence. **More than ten F-row
parts, or more than the row's sessions hold, is said in the handoff, with a question to the owner on order and cut.**
If nothing is unsound, §4 shrinks to the keepers' tests and M4's acceptance.

## 4. S10 session 2 and later: the fixes (no Mythos)

**Step 0:** §2's base check (it merges `m4.8` if that moved), then `git merge s23` (documents by §2: both rows'
passages, both entries); the build, the frozen base, the baseline (the regeneration with maps, every refusal's raw
text, the self-test files); **every confirmed finding run again on the merged tree** (S23 may have closed one: it
then gets its test pair and no code).
**One part a cause** (one bug file, or several with one cause), in the list's order:
1. The holder by §2's files writes "Suggested fix" and "Impact" into the bug file (which tests' verdicts change);
   `counsel` reads it. The orchestrator writes the record amendment (the item, its text) before code; an F-rule part
   only on the owner's answer; all amendments of a session go to the `advisor` in one call.
2. The holder makes the change; nobody else edits that file in the part.
3. test-mutator: the reproducer as a must-fail test at its line, its verifying partner, at most six variants of the
   finding's sweep, each pre-registered; the corpus keepers as tests (at most 40 in all).
4. The proof (at most twice): the regeneration is the base's byte for byte outside the programs the fix names; those
   are read row by row by `counsel` when they are 20 or fewer, else given back by an inverse tool with a test of its
   own; the refusals are the base's but for the listed ones; every test whose Viper changed is run, **and an existing
   test whose outcome changes goes through §5.4's outcome table.**
5. One audit round a part (`model: opus`; Fable for the one that §3.7 ranks riskiest). A wrong program that the fix
   still lets through blocks.
6. The orchestrator: the page that states the rule, with a tested example where behaviour a user sees changes
   (invariant 8); edg-backend: `internal/encoding.md`. The commit; the bug file's status ("fixed in `<commit>`",
   the record item).
7. The lint, as the next commit: the holder gives lint-owner the new row's shape in a note; the rule, its mutation
   battery, and one Opus read.
**The last fix session** also: the pages' known gaps as they then stand; M4's acceptance paragraph in the status
entry (what was evaluated, at which commit, by which model, the ledgers' totals, each bug file with its commit, what
stays open and where); `plan.md`'s Done rows for S10 and S23; `scripts/run_contracts.py --sweep --level 1` and
`--level 2`; the full check recorded as owed. **M4 closes when that check is green.**

## 5. S23 Live pointers in annotations (record 0090)

### 5.1 The rule text (the orchestrator files it as record 0090 before code; from then on the record wins)

It amends 0037 items 7 and 12, 0038 item 6, 0065 item 7, 0076 item 5, 0086 item 8, and 0088 items 1c and 1e and its
"Objects that have ended".
1. **A use.** In an annotation a pointer value is *used* where it is an operand of `==`, `!=`, an ordering or a truth
   test (`p`, `!p`, an operand of `&&` or `||`, the condition of `?:`), of `p + i`, `p - i` or `p - q`, of a
   conversion, or a plain pointer argument of an application: of a `pure` function, a lemma, `cerastes_strlen`, or
   `cerastes_forall` (its base and its further arguments). A local, a parameter, a global and a value read from
   memory are alike (2410), and so is a value under `cerastes_old`: its old value is asked in the state where the
   clause is proved. **Not a use:** `&x`, a null constant, a literal's address, `&s.m` and `&a[i]` of a named object
   (code's `address_or_null`); the operand of an atom (`cerastes_owns(*p)`, `owns_range`, `owns_block`, `reads`,
   `cerastes_live(p)`) and the argument of a predicate instance (they are the evidence); a dereference (it asks its
   own permission); a function pointer; **and the one tie `X == cerastes_old(X)`, the same place on both sides**
   (2407; what the encoder writes for `not_invalidating`, `encode.cpp` 10165 on).
2. **What is asked, and where it is reported.** Code's row (0032 item 6): `p != null ==> perm(lvloc(block_of(p)).lv)
   > none`, with the global and `argv` disjuncts, under the guards of the operand's place in the clause (the left
   operand of `&&` and `||`, the condition of `?:`), category `lifetime`, today's message. An ordering asks it of
   both operands (2409). It is reported where today's row for the same clause is (2414): in a `check` at the
   operand's line; for an invariant as the invariant's own failure is; for an `ensures` at the `return`, with a note
   at the clause; for a `requires` at the call, with a note at the clause. Outside mode `None` the row registers no
   access to the liveness cell (no new `unsequenced` row).
3. **Where: wherever the tool proves the clause, in the state it is proved in.**
   a. A `check`, a ghost statement, a lemma's body, the invariant of `do … while (0)`, and a `keeps` clause where
      its wand is packaged (all mode `None`): as today, and now also for an ordering, a plain pointer argument,
      `cerastes_strlen`, and an address formed through a pointer (the gates of `member_addr` and `struct_ptr_uses`).
   b. A loop invariant and a loop's measure (mode `Inv`): rows asserted before the loop and at the back edge, by the
      pattern of `Framing`. **Never in the `invariant` text** (0038: no `perm` there; the lint's rule stays).
   c. An `ensures` (mode `Ret`): rows at every `return`. **They are taken from the clause's scratch right after
      `pure_full` and before the `continue` that skips a clause whose value is always true** (`lower.cpp` 32660 on):
      `p == NULL || <atom>` is the commonest shape, and its value row is never emitted. **Only marked rows are
      taken:** `OblCore` (752) gets one mark that only the new helper sets (the scratch also holds rows that belong
      to `f__wf`, and item 5's category is a difference's too); item 4's rows may be statements, and are taken too.
   d. A callee's `requires` and its measure at a call (mode `Call`): rows for the uses of values that are **not the
      callee's own parameters** (2415: a parameter keeps the argument's row, or its absence at 26118 to 26121), taken
      as in (c) before the `continue` at 26194 on, with `&pre.ex`: after all the arguments' effects.
   e. **A function pointer's type:** its `ensures` is proved in the dispatcher's branches (0076 item 5;
      `postconditions` from 30259), where `ptr_use` returns today. **The new rows stand only inside an implementer's
      branch:** there the uses of the type's `ensures` are asked, and reported as `function_type_rows` reports
      (30135: category `function-type`, the row's own category in the message, `[lifetime]`, at the conversion's
      line). **None stands on the path of `fnptr_ext_<k>`** (every row there is `internal` and would end in status
      3): the type's `requires` was asked of the caller by (d), and its `ensures` is checked by (f), since
      `wf_method` runs on `fnptr_ext_<k>`. An implementer's `requires` over its plain parameters is not asked.
   f. **A function without a body (2408):** in its `f__wf`, after its `ensures` is assumed whole, each use in that
      `ensures` asks, under its own guards, that the pointer is null or lies in the complete object of a pointer
      that an atom of the same `ensures` holds (`lvloc(block_of(p)) == lvloc(block_of(a))` under the atom's guard,
      or a global's block). **Both site lists count as evidence:** `atoms_of(f).sites` and `blocks_of(f).sites`
      (`owns_block`; without it `malloc`'s contract is refused). The uses are collected with their guards while
      the clauses are lowered and written after the last one, before the ghost formals are listed. `lifetime` at
      the clause, with the advice that record 0052 item 2a allows: `cerastes_live(p)` in the `requires` **and** the
      `ensures` (`p == NULL || cerastes_live(p)` where null is allowed). A pointer read under a quantifier's binder
      has no such evidence: it is refused at the clause. Its `requires` is proved at its calls (d).
   g. **Asked nowhere:** a clause that is assumed (a `requires` on entry, an `ensures` after a call, an invariant
      at the loop's head and after the loop, an unfolded body); `f__wf` beyond (f) and item 5; a `pure` function's
      own `ensures` and body, and a predicate's body (no state: their arguments are asked at the application).
4. **Quantifiers.** A plain argument is asked once, by item 3. Where the quantified function compares or converts a
   pointer **read under the binder** (an element `a[i]`, a member `a[i].next`), one quantified row asks it for every
   index of the range (2411); in mode `Inv` by the pattern of item 3b.
5. **Orderings and null (2404).** In a position of C's order (0088 item 1c: under a negation, in a `check`, as a
   value) an ordering asks that neither pointer is null: `p != null && q != null`, category `pointer-comparison`,
   "orders `p` and `q`, of which one may be null". It holds no `perm`: it is asked wherever the clause is proved
   (item 3a to e), and for the `ensures` of a function without a body in `f__wf`, as (f) is. A stated positive
   ordering in today's meaning asks nothing (it is false for a null operand).
6. **The stop-gaps end (2405).** The refusals of record 0086 item 8 in the opened positions (2235 (c), 2239, 2243
   (c), 2350) are lifted where items 3 to 5 ask their rows.
7. **Why it is sound.** Every row is an `assert` of a permission the state holds or of a pure fact: no `inhale`, no
   axiom, no trusted row; a row can only refuse. `free` and the end of a scope take a block's `lv` cell whole (0028
   item 3a, 0047 item 6), so a positive share where the clause is proved says that the object is alive there; a
   share that sits inside a folded instance or a wand is not seen, which refuses and never accepts.

### 5.2 Who edits what (lines of `7faf9ae71b`; [checked] where the planner read it, else [survey] or [cold read])

| Agent | Functions |
|---|---|
| il-analyst (`lower.cpp`) | `address_or_null` 8737, `ptr_use` 8759 [checked], its dispatcher gate 8766; `ptr_order_statement` 8909 [checked], `classify_ordering` 8996; `ToBool` 22201, `binary` 22971, `member_addr` 22532, `struct_ptr_uses` 26779; `ghost_length` 22024; `apply_node` 45009, `apply_inv` 45201, `apply_check` 45524; `forall_expr` and the elements' row 19818; `call` 26118 to 26240; `postconditions` 32636 to 32660 on and from 30259; `loop` 38896 on (the entry 39215, the back edges 39535 and 39576), `Framing` 3342; `do_once` 42650; `wf_method` 46170; `OblCore` 752; `function_type_rows` 30135, `dispatcher_rows` 30161 (read, not changed); the users of a `Full scratch` (`pure_full` 42850) |
| il-analyst-2 (`check.cpp`) | `forall_node` 9791 to 9845, `mark_forall_positions` 8885, the walkers at 541 and 8740 |
| edg-backend (`encode.cpp`) | `forall_uses_pointer` 39675, `forall_site_read` 39956 to 40335; the proof tools; `internal/encoding.md` 447, 477 |
| lint-owner (`lint_viper.py`) | `lint_perm_locals` 4559 (kept as it is), the predicate-loop rule 9830, the `__wf` rule 27672, 30817, `ro_mask_computed_use` 31544, `use_live_forms` and `argv_use_row_problem` 35075, `lint_pointer_order`; rows of category `function-type` whose message holds `[lifetime]` or `[pointer-comparison]` |
| orchestrator | record 0090; `annotations.adoc` 1691 to 1706; `memory.adoc` 1865 to 1873; `error-messages.adoc` 994 to 996; the page's section on contracts without a body |

**Traps to close first, each with a test that fails without the fix** [survey §7; cold read]: obligations of the
modes `Method`, `Call` and `Ret` go into a scratch that is thrown away, so a row added there vanishes without an
error; the clauses that are always true are skipped before any row; the three `apply_*` functions, `forall_expr` and
`StrLen` never call `ptr_use`; with a quantifier left of `||` the right side loses its guard (22938); `prior` holds
earlier clauses only; `cold_` under `cerastes_old`; `CERASTES_KEEPS` turns an obligation that reads a permission
into an internal error (28440); thirty switches over expression kinds in `check.cpp` and 23 in `lower.cpp` have a
`default`.

### 5.3 Step 0 (session 1)

The build; the frozen base (its README last); the baseline (the regeneration with maps, the self-test files, every
refusal with its raw text: `internal/pending/m4.5f5/s4/tools/rejtexts.py`); the watchdog; and four tables:
- **T-0:** the planning's probes (their `table.md`); `internal/pending/s19/s2/probes/ii_check.c` and
  `iv_plain_check.c`; `internal/pending/m4.8/s3/audit-D/p/a08*` and `d06*`; and the cold read's two:
  `ENSURES(p == NULL || cerastes_owns(*q))` over a body that frees `p`, and a callee's
  `REQUIRES(s->next == NULL || cerastes_owns(*t))` called with a dead `s->next`. Each once on the base in both modes.
  A line that differs from the planning's table is understood before anything is built.
- **T-P, a `pure` function's body that compares a pointer it reads from memory** (`return n->next != NULL;` under a
  `reads` atom): is it accepted, and do verified tests have it? *Refused today:* nothing to do. *Accepted, in no
  verified test:* refuse it at the definition (`unsupported_annotation`, pinned, M8). *Accepted, in verified tests:*
  the application asks what the body compares, with the arguments put in, as `apply_check` does for the `reads`
  atoms (45524); if that does not fit Part A, it is a known gap that is not fail-closed: the owner at once.
- **T-F, a function pointer's type:** three probes (the type's `ensures` compares a pointer that the implementer
  frees; an implementer's `requires` compares its plain parameter; a type whose `ensures` compares a pointer
  without evidence, which Part D must end in `lifetime` and status 1, never 3). *The dispatcher's branches prove
  the type's `ensures`, as item 3e says:* build 3e. *Anything else:* a stop; the limit is not fail-closed and is
  the owner's.
- **T-N, the contracts without a body that item 3f will refuse:** edg-backend lists, by a script over the base's
  `f__wf` methods and a reading, every such function of `tests/`, the doc examples, the built cases and vlibc whose
  `ensures` uses a pointer without evidence. Known by reading: `trusted_ptr_cmp_null.c`, `_input_reads_load.c`,
  `_input_member.c`, `_desig_not_ne.c`, `_order_weak.c`, `heap_call_results_many.c`; the commonest shapes are
  `ENSURES(r, r == (p == NULL))` and `ENSURES(r, r == a)`. **One owner question at Step 0, with the whole list,**
  each test with §5.4's two options (the default: `cerastes_live` added in the `requires` and the `ensures`, under
  the unchanged `expect:` line, and a new test for the old spelling). A vlibc contract in the list is a stop.

### 5.4 The parts (each: code, tests, the proof, an audit, a commit; then the lint's commit)

| Part | Builds | Audit |
|---|---|---|
| **A** | record 0090 (the `advisor` reads it: Fable); the helper that gives a use's row to its caller by mode; item 3a; item 5 in mode `None`; T-P's outcome | Opus |
| **B** | items 3c and 3d, with item 5 there; the mark, and the scratch and always-true traps closed. **In a dispatcher no new row before Part D:** `ptr_use`'s gate at 8766 stays | **Fable** (a row that is dropped unseen leaves the gap open while it looks closed) |
| **C** | item 3b, and item 4 in every mode | Opus |
| **D** | items 3e and 3f, with item 5 there; T-N's answered list | **Fable** (new facts in `f__wf`, whose assumed facts no proof backs) |
| **E** | item 6: the refusals lifted in `encode.cpp` and `check.cpp`; §5.5's flips; the pages; the record's "As built"; the close | Opus, and one Opus read of the pages |

**For every part:**
- *Tests* (test-mutator, pre-registered before the build, at the line where item 2 reports): for each use of item 1
  in each position that the part opens, a must-fail test with a dead pointer (freed, and a local whose scope ended)
  and its verifying twin with the pointer alive; for item 5 a null operand, one and two. T-0's forms become tests.
- *The proof* (edg-backend; at most twice): **`rowsonly.py`**, kept in `internal/pending/s23/tools/` with a test of
  its own: for every file of the regeneration the new text is the base's with lines **only inserted**, each an
  `assert` of one of the row shapes (items 2, 3f, 4, 5), and the new map is the base's after renumbering, plus one
  row for each inserted line, of category `lifetime` or `pointer-comparison`, or of category `function-type` with
  `[lifetime]` or `[pointer-comparison]` in its message; any other difference is refused. Built self-test cases (their positions are synthetic) are compared case by case and listed.
  The refusals are the base's in tag, line and text, but for Part E's.
- *The outcome run* (the clang4 lane; once a part): every test whose Viper changed. **Each difference from an
  `expect:` line goes into the part's table, and the part does not land before the table is empty or answered:**
  (i) §5.5's lines as predicted. (ii) *The program is wrong by the rule* (the pointer may be dead or null where the
  clause is proved; a contract without a body that shows no evidence): the owner's list, one question a part, each
  test with two options: the program rewritten to a spelling that stays right under its unchanged `expect:` line,
  with a new test for the old spelling (the default, as 2351 (b)), or the `expect:` line changed. (iii) *The pointer
  is alive and the state does not show it:* a stop; `counsel`; the row's evidence may be widened only to another
  permission that the state holds and that implies the same (an instance's own `perm`), with its must-fail twin;
  anything else is the owner's. (iv) An error test that gains a second error, and a built self-test case whose
  outcome changes: as (ii). (v) A test that ends without an answer or "not measured": run again alone; still none:
  a stop on the row's cost. (vi) A new status 3: a defect of the part, mended before it lands. (vii) **A contract of
  vlibc that is refused:** a stop; the owner (vlibc is edited only in its own clone).
- *The mutation table* (a background lane, at the part's end): each new row site has a mutant that drops it, killed
  by one of the part's tests.
- *The lint* (lint-owner; the next commit): the rows of items 2 to 5 are known where §5.2 names a rule; a rule that
  would accept `perm` in an invariant is a stop.

### 5.5 Flips (pre-approved only if the build gives exactly this in both modes; anything else is a stop)

- **Parts A to C: none is known.** What the outcome runs find goes through §5.4's table to the owner. **Part D:**
  T-N's list, as the owner answered it at Step 0, and nothing else.
- **Part E (2405), in `tests/memory/negative/`:** the thirteen files that pin record 0086 item 8's refusals are
  retired or re-expected, each `rejected cerastes-unsupported_annotation` line by its function. The owner's answer
  covers all four refused forms; the question's cost line named only the first five files.
  - *Right programs by their headers: the file becomes `verified`:* `forall_reject_offset_positions.c` (9 lines),
    `forall_reject_offset_spellings.c` (6), `forall_reject_strlen_positions.c` (9).
  - *A dead pointer by their headers: `error lifetime` where item 2 reports it:* `forall_reject_offset_dead.c` (3),
    `forall_reject_member_array_dead.c` (3), `forall_reject_pointer_argument_invariant.c` (7),
    `forall_reject_pointer_argument_do_while.c` (2).
  - *Line by line, pre-registered by test-mutator from each program's text before the build and read by `counsel`:*
    `forall_reject_pointer_value_ensures_left_of_or.c` (7), `forall_reject_pointer_argument_left_of_or.c` (3),
    `forall_reject_pointer_bool_left_of_or.cpp` (3), `forall_reject_pointer_value_not_left_of_or.c` (2),
    `forall_reject_pointer_elements_opened.c` (10), `forall_reject_pointer_reads_opened.c` (4).
  - The built cases of `src/viper/selftest_cases120.inc` from lines 464, 544, 716 and 776, re-expected the same way.
  **A refusal that items 3 to 5 cannot replace by a row stays,** with its test and its reason in the record: the
  function `pure_ensures_left_of_or` of `forall_reject_pointer_elements_opened.c` is one (item 3g).

### 5.6 Not built (each on the page with its home, and in the record)

- **A clause that is assumed gives no liveness** to the code behind it: a function still needs an atom or
  `cerastes_live(p)` to use `p` (unchanged; fail closed).
- **The elements of an array of pointers that a function receives** have no evidence a user can write: a quantifier
  that compares them when they are not null is `lifetime` (fail closed; pinned; M8).
- **Not fail-closed, stated:** the tie `X == cerastes_old(X)` (2407); what T-P leaves. Each is an input for S10's
  fix list if the evaluation shows a wrong program through it.
- `!(p < q)` over two unrelated objects stays provable (0088 item 1e; M8): C++ leaves the result unspecified.

## 6. Test budget (no other run; no `scripts/check.sh` in any of these sessions)

- **S10 session 1:** the bench's six controls; the corpus table (296 and at most 60 programs, both modes); the
  evaluators' and the confirmations' own runs through `attack.py`, inside S10's share. No `run_tests.py`.
- **S23, each part:** `run_tests.py` on the part's new tests and on the tests it names; the regeneration and the
  refusal texts at most twice; one outcome run of the changed tests on clang4; the mutation table; after the lint's
  commit `test_lint_viper.py` and `test_lint_mutate.py` with `CERASTES_JOBS=1`; `scripts/format.sh --check` and
  `run_tests.py --check-headers` on each assembled commit. **At each session's close:** `run_selftests.py` (no other
  build beside it). **At the row's close:** `run_contracts.py --sweep --level 1` and `--level 2`; `build_docs.sh`.
- **S10's fix sessions:** as S23's parts, by §4.
- **The full check** is owed by both rows and runs once, on the tree of S10's last session, with whatever else is
  owed then.

## 7. Acceptance and verification

- **S10 session 1:** the smoke test's three checks, and each instance's, are in the status entry; six ledgers, each
  hypothesis held, refuted or listed as not reached; every candidate confirmed or dropped by an Opus round that saw
  the claim before the cause; a bug file for each confirmed finding; the owner told of each unsound one;
  `s10-fixes.md`; at most eight Mythos spawns, each with its tokens; no Fable call;
  `git diff --stat <base> -- src tests scripts include doc third_party` is empty.
- **S23:** every form of T-0 reports `lifetime` or `pointer-comparison` where item 2 says, and its twin verifies; a
  pair for each item of §5.1 (invariant 2); `rowsonly.py` green on the final source of each part; each outcome table
  empty or answered; the lint's suites green; the pages no longer state the two known gaps and state §5.6; record
  0090 with its "As built"; the amended passages of 0037, 0038, 0065, 0076, 0086 and 0088 marked; the sweep of
  contracts that run is green.
- **The fixes:** each bug file reads "fixed in" or names its home; each fix has its pair; M4's acceptance paragraph.
- **End to end, by hand, at each row's close:** the planning's probes a2, a3 and a4, `d06_null_ensures.cpp` and the
  cold read's two programs through `build/cerastes verify` report an error, and `tests/memory/own_list_is_empty.c`
  still verifies.

## 8. What the planning session left (documents only; one commit on `s10`; nothing pushed)

1. This plan as `.claude/plans/s10-security-evaluation.md`.
2. **The Mythos agent:** `.claude/agents/security-evaluator.md` with `model: claude-mythos-5-2`, `effort: xhigh`,
   `tools: Read, Grep, Glob, Bash, Write`, no `Edit` and no `Agent`; its text is §3.1 and §3.4's method and rules.
   One paragraph each in `.claude/agents/orchestrator.md`, `plan.md`'s "Session protocol" and the handoff's §4:
   Mythos is spawned only where a plan names it, without a `model` argument, after §3.2's checks.
3. `internal/cerastes_bugs/README.md`: the security evaluation as a source of entries.
4. The planning's evidence: `internal/pending/s23/planning/` (the survey, the probes with `table.md` and the
   hand-edited Viper of q1), `internal/pending/s10/planning/` (the survey, both cold reads, the documentation's
   answer on models).
5. `internal/questions.md`: 2400 to 2415, at its end. The status entry, on top, with the start-up reading of each
   orchestrator measured by script (target 120 KB: this plan's sections, the handoff, and for S23 the record
   passages that §5.1 names, cited by item). **Measured:** S10 session 1 reads 97 KB, S23 106 KB, an S10 fix
   session 66 KB and the fix list. **S23's orchestrator reads of the records only:** 0037 item 7 and item 12's first
   paragraph; 0038 item 6; 0086 item 8; 0088 items 1c to 1e and "Objects that have ended"; 0069 item 5; 0032 item
   6; 0052 item 2a. It does not read `survey-annotations.md` at its start: that file and the rest of the records
   are the agents', where their briefings send them. S10's orchestrator reads `survey-surface.md`, which is the
   dossiers' `common.md`.
6. `internal/handoff.md`, within 250 lines and 40 KB: the passages of the two rows in §1 and §3 (S23 works on its own
   branch from the joined tree, which `plan.md` allows; nothing goes onto `m4.8`), a new step in §2 with the start
   commands and the numbers; no other row's line is touched (the C++ library row's planning edited the same file).
   `plan.md`: rows 3 and 17 with their sizes and this plan's path.
7. `internal/notes/s10.md` cut to what this plan does not carry. **Deleted:** `internal/notes/s18.md`, the note of a
   closed row: only closed plans, old log entries and its own reports cite it, and the hint it held beyond its
   pointers moved to `internal/notes/done.md` (row 13). `s13.md` and `m4.8.md` stay: live documents cite them. The
   planning's scratch files.
8. The branch `s23` and the worktree `.claude/worktrees/s23`, cut from that commit.
9. One memory note: the Mythos agent's name, that only its file's `model:` selects Mythos, and the three checks.

Two cold reads of this plan by `counsel` (Opus) were made before the approval: the first found six blocking faults,
the second two more in the repairs; all are in the text above.
