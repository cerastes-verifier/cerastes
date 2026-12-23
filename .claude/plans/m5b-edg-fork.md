# M5b The EDG fork: the upstream merge, fork commits Q and R, the fork rules owed to M5b; then the pin (three fork sessions, likely four; the pin move planned when M4.7 has merged): plan

Planned 2026-12-22/23 on `main` (`ff30f999`). Repository copy: `.claude/plans/m5b-edg-fork.md`.

## Context

**Why.** M5b is M5's EDG row (`plan.md`): fork commit Q (the first-declaration rule for `predicate`/`pure`), fork
commit R (EDG diagnosing the error node that a `decltype(p)` lambda parameter leaves), and the full box suites before
the pin moves. Three things joined it since: question 579 made the upstream merge M5b's (the fork's `cerastes` holds an
unpinned merge of 150 upstream commits since 2026-12-06, with three suite mismatches nobody settled); later sessions
assigned fork work to it (`internal/notes/m5.md` lines 87 to 157 and 216 to 251); and the owner asked on 2026-12-22
for **the fork half to run now, beside S16 and M4.7**: it changes another repository and uses the box, not cerastes's
code. cerastes's pin moves only after M4.7 is in `main`.

**What the planning found** (read only; no build, no run, no spike; the commit lists and the sites with their line
numbers are in `internal/notes/m5b.md`, "The planning's facts", F1 to F4):
- **Pins.** `main` pins `f6ef17b29e`; branch `m4.7` pins `0fb5ec0fc8`; both are ancestors of the fork's `cerastes` =
  `c7c4769bca` (pushed): the merge of upstream `7d987c9fcd`, then the ghost and typedef series.
- **Upstream `main` is `5f9fcbce53`** (2026-12-22), 50 commits after `7d987c9fcd`; public, so a fetch needs no
  credentials. They change at least 15 source files the fork also changed, and not `attribute.c`, `attribute.h`,
  `scope_stk.c`, `macro.c` or `preproc.c` (F1). cerastes will meet some of them (F2): unsafe multilevel pointer
  qualification conversions are refused; statement positions and positions around line splices move; constant
  evaluation changes in `interpret.c`, where the fork's `RAF_NO_CONSTANT_EVALUATION` check lives. **The test tools
  changed** (`edgy`, `tests/.edgy`, the presets, four new configurations with inherited expectations): `run.sh`
  and `cmp_run.py` are checked against a run of unmodified upstream before any result is trusted.
- **This workstation's clone** `/home/matt/Documents/cerastes/edg-compiler` (`~/Documents/compiler` links to it):
  `origin` and `cerastes-verifier` both name the organization's fork; no remote names upstream; its own checkout
  (`main`, `034385ba0a`) is the owner's; the worktree `.claude/worktrees/m4.7-fork` is M4.7's.
- **The three mismatches** (`changes/GH-postfunc-subst-error` cases 10, 11, 14, `edg_x86_64`): one error more for a
  registered attribute whose argument fails to substitute (10 repeats `bad attribute argument substitution`; 11 and
  14 put `identifier "r" is undefined` before it). First bad upstream commit `e88c89dc43` (expansion statements,
  bisected 2026-12-06). They are at today's tip, so the diagnosis can start before the new merge exists.
- **Commit R.** The series' commit J makes an attribute argument with an error after substitution the one error
  `ec_bad_attribute_template_substitution` (`internal/upstream/attribute-registration.md` §5.12); a lambda is
  scanned again with its diagnostics suppressed. A lambda that is passed and not called, whose parameter is
  `decltype(<function parameter>)`, leaves an error type in its signature and no error node: EDG says nothing, and
  cerastes's `annotation_substitution_error` (`src/backend/annotation_checks.cpp` 859 to 893) is the only net. Three
  tests and one page example pin it (`tests/annotations/negative/forall_function_template_decltype*.cpp`,
  `doc/.../annotations/errors/forall_decltype_parameter.cpp`).
- **Commit Q.** The next free flag bit is 0x10 (`attribute.h` 419 to 456 at `c7c4769bca`); the sites are
  `attach_decl_attributes_to_entity` (`decls.c` 771 to 822) and `reconcile_must_match_attributes` (`attribute.c`
  4769 to 4868) (F3). Why it matters: `RAF_NO_CONSTANT_EVALUATION` reads the attributes a routine has when it is
  called, so a marker that first appears on a later declaration does not stop an earlier constant evaluation
  (`src/backend/register_attributes.cpp` 62 to 67).
- **Four merges in the fork were never audited as merges:** `6cd339c21f` (the 12-06 upstream merge, five conflicts,
  one of which moves the `RAF_NO_CONSTANT_EVALUATION` check), `53fc340af0`, `f60b5cabed` (the ghost series) and
  `c7c4769bca` (the typedef series). The pin move adopts all four.
- **The owed parts' sites** are F4; the overload rule's shape and cost are measured in
  `internal/pending/m4.5f3/s2/reports/edg-fork-report-4.md` §5.
- **One cold read** (a read-only agent; `internal/pending/m5b/planning/cold-read.md`) found two holes in the rules
  (P: the outermost invocation does not show an annotation; O: a mixed set named as an argument), two
  contradictions and nine smaller points; all are in this text.
- **The box** (02:17Z, 2026-12-23): S16's full check is running (`s16-check`); the images `ghcr.io/edgcpp/dev-env:latest`
  and `cerastes-e1d:26.04` are there; the suites' directory of earlier sessions is gone. **Live here:** two
  orchestrators (S16 session 2, M4.7 session 4).

**Settled with the owner** (the planning's dialog, 2026-12-22; `internal/questions.md`, "The planning of M5b"):
**1000** M5b builds everything owed: the row, and (i) preprocessor events, (ii) the lemma prefix rule, (iii)
attribute-declarations, (iv) the `#if` diagnostic, (v) spec-only routines in overload resolution and the C order
rule. **1001** The pin moves right after M4.7 is in `main`, before M4.8, S10, M5.0 and M5a; upstream is merged once
more before M5g only if it then has something G2 needs. **1002** The three mismatches: a fork fix first; if none is
small, the three recordings may be re-made when the advisor agrees that the extra line is upstream's behaviour for
the same lambda outside an attribute and is true of the program; logged for review. **1003** The 32-bit
configurations: measured once, no override files.

**Settled by the planner** (for review): **1004** the work runs on branch `m5b` in `.claude/worktrees/m5b`; sessions
1 to 3 commit documents only, nothing under `src/`, `tests/`, `scripts/` or `doc/`. **1005** No new record number
is taken (M4.7 is live and has 0076): each rule's amendment is drafted in `internal/pending/m5b/record-drafts.md`
and filed by the pin move; the upstream draft's new sections go to `internal/pending/m5b/upstream-sections.md`.
Sessions 1 to 3 do not edit `internal/upstream/attribute-registration.md`, records 0001 and 0007 or
`internal/notes/m5.md`: the unmerged `m4.7` changed them. **1006** Questions 1010 to 1049 are this row's. **1007**
The series lands on the fork's `cerastes` by fast-forward from `cerastes-m5b`; never a rebase or a force. **1008**
The pin move gets a short planning session of its own when M4.7 has merged, from `internal/notes/m5b.md`: its flips
need the owner and cannot be listed today. **1009** Session 3 merges upstream again only if that merge has no
conflict under `src/`.

## 0. Start

- **Worktree and branch:** `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b`, branch `m5b`. Session
  directory `S` = `$W/build/m5b/s<n>` (state log, briefings, reports, tools); what must outlive the session is copied
  to `internal/pending/m5b/s<n>/`. **No cerastes build in `W`** in sessions 1 to 3.
- **The fork:** clone `C` = `/home/matt/Documents/cerastes/edg-compiler`. Never touch its own checkout or
  `m4.7-fork`. Step 0 adds the remote `edgcpp` (`https://github.com/edgcpp/compiler`, then `git -C $C remote set-url
  --push edgcpp DISABLED`: nothing is ever pushed or filed upstream) and fetches `main`. Lane worktrees, under
  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/`: `m5b-fork` (branch `cerastes-m5b`, from `cerastes`),
  `m5b-fork-r` (`m5b-r`), `m5b-fork-q` (`m5b-q`); session 2 `m5b-fork-p`, `-a`, `-i`; session 3 `m5b-fork-o`, `-c`.
  `git -C` and absolute paths only; never `cd` into a worktree.
- **Read at the start** (98 KB): this plan; `internal/handoff.md`; `internal/notes/m5b.md`; `internal/notes/m5.md` lines
  87 to 157 and 216 to 251; `internal/notes/side-sessions.md` lines 59 to 122 (the box recipe); the upstream draft §5.12 and §5.14. In
  session 2 also record 0074 items 13 and 18 ("The preprocessor channel"); in session 3 item 14 from "Hiding by
  lookup" and item 16.
- **Who else is live:** `pgrep -af 'agent orchestrator'` with each `/proc/<pid>/cwd`. While another orchestrator is
  live this session's share of the workstation is: no Silicon and no `run_tests.py`; at most two EDG builds at once,
  each `-j 8`; at most 8 `cpfe` test processes at once; no watchdog (one per machine, the others' rule); no local
  `check.sh`.
- **The box** (`ssh matt@clang4.cpp.al`, key `~/.ssh/id_rsa`; its clock is UTC+1, use `date -u`): everything of ours
  under `~/cerastes-m5b/` (`edg-suites/` for the fork's suites, `base/` for the cerastes lane); containers
  `cerastes-edg-m5b-*` (the shim) and `m5b-s<n>-edg`, always `--init`, the lane's with `--memory 120g`. **Before every
  run: `docker ps`, `uptime`, `free -g`. Nothing of ours runs beside another session's full check** (a container named
  `*-check`): wait for it. 24 jobs outside 21:00 to 05:00 UTC. Never touch others' trees, containers or images.
- **Tools** (copies in `$S/tools` with this machine's paths, never the originals: they name the old computer's):
  `internal/pending/m4.5f3/s2/tools/fork/` (`box/run.sh`, `box/cmp_run.py`, `box/shim/docker`, `sft2.py`, `pr.sh`,
  `cfe_tests.py`, `cmpfe3.py`, `probe-edits.patch`); from the branch `m4.7` by `git show`:
  `internal/pending/m4.7/s3/box/` (`README.md`, `step2.sh`, `listing.py`, `compare-step2.py`) and, as models,
  `internal/pending/m4.7/s3/briefings/edg-fork-1.md` and `edg-fork-report-2.md`.
- **Start at §3**, Step 0.

## 1. Scope, with each part's consumer

| Part | Session | What | Consumer |
|---|---|---|---|
| **M** | 1 | upstream `main` merged into the fork's `cerastes`; the four earlier merges audited | the pin move (question 579); M5a's prototype IL |
| **R** | 1 | the three mismatches settled; a lambda whose rescan fails is always the substitution error | M5b's stop rule; the three `decltype` tests and the page example (the owner's rule: EDG's diagnostic at the same line) |
| **Q** | 1 | a registration flag: the attribute must be on the first declaration | `predicate`, `pure` (M3 handoff question 2; the gap of `register_attributes.cpp` 62 to 67) |
| **P** | 2 | the front end reports each `__COUNTER__` expansion and each pragma operator | record 0074 item 18's scan (the owner, Q-s3-8) |
| **A** | 2 | an attribute-declaration with spec-only code stands alone; attribute-declarations are visible to the embedding program | record 0074 item 13's anchor (the owner, Q-s4-3); decision 0011 item 7's refusal (Audit L2) |
| **I** | 2 | a diagnostic for `#if` arithmetic that wraps or overflows | the owner, 2026-10-23 (old §11 question 32); decision 0022 |
| **U** | 2 | bug drafts: two candidates reproduced on unmodified upstream, 0023 and 0024 run again | `internal/edg_bugs/` (`CLAUDE.md`) |
| **O** | 3 | a spec-only routine in a failed overload resolution is the name error | record 0074 item 14 ("option Q goes to M5"); the session that lifts item 16's refusals |
| **C** | 3 | a spec-only name against a C implicit declaration; the two second nets no test reaches | record 0074 item 16 (b) (a second net); Audit F3 notes n1, n2 |
| **E** | 1 to 3 | the rehearsal: cerastes built against the fork's tip, every difference listed | the pin move's planning: its flips, for the owner |

**Not built here, with homes.** The cerastes side of every part (registering the flag, the event reader, the
refusals, the driver's `--diag_error`, the flips, records, pages): the pin move. Function parameters and the result
name inside a rescanned lambda (commit J's listed limit; never in the row): M8. The 32-bit override files (1003) and
expectations for upstream's four new configurations: the upstream draft's to-do. A fork fix for Part U's bugs: none
(neither blocks cerastes). The nine EDG differences of `internal/notes/m8.md` and the scan of the front end's own
tokens: M8. Filing anything upstream: the owner.

## 2. The rule texts (revised only by the tables below and the audits)

Every fork commit: small, with tests that fail on its parent and pass on itself, in C23 and C++20 where both apply,
under EDG's test attributes; an `-ok` companion for every refusal; a `src/pending_changes/gh-*.txt` note and
`doc/source/ext_intf.rst` for an interface; EDG's style; no `cerastes` string in EDG; `[GH #?]` in the subject; no
attribution trailer. **No IL layout change** (no series had one): a part that seems to need one stops and asks.

**M, the merge.** `git merge` of the fetched upstream tip into `cerastes-m5b`. Where upstream took a fork fix,
upstream's text wins; where both appended (`Changes`, `error_msg.txt`, expectation logs), both are kept; where
upstream moved code that the fork changed, the fork's change moves with it. A fork rule is never weakened to resolve
a conflict. Fix-ups (a recording that upstream's change of output moves, a test upstream now has) are commits of
their own after the merge commit. Every conflict is written down (file, both sides, the resolution, why) in
`$S/merge-resolutions.md` for Audit M.

**R1, the three cases.** One failed substitution of a registered attribute's argument gives one error. The fix
restores the suppression that the rescan of a lambda in an attribute argument had before `e88c89dc43`. If T-R shows
that the extra error is what upstream now prints for the same lambda rescanned outside an attribute, and the line is
true of the program, the three recordings are re-made instead (1002; the advisor first).

**R2, commit R.** A lambda in a registered attribute's argument whose rescan for an instance leaves an error
anywhere in it (its body, its return type, a parameter's type or default argument, a capture, its exception
specification, its constraints or template parameters) makes the substitution fail: the one error
`bad attribute argument substitution` at the attribute, also when the lambda is not called and no node of the
argument is an error. No error node and no error type from a registered attribute reaches an instance's IL
silently. The failure is detected where it happens (the rescan's own error state); a walk of what the lambda holds
is an addition to that, never a replacement (a signature shows no error of the body); in doubt, the error.

**Q, `RAF_FIRST_DECLARATION`** (0x10, with `RAF_ENTITY_ATTACHED`; feature macro `EDG_FIRST_DECLARATION_ATTRIBUTES`).
An attribute with the flag, written on a declaration of a function whose first declaration has no attribute of that
name, is an error at the attribute and is not attached. A later declaration may repeat it or leave it out. "First"
means before any use: T-Q settles each path, and its default is the error.

**P, preprocessing events** (feature macro `EDG_PREPROCESSING_EVENTS`). The embedding program can ask to be told, in
order, of every expansion of `__COUNTER__` and every execution of a pragma operator (`_Pragma`; Microsoft's
`__pragma` where enabled), each with the position where it happened and the macro invocations it stands in,
outermost first (T-P: the front end's `macro_context` under `RECORD_MACRO_INVOCATIONS`, `lexical.c` 5144 to 9169, if
cerastes's configuration can have it; else the outermost invocation alone). The event is raised where the counter
increments and where the operators run, so that pasting, re-lexing, a `-D` macro or a system header cannot go
around it; a skipped group raises none. T-P lists every reader and writer of `counter_macro_number` and every caller
of the two operator scanners, and picks the interface (a registered callback, or a list the back end reads) by what
is alive at `back_end()` and what a precompiled header does to the counter. **With the outermost position alone the
only sound reader refuses every event whose outermost position is in one of the program's own files** (`#define
W(e) CERASTES_CHECK(__COUNTER__ >= 0)` and `W(1)`: the outermost invocation is `W`, not an annotation); telling an
annotation's argument apart needs the whole chain. `internal/notes/m5b.md` says which of the two the fork gives.

**A1.** An attribute-declaration whose attribute has spec-only code carries nothing else: another attribute in its
attribute-specifier-seq, a GNU or Microsoft attribute, an alignment specifier or anything else the grammar lets
stand before the `;` is an error at that prefix (today only a second spec-only attribute is diagnosed). The same for
the block-scope form. What stands outside its attribute list and binds to it (`extern "C"` without braces,
`__extension__`) is decided by T-A, the error by default: the rule must hold without the header's anchor.
**A2.** Every attribute that is not registered and that the front end accepts and keeps nowhere in the IL reaches
the embedding program, whatever the front end thinks of it: on an attribute-declaration
(`[[omp::directive(...)]];`, `[[gnu::constructor]];`, `[[nosuch::attr(1)]];`) at file, namespace, class and block
scope and in a linkage-specification block, and before a declaration that keeps no attributes (`static_assert`),
in C23 and C++20. T-A walks the attribute positions of both grammars (kept in the IL, and where; or dropped) and
picks the carrier without an IL layout change (an event of Part P's interface, or a diagnostic of its own number
that the embedding program raises to an error).

**I.** A preprocessing expression (`#if`, `#elif`) whose evaluated arithmetic wraps (unsigned) or overflows (signed)
gets a diagnostic with a number of its own, not #61, with a default severity that leaves stock behaviour as it is
(T-I); an operand that is not evaluated gets none. T-I also decides a conversion that wraps with no arithmetic
(`#if -1 > 0u`), the diagnostic by default.

**O** (the general rule of report 4 §5). Outside spec-only code and registered attributes' arguments, an overload
resolution whose candidate set holds a spec-only routine and that selects no function (none viable, or an
ambiguity) is the spec-only name error, a hard error also where the failure would be silent (SFINAE, a
requires-expression), on every path that selects (calls, operators, conversion functions, constructors,
argument-dependent lookup). A resolution that selects a real function is untouched. **A name that denotes a set
with a spec-only and a real routine, used other than as the callee of a call, is the name error where it stands**
(an argument, as `apply(h)`: a second match makes the parameter non-deduced, and the call fails or takes another
`apply` though the spec-only routine is in no candidate set; the operand of `&`; an initializer with a target type).
The all-spec-only rule stays.

**C.** A spec-only declaration of a name that an implicit declaration already holds (C modes in which the front end
only warns about a call before a declaration) is an error at the spec-only declaration. Each of the two second nets
(the position net of B1; B3's net for a spec-only `operator new`) gets a test that reaches it, or a written reason
why no program can.

## 3. Session 1: Parts M, R and Q

Times are hours from the start; three lanes run at once. A lane's table is written to `$S/` before its code.

**Step 0 (the orchestrator; 0:00 to 0:30).** The state log; who is live; the box's state; the remote and the fetch
(if upstream's tip is no longer `5f9fcbce53`, merge the tip found and say so); the three lane worktrees; the tools'
copies. Then all of these at once: edg-fork-m, edg-fork-r, edg-fork-q, the il-analyst (T-U), and Audit M1.

**Lane M (edg-fork-m).**
1. *Run U:* the two 64-bit configurations of unmodified upstream's tip on the box
   (`changes,regressions,imported,edg,cwg,stdlib`): upstream's own differences on this box, the new baseline (six on
   2026-12-06). **`cmp_run.py` must agree with `edgy`'s own summary** on this run; adapt the copy if the
   expectations' layout changed, and say how. Check that `run.sh`'s presets and base still exist and whether
   `edg-exec` wants a newer `dev-env` image (pulling EDG's own image is allowed; removing any is not).
2. *The merge* in `m5b-fork` by rule M. It must build three ways: the suites' build on the box, a native stock build
   here (the lanes' test binary), and cerastes's configuration (Part E's `build/override`).
3. *Run M* on the box at the merge with its fix-ups. Expected: run U's differences and the three cases of R1,
   nothing else. Anything else: find the commit (the test at the parent and at the tip), report, fix nothing before
   the orchestrator answers.
4. *Assembly* (after Audits R and Q): the commits of `m5b-r`, then of `m5b-q`, cherry-picked onto `cerastes-m5b`
   in order; each commit's test again on its parent and on itself there. A commit that does not apply cleanly is
   resolved by its lane's agent and gets a re-read scoped to the resolution (30 minutes) before *Run T* at the tip.
   Expected: run U's differences only; and, because `cmp_run.py` compares a case's status and not its output, the
   outputs of run U's failing cases are compared with run T's.
5. The 32-bit measure is session 3's.

**Lane R (edg-fork-r; starts on `c7c4769bca`).** **T-R by 2:30:** for cases 10, 11 and 14, which call prints the
extra error and what kept it quiet before `e88c89dc43`; what upstream prints for the same lambda rescanned outside
an attribute; where a rescanned lambda's failure can be seen; which of these are silent today: a lambda passed and
not called with a parameter `decltype(p)` of a dependent and of a plain parameter, used and unused in the body; a
return type `decltype(p)`; the same in a capture, a default argument, an exception specification and a constraint;
in a member of a class template and in a member template; with the result name.
Then R1's fix (or, by 5:00 without one, the advisor on re-recording), then R2. Tests: `GH-postfunc-subst-error`
gains the silent shapes as cases with their one error; `GH-postfunc-lambda-t` (the supported forms) must not change.
The check through cerastes's front end is edg-box's, at the assembled tip (§5): the three `decltype` tests and the
page example print EDG's error at the same line: listed, not changed.

**Lane Q (edg-fork-q; starts on `c7c4769bca`).** **T-Q by 1:30:** for each path, the value of `first_decl` where the
attribute is attached, what the rule gives, the test case: (1) a namespace-scope function, C23 and C++20; (2) a
member function declared in its class and defined outside; (3) a function template, declaration then definition;
(4) an explicit specialization and an explicit instantiation, of a template with and without the attribute; (5) a
member of a class template defined outside; (6) a friend declaration as the first declaration; (7) a block-scope
declaration; (8) a function first declared implicitly by a call in C; (9) a predeclared or builtin entity, with and
without a use before its first written declaration; (10) the flag with `RAF_MUST_MATCH`, and with
`RAF_NO_CONSTANT_EVALUATION`: a `constexpr` function called in a constant expression before a marked later
declaration is the error; (11) a function declared through a typedef of its type; (12) an old-style definition in
C17; (13) an explicit specialization of a member template of a class template, for which `decls.c` 789 to 807
skips the must-match call: the check stands on both branches; (14) the attribute in the leading position, and a
prefix shared by several declarators (`id_attributes` and `prefix_attributes` both). Tests
`GH-first-decl*.sft.c[pp]` with `-ok`; the note; `ext_intf.rst`.

**T-U (the il-analyst; read only until Part E's builds exist).** Upstream's `src/Changes` and `pending_changes`
entries from `ec2f12cffa` (the base of `main`'s pin) to the merged tip, about 200 commits, each classed: nothing to
cerastes (code generators, Microsoft mode, modules, the library); changes what the front end accepts or how it
reads text in C23 or C++20; changes the IL or a position. For the last two: the construct, whether a registered
attribute, a ghost statement or a spec-only name can stand in or near it (expansion statements first), and, once
Part E's two builds exist, a probe pair through `--il_display` and `--cerastes_walk`. Output: `internal/notes/m5b.md`,
"What upstream changed for cerastes". Then, with the tip's stock `cpfe`, the comparison of the three compilers
again (`internal/pending/m4.6/s11/compare/README`; `internal/handoff.md` §3 asks for it when a pin moves): a new
difference is a finding for the pin move, fail closed there.

**Audits** (the soundness-auditor, a fresh instance each; read only; the orchestrator saves each report).
- **Audit M1 (from 0:30; 90 minutes):** the resolutions of the four earlier merges, each from `git -C $C show
  --remerge-diff <merge>`. Is every fork rule still reached on every path the other side changed: the constant
  evaluation refusal after `process_ctor_work`'s reorder, the spec-only name check, the entity attachment and the
  must-match check, the substitution error, the erasure of spec-only entities from the generators?
- **Audit M2 (after Run M; 90 minutes):** the new merge, from `$S/merge-resolutions.md` and the remerge diff, with
  the same question; and T-U's list: is there a construct upstream added in which a registered attribute, a ghost
  statement or a spec-only name is now accepted where no fork rule and no cerastes refusal sees it? Such a
  construct is a blocking finding: a fork refusal now, or a named refusal owed by the pin move.
- **Audit R, Audit Q (one round each, 60 minutes; a fix's re-read 30 minutes, scoped to its diff):** the lane's diff
  and tests against §2 and its table. For R: does any shape of T-R still reach an instance's IL silently? For Q: is
  there a path on which a use can precede the first marked declaration without the error?
A finding through which cerastes could verify a wrong program blocks its part. A finding that fails closed and is
still open after three rounds is pinned with a home in `internal/notes/m5b.md`. An auditor that wants to run a
probe uses the lane's stock build, read only.

**Part E (edg-box; when the merge compiles, and again at the assembled tip).** §5.

**Landing.** After Run T and the audits, and the advisor's checkpoint: `cerastes-m5b` is the tip; the orchestrator
moves the local `cerastes` by fast-forward (`git -C $C fetch . cerastes-m5b:cerastes`) and asks the owner to push
(`git -C ~/Documents/compiler push cerastes-verifier cerastes`). No pin moves. Split points: after Run M with Audit
M2 (the merge can land alone); after each lane's audit.

**What moves to session 2 first** (three lanes, four audits and the box shared with two live sessions will likely
not fit in ten hours): the merge with Audits M1 and M2, T-U's list and Part E at the merge are never cut. A lane
whose audit has not passed by 7:00 lands in session 2. Before that, in this order: the three-compiler comparison,
Q's probe row, lane Q's landing, lane R2's.

## 4. Sessions 2 and 3

Each starts from the fork's `cerastes` as session 1 left it (session 3: 1009 first), with one lane worktree and one
edg-fork instance per part, a table before code, one audit round per part, the assembly and one suite run at the
tip as in §3, and Part E. A part that does not fit moves to the next session under this plan.

**Session 2: Parts P, A, I and U.**
- **P (edg-fork-p). T-P:** the readers, writers and callers named in §2; the interface; whether the chain of
  invocations can be given; how EDG's own suite sees an event (a listing under `INCLUDE_EDG_TEST_ATTRIBUTES`, as the
  test attributes are); precompiled headers and a second run of the front end. Tests: every route record 0074 item
  18 lists (a replacement list, a pasted name, a paste lexed again, `__VA_OPT__`, a `-D` macro, a system header,
  `#if __COUNTER__`) and §2's `W` shape, each with its event and its invocations; `_Pragma` inside a nested
  invocation, which the front end leaves as an identifier (`macro.c` 6308), is listed with what it then is.
- **A (edg-fork-a; the il-analyst fills T-A's IL column with `--il_display` probes). T-A:** §2's walk of the
  attribute positions; everything the grammar lets stand in or before an attribute-declaration; the carrier for A2.
  Tests for A1's refusals in both forms and both languages, with `-ok` for the bare form; for A2 each dropped
  position of T-A with the three attributes of §2.
- **I (edg-fork-i). T-I:** where the folding wraps and overflows today, what #61 covers, the default severity, the
  unevaluated operands (`#if 0 && ...`, `?:`). Tests with `-ok`.
- **U (edg-fork-p, after P; documents only):** on unmodified upstream, built natively: the `## __VA_OPT__` paste
  that raises no #1665 (probe e03 of `internal/pending/m4.5f3/s3/`) and the pasted pp-number `0x1'a'` (Audit G8); a
  real one gets `internal/edg_bugs/0025` or `0026` in the README's format; the reproducers of 0023 and 0024 run
  again on the new upstream, their header lines updated.
- **Audits P, A, I.** P: is there an expansion or an operator that raises no event? A: a prefix that still binds
  differently for cerastes and for another compiler; an attribute-declaration that still reaches no one. I: a wrap
  that gets no diagnostic.

**Session 3: Parts O and C, and the fork half's close.**
- **O (edg-fork-o). T-O:** the callers of `select_best_candidate_functions` and every other place a resolution
  ends, each with whether a spec-only candidate can be in the set; every place a name that denotes a set is used
  other than as a callee (an argument, `&`, a target type, a template argument, a default argument); the measured
  shapes of report 4 §5 (`b5a`, `b5b`, `b5c`) and §2's `apply(h)` as tests, with a using-directive,
  argument-dependent lookup, a template at its definition and at its instantiation, SFINAE and a
  requires-expression; `-ok`: a mixed set in which a real function is selected by a call. The cost in report 4 is
  50 to 80 lines over about eight sites, before the non-callee rule: if T-O finds more than three times that, stop
  and ask.
- **C (edg-fork-c). T-C:** the C modes and the implicit declaration's path (`internal/pending/m4.5f3/s4/l-reader.md`
  and its probes `pr/s01*`, `pr/u01*`); the two second nets.
- **Audits O, C.** O: a failed resolution with a spec-only candidate that stays silent; a false refusal of a
  program whose erased form compiles.
- **The close of the fork half:** the suites at the final tip; the 32-bit measure (`changes/GH` in the 32-bit
  posture, the counts into the upstream to-do; upstream's four new configurations too if their presets build
  without work, else named unmeasured); the final Part E with every probe row; `internal/notes/m5b.md` complete;
  `plan.md`'s row.

## 5. Part E, the rehearsal (every session), and what the pin move gets

The fork's suites never compile EDG in cerastes's configuration, so this is the merge's only test there, and it
tells the owner what the pin move will change before anything is pinned. Recipe: M4.7 session 3's
(`edg-fork-report-2.md`, `box/README.md` step 3, `step2.sh`, `listing.py`), on the box in the lane
`~/cerastes-m5b/base` (a `git clone --no-hardlinks` of an existing lane, then a bundle of `main`'s tip; the
submodules at `main`'s pins; the full bootstrap once), container `m5b-s<n>-edg`. **Session 3's final rehearsal
runs on the tree the pin will move from:** `main` if M4.7 is in it by then, else the tip of the branch `m4.7`
(shipped from git objects by a bundle; that session's worktree and lane are never touched), at its own pin.
- **Two binaries of the same cerastes sources:** `build/` at the pin and `build/override/` by
  `CERASTES_EDG_SRC=<the fork tip's tree> scripts/bootstrap.sh --build-only`; `build/override/edg/edg-tree.stamp`
  names the tip. A build failure of cerastes against the tip is a finding with its fix listed for the pin move
  (cerastes's code is not changed here); if it cannot be worked around by an uncommitted patch in the lane, the
  rehearsal stops there and says so.
- **Compared:** every `.vpr` and `.map` (`scripts/regen_vpr.py`, `scripts/vprdiff.py`); the rejection corpus
  (`scripts/rejections.py --base`) and the raw texts (`internal/pending/m4.5f5/s4/tools/rejtexts.py`); the walker
  listing and diagnostics of every test and page example (`listing.py`); the golden and front-end tests
  (`CERASTES_EDG_SRC=... scripts/run_tests.py` on the files that say `golden` or `frontend-*`: the one
  `run_tests.py` run, on the box). No Silicon: a `.vpr` that differs is listed with its reason, and the tests it
  belongs to are verified once with both binaries (at most 12 jobs).
- **Expected, from the notes:** `#pragma GCC diagnostic` is accepted (`tests/scalar/negative/
  reject_pragma_gcc_diagnostic.c`, `tests/il/m3/p3d_diag_pragmas.cpp`; record 0017 item 2; `verifying.adoc`);
  walker goldens that hold EDG's stderr; IL facts after `e88c89dc43`, `688bc21c9d`, `5177d83d23` (record 0018),
  `8433d662c4`; what T-U adds. **Every other difference is explained by a named upstream or fork commit or is a
  finding.** A must-fail test that would verify, or a rejection that vanishes with no named commit, blocks the
  session's acceptance and goes to the owner at once.
- **Probe rows** (an uncommitted patch in the lane, after `probe-edits.patch`'s model; never committed): session 1,
  `RAF_FIRST_DECLARATION` on `predicate` and `pure`: which tests and page examples change (Q's flips), and R's
  check: the three `decltype` tests and the page example give EDG's error at their line; sessions 2 and 3, a reader
  that refuses on any event and on any reported attribute, and `--diag_error` for I's number: which tests change.
- **Output:** `internal/notes/m5b.md`: "What the pin move changes" (each test, golden, page and record item with its
  reason and whether its `expect:` line would change), "What upstream changed for cerastes" (T-U), "Owed by the pin
  move" (each part's cerastes side, the record amendments' drafts, the open audit findings with homes, audit B's
  missing tests of `internal/notes/m5.md` line 11). The lane and its baseline outputs stay on the box between
  sessions, named in the handoff with this reason; session 3's close removes them unless the pin move is next.

## 6. Ensemble

| Agent | Sessions | Task and files |
|---|---|---|
| **orchestrator** (Opus, `xhigh`) | all | the state log; briefings; the git steps of §0 and "Landing"; `internal/pending/m5b/record-drafts.md` (each rule as built, one paragraph, before its commits are assembled); the verdict on every table and on Part E's lists; `internal/notes/m5b.md`'s frame, the status entry, the handoff, `plan.md`'s row, the questions; every commit to `m5b` |
| **edg-fork-m** (an edg-backend instance, Sonnet) | 1 to 3 (fresh each) | `m5b-fork`: the merge, `merge-resolutions.md`, the assembly, the suites on the box (`~/cerastes-m5b/edg-suites`), `cmp_run.py`'s check, the 32-bit measure |
| **edg-fork-r, -q, -p, -a, -i, -o, -c** (edg-backend instances, Sonnet) | one per part | its lane worktree and branch: the table, the code, the tests, the note and `ext_intf.rst`, its paragraphs for `internal/pending/m5b/upstream-sections.md`; a native stock build in `$S/<lane>/stock`; -p also Part U's files under `internal/edg_bugs/` |
| **edg-box** (an edg-backend instance, Sonnet) | 1 to 3 | Part E: the lane `~/cerastes-m5b/base`, the container, the two builds, the comparisons, the probe rows; no repository file |
| **il-analyst** (Sonnet) | 1 to 3 | T-U; the probe pairs; the three-compiler comparison; T-A's IL column (session 2); the reason of each walker and IL difference of Part E |
| **soundness-auditor** (Fable, `xhigh`; a fresh instance per round) | all | Audits M1, M2, R, Q; P, A, I; O, C; read only, on the lane's worktree or a detached one the orchestrator cuts |
| **advisor** (Fable; only the orchestrator calls it) | all | checkpoints: the rules as the tables revised them, before a part's commits are assembled; the three cases if no fix (1002); before the fork's `cerastes` moves; before each close |

Every agent: its files only; a state file; each report also to `$S/<role>-report-<n>.md`; no advisor calls; a box
run is waited for by bounded foreground calls that look for `run.sh`'s `done` file (a call ends at ten minutes, a
suite run takes eleven or more), no background waiters; replaced at about 350k tokens from its state file. The
fork agents commit on their own lane branches; edg-fork-m alone commits on `cerastes-m5b` (the merge, the
fix-ups, the assembly); only the orchestrator moves `cerastes`. No test-mutator: the fork's tests are the lanes',
and each is proved by failing on its parent.

## 7. Test budget

| Run | When | Passes when |
|---|---|---|
| each fork commit's tests on its parent and on itself (native `cpfe`, `sft2.py`'s way) | per commit, and again after the assembly | fails, then passes |
| Run U: unmodified upstream, two 64-bit configurations, six suites, on the box | session 1 (and session 3 if it merges) | `edgy` exits 0; `cmp_run.py` agrees with `edgy` |
| Run M: the merge | session 1 | Run U's differences and R1's three cases only |
| Run T: the assembled tip | each session; once more after each audit fix that changes fork code (at most two) | Run U's differences only |
| the 32-bit measure (`changes/GH`) | session 3's close | counted, not judged |
| Part E's comparisons and its one `run_tests.py` run, on the box | at the merge (session 1) and at each session's tip | every difference explained or a finding |
| the three-compiler comparison with the tip's stock `cpfe` | session 1 | no new difference, or a finding |

No `scripts/check.sh` in sessions 1 to 3: no cerastes code changes. The pin move runs the full check.

## 8. Questions, stop rules, the time rule

- **The advisor settles:** a table's outcome inside §2's rule; a message's wording; a test attribute's name; 1002's
  re-recording; a should-fix item's home. Logged in `internal/questions.md` from 1010, for review.
- **The owner's, the moment they block** (a push notification, the question in text, a 15-minute timer, then the
  fail-closed default; never the dialog): a conflict whose resolution would change what a fork rule means (default:
  the fork's rule as it was); a suite difference that is neither Run U's nor explained by a commit (default: the
  tip does not land); a part that needs an IL layout change (default: the variant without one, else the part is
  left with its note); Part O past three times its measured cost (default: stop the part); a recording that
  changes for any reason but two (default: unchanged): R1's three under 1002, and a fix-up of rule M whose cause is
  a named upstream commit, each listed for Audit M2; anything that would change a cerastes `expect:` line (never in
  these sessions).
- **Stop rules.** The box is taken by another session's full check, or down, for more than two hours at a session's
  end: the series stays on `cerastes-m5b`, the fork's `cerastes` does not move, the next session starts with the
  suites. A finding of Audit M1 or M2 through which a wrong program could verify at a future pin: fixed in the fork
  now, or written as a named refusal owed by the pin move; the tip is not called eligible for the pin without one
  of the two. Never: a rebase or force in the fork; a push; an upstream issue; an edit in another session's
  worktree, lane or container.
- **Time.** Close at the first split point after about 10 hours, or after a compaction; never start a part after a
  compaction. The row was one session in `plan.md`; this plan is three fork sessions (likely four) and the pin move
  (one, likely two). Each status entry gives sessions used against planned; at eight used, ask the owner.

## 9. Acceptance and verification

**Session 1:** the local `cerastes` = the merge, its fix-ups, R and Q, and the owner asked to push; Run T shows Run
U's differences only; Audits M1, M2, R and Q passed or their open items pinned with homes; `f6ef17b29e` and
`0fb5ec0fc8` are ancestors of the tip (`git merge-base --is-ancestor`); Part E's lists in `internal/notes/m5b.md`
with Q's and R's flips; `record-drafts.md`; the clone's own checkout and `m4.7-fork` untouched (`git status`,
`git worktree list`). **Session 2:** P, A, I landed the same way; Part U's files. **Session 3:** O and C landed;
the 32-bit counts; the final Part E; `internal/notes/m5b.md` ready for the pin move's planning. **Every session:**
no attribution trailer on any fork commit (`git log --format=%B`); the cleanup on this workstation and the box
(processes, containers, zombies before and after, disk; what stays is named); the status entry (60 lines at most),
the handoff (250 lines at most), the owner asked to merge `m5b` into `main` (documents only).

**The whole, end to end:** a clean build of the fork's tip and the six suites in both 64-bit configurations on the
box give exactly upstream's own differences; each new test fails at its commit's parent; cerastes built against the
tip differs from the pin's build only as `internal/notes/m5b.md` lists.

## 10. After approval: this planning session's close

This file saved as `.claude/plans/m5b-edg-fork.md` and the cold read's report as
`internal/pending/m5b/planning/cold-read.md`; `internal/questions.md`, "The planning of M5b" (1000 to 1009);
`internal/notes/m5b.md` with "The planning's facts" (F1 to F4) and its row in `internal/notes/README.md`; `plan.md`
(M5b's row and M5's "Sessions" sentence; a row 11, "M5b's pin move", in M4's order, which M4.8 and S10 need; within
45 KB); `internal/handoff.md` rewritten within 250 lines; the status entry with the orchestrator's start-up
reading; one planning commit on `main` (documents only, no attribution trailer); then `git worktree add
.claude/worktrees/m5b -b m5b main`. The owner starts session 1 there: `claude --agent orchestrator --model opus
--effort xhigh`, first message `M5b, session 1 (.claude/plans/m5b-edg-fork.md)`.
