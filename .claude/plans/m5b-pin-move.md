# M5b's pin move: the EDG pin to the merged fork, with cerastes's side of the fork's rules (one session, likely two): plan

Planned 2026-12-25 from `main` (`cac04e8c37`) and approved by the owner the same day; read only: nothing was built or run. Repository copy:
`.claude/plans/m5b-pin-move.md`, on the branch `m5b`. **It runs after S14 and S15 are in `main`** (the owner, 1041).

## Context

**Why.** M5b's fork half is done (three sessions, 2026-12-22/24): the fork's `cerastes` is `9a224d16f2`, on GitHub, and
holds upstream `main` of 2026-12-23 (`6c9d69db9f`, still upstream's tip on 2026-12-25) and every fork rule M5b owed.
cerastes still pins `c8a18a5c47`. This row moves the pin and builds cerastes's side of each rule. **The tip is unsound for
cerastes without three things, which land in the same commit as the pin** (`internal/notes/m5b.md`, "Owed by the pin
move" 1, 14 and 15): a refusal of `#pragma GCC ivdep` (the merged front end accepts it in silence and g++ honours it), the
reader of the fork's preprocessing events, and the match of every written attribute against the IL.

**What a user gets.**
- **Wrong verifications closed:** a pragma that changes the binary (`GCC ivdep`, and by the closed list `GCC target`,
  `optimize`, `visibility` and every later one); an attribute that the front end drops and a compiler applies (about thirty
  positions; `sizeof(int __attribute__((mode(__QI__))))` is 1 for EDG and gcc, 4 for clang, accepted today); a typedef
  declared again with another contract inside its type (744); `predicate` or `pure` that first appears on a later declaration.
- **Newly accepted:** `#pragma GCC diagnostic`; in C, a contract that names a structure completed later (745); vlibc's
  `abs`, `labs`, `llabs`, `strncpy`, `strncmp` with their `vlibc_` twins.
- **EDG's own error in place of cerastes's,** at the same line, for some refusals (the flips of §1).

**The owner's answers at this planning** (2026-12-25; `internal/questions.md`, "The planning of M5b's pin move"):
- **1037** Pragmas: a **closed list** of accepted ones; every other pragma of a verified file is refused (§2, G).
- **1038** `__COUNTER__` and `_Pragma` in a program's own file stay refused, outside annotations too; the events are a
  second net. No `expect:` line changes for it. Accepting them outside annotations: M8.
- **1039** The 17 known `expect:` changes are approved now, each only as §1 lists it; whatever else the comparison finds
  is one question after Step 0, and only those tests wait.
- **1040** His answers 842 (b) and 1210 (b) get a row of their own, **S18** (not this row). 1421 (b) is S14 session 2's.
- **1041** "You execute after S14 and S15 are merged. Plan the comparison as the first step, not as a result."

**Settled by the planner, for his review** (each fails closed or has no soundness content):
- **1042** The type-transforming builtins that the merge accepts outside templates (`__remove_pointer(int*) x = 0;`) are
  refused by name, home M5.0 (type traits): no consumer in M4; never accepted at the old pin.
- **1043** EDG's own diagnostic pragmas are refused wherever they stand, a system header too ("Owed" 17: the pragma
  outlives its header); no header of the toolchains holds one.
- **1044** Every new net is a **last gate**: it reports only in a run that has no other report (the pattern of
  `report_program_macros_in_protected_files`, `src/backend/macro_channel.h`). So no rejected test's `expect:` lines can
  change by it, and "one report each" ("Owed" 23) holds by construction.
- **1045** No new record number (1005 stands): amendments of 0001, 0006, 0007, 0011, 0017, 0074, 0076.
- **1046** The planning's commit is on `m5b`, not on `main`: S14's session 2 and S15's planning are live on their branches.
- **1047** Fable (1401): the advisor reads §2's G and V as record text before Commit R; Audit V in session 1; Audit T
  (vlibc's trusted contracts) in session 2. Everything else Opus.
- **1048** Upstream is not merged again in this row (1001). If `edgcpp/main` has moved at the start, the handoff says so.
- **1049** `vlibc_` twins for `<ctype.h>` ("Owed" 22) and contracts on `vlibc_isdigit` (1030) are a later vlibc session's.

**What the planning found.**
- **The tree moved since the last rehearsal** (`788cb96544`, 2026-12-24): 874 test files added, 9 changed, 5 deleted;
  207 files under `src/`, `include/`, `scripts/` changed; S14's session 2 and S15 come on top. So the comparison is Step 0.
- **The 17 files exist with the `expect:` lines the notes name** (read on `main` today).
- **Carriers that exist.** `src/driver/two_readings.cpp` splits each reading's preprocessed output into tokens, a `#`
  line that is no line marker as one `directive` token with its file and line. `src/backend/register_attributes.cpp`
  replaces seven of EDG's pragma handlers through `function_pointers` (record 0076 item 8). `encode.cpp` has
  `allowed_attribute_name` and `check_attributes` (0011 item 7). No verified test holds a pragma but `push_macro`,
  `pop_macro` and `mark`; three verified tests hold `_Pragma` or `__COUNTER__`, all inside comments or strings.
- **The rehearsal's tools and its reader as a probe:** `internal/pending/m5b/s3/part-e/` (`row.sh`, `step.sh`;
  `lists-final.tar.xz`: `scripts/`, with `probe-rows.diff`, rows Pc and A under `CERASTES_PROBE`, and the lists of the
  final run). Its report: `internal/pending/m5b/s3/reports/edg-box-report-2.md`.
- vlibc: clone `/home/matt/Documents/cerastes/vlibc` (`main` `3e4dd7b`), worktree `/home/matt/Documents/cerastes/vlibc-more`
  (`more-functions` `3d992b4`); cerastes branch `vlibc-more` (`1362c7eb`, two commits, cut from `37b53ac6`).

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b && claude --agent orchestrator
  --model opus --effort xhigh`, first message `M5b's pin move, session 1, from Step 0 (.claude/plans/m5b-pin-move.md)`.
- **Start condition:** `main` holds S14's close and S15's. If not, stop and tell the owner. Then `git -C <W> merge main`
  (never a rebase; `handoff.md`: `main`'s text with §7's passages put back; `status.md`: every entry; `plan.md`: each
  side's rows).
- **Worktree** `W` = `.claude/worktrees/m5b`, branch `m5b`. It has no submodules and no usable build: `git -C W submodule
  update --init --reference` against the main checkout's modules, then `scripts/bootstrap.sh`. Session directory
  `S = build/m5b/p<k>`; builds under `flock build/m5b/build.lock`; kept reports in `internal/pending/m5b/p<k>/`.
  **Never `cd` into a worktree:** `git -C`, absolute paths.
- **The fork:** clone `C` = `/home/matt/Documents/cerastes/edg-compiler` (its own checkout is the owner's). The tip's
  tree for Step 0 is the existing worktree `.claude/worktrees/m5b-fork` (`cerastes-m5b` = `9a224d16f2`), read only. First:
  `git -C C ls-remote cerastes-verifier refs/heads/cerastes` gives `9a224d16f2` (else the owner pushes first), and
  `git ls-remote https://github.com/edgcpp/compiler refs/heads/main` (1048). **No fork commit in this row: a need for an
  EDG change is a stop.**
- **Tools:** edg-backend-E unpacks `lists-final.tar.xz` to `S/tools/` and sets this worktree's paths; from
  `internal/pending/s14/s1/tools/` (or S15's newer copies): `baseline.sh`, `sidecut.sh`, `land.sh`, `rejtexts.py`,
  `static-stages.sh`, `memrun`, the watchdog; slice `cerastes-m5b.slice`.
- **Machines:** the handoff's §4 binds. Count other live sessions first (`pgrep -af 'agent orchestrator'`).
- **Read at start** (about 115 KB): this plan; `internal/handoff.md`; `internal/notes/m5b.md`, "What the pin move changes"
  and "Owed by the pin move"; `internal/pending/m5b/record-drafts.md`. To the briefings only: the notes' table T-U and
  "Open audit findings"; `internal/pending/m5b/upstream-sections.md`, "Session 2" (P, A2) and "Session 3" (N);
  `git show vlibc-more:internal/notes/vlibc-more.md` §1; records 0011 items 4 and 7, 0017 item 2, 0074 items 13, 16, 18,
  0076 items 8 and 12; `tests/README.md`.

## 1. Scope, with each part's consumer

| Part | What | Consumer ("Owed" items) |
|---|---|---|
| **E** | the comparison: cerastes at the old pin against cerastes built on the tip, every difference with its cause | 1041; the flips |
| **R** | the rule texts filed: drafts 2 to 8 and 10 to 13 of `record-drafts.md`, and §2's G and V | 1005 |
| **N** | the pin `third_party/edg` = `9a224d16f2`, the feature-macro guards, record 0001's entry | 579, 1001 |
| **G** | pragmas: the closed list; EDG's diagnostic pragmas anywhere; `GCC diagnostic` accepted | 1, 4, 17 |
| **V** | the events' reader; the attribute events against the IL | 14, 15, 23 |
| **F** | the flags: first declaration (Q), the typedef rule's guard (744), incomplete place operands (745) | 6, 12, 13 |
| **T** | owed tests and the by-name refusal of 1042 | 8 to 11, 16, 20, the findings' tests |
| **L** | vlibc's five functions and the pin `third_party/vlibc` | 19 (1028, 1029) |
| **D** | pages, the error numbers, the records' "As built", the upstream draft's sections, the close | 3, 18; invariant 8 |

"Owed" 7 is done (question 1010); 21 and 23 are met by Step 0 and 1044; 22 is 1049.

**Flips approved (1039), each only with exactly this outcome at Step 0; any other changed `expect:` line is a stop.**

| File | From | To |
|---|---|---|
| `tests/scalar/negative/reject_pragma_gcc_diagnostic.c` | `rejected unrecognized_gcc_pragma` @ L8, L13 | `verified`; it leaves `negative/` |
| `tests/il/m3/p3d_diag_pragmas.cpp` | six warnings | without `unrecognized_gcc_pragma` @ L17 |
| `tests/memory/negative/reject_qualified_pointer_init.c`, `_arg.c` | `rejected cerastes-unsupported_expression` @ L13, L18 | EDG's `bad_initializer_type`, `incompatible_param`, same lines |
| `tests/annotations/negative/generic_lambda_pack_in_template_contract.cpp` | four errors @ L12 | without `expansion_contains_no_packs` |
| `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp`; `doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp` | `cerastes-annotation_substitution_error` | `bad_attribute_template_substitution`, same line; the other lines stay |
| `tests/annotations/negative/lemma_reject_unanchored_hand_assert_{deprecated,extension}.c`, `_extern_c.cpp` | `rejected cerastes-ghost` | `spec_only_not_alone`, same line |
| `tests/annotations/negative/lemma_reject_call_in_code_before_lemma.c`, `lemma_reject_call_later_lemma.c` | `rejected cerastes-ghost` @ L16, L18 | `spec_only_redeclares`, same line; the warnings as Step 0 shows them |
| `tests/memory/fnptr_typedef_repeated.c` | `verified` | EDG's #3607 @ L12; it moves to `negative/` (**a must-verify lost:** 744's rule) |
| `tests/memory/negative/fnptr_typedef_repeated_plain_first.c`, `_requires.c` | `error check` @ L18, `error precondition` @ L25 | #3607 @ L12 |

Also listed, on older answers: `tests/annotations/negative/fn_type_contract_owns_incomplete.c` (`frontend-error
incomplete_type_not_allowed` @ L12) becomes a program that verifies, with Commit 2 (745 (b)); the three vlibc tests of
1029, with Commit 4. **If S15 has changed one of these files,** its new line is the base and the change goes into Step 0's
question. A new test's own `expect:` line may be corrected after its first run (question 160).

**Not built** (each keeps today's outcome; home M8 unless said): `__COUNTER__` and `_Pragma` of an own file outside
annotations (1038); `GCC unroll`, `GCC novector` and every pragma off the list; the builtins of 1042 (M5.0); a member of a
structure completed later, and 745 in C++ (1019); a new upstream merge (1048); the `<ctype.h>` twins (1049); a fork
change of any kind; CI's red tests of the handoff's §1 (M4.8's planning); 842 (b) and 1210 (b) (S18).

## 2. Rule texts (filed as Commit R; revised only by the tables and the audits)

**G. Pragmas** (amends 0017 item 2; 0011 item 4 points to it).
1. **Accepted, by name.** A live `#pragma` line of a verified file is accepted only when it is `once`; `mark` to the end
   of its line (0074 item 18's rules stand); `push_macro("NAME")` or `pop_macro("NAME")` (0011 item 4's rule for the
   operand stands); or `GCC diagnostic` with `push`, `pop`, or `ignored`, `warning` or `error` and one string literal
   (table T-G). Every other live pragma is refused at its line, through the printing path of 0076 item 8's pragma
   refusals: "a `#pragma <words>`: cerastes accepts only the pragmas that are known to leave the program's meaning alone
   (`once`, `mark`, `push_macro`, `pop_macro`, `GCC diagnostic`)".
2. **Who reports.** What EDG rejects itself (#161, #1675, `clang diagnostic` among them) and what has a refusal of its
   own (`weak`, `redefine_extname`, `pack`, `ident`, `GCC system_header`, EDG's diagnostic pragmas) keeps its report; the
   list is a last gate (1044).
3. **The carrier is not EDG's handlers or the IL:** a `GCC ivdep` that an annotation separates from its loop reaches
   neither (#607 at most; annotation, pragma, loop: nothing at all). Table T-P chooses, in this order: (i) the `#` lines
   of the annotated reading's output in `two_readings.cpp` that stand in a verified file (live lines only); (ii) the scan
   of the file's text (`pp_scan.cpp`), which cannot tell a skipped group and so would refuse `#ifdef _MSC_VER` blocks:
   taken only with the owner told. A pragma in a skipped group is not judged.
4. **`_Pragma`** in a verified file stays refused whole (1038), so the list judges none. A system file's pragmas are the
   platform's, but for item 5.
5. **EDG's own diagnostic pragmas** (`diag_suppress`, `diag_remark`, `diag_warning`, `diag_error`, `diag_once`,
   `diag_default`, `diagnostic`) are refused wherever the front end runs one (1043): the file filter of `encode.cpp`'s
   block goes; a pragma in a system file is reported at the `#include` of a verified file that reaches it (invariant 7).

**V. The fork's events** (amends 0074 item 18 and 0011 items 4 and 7; drafts 6, 8, 12).
1. cerastes calls `request_preprocessing_events()` before the front end runs, in every mode, and reads the list in
   `back_end()` in verify mode only (the walker's goldens do not change). A kind the reader does not know is an internal
   error (exit 3) that names it.
2. **`__COUNTER__` and pragma operators.** Accepted is an event that the program's text had no part in; table T-E fixes
   the form from the events' fields. Expected: its chain is not empty and every macro in it is defined in a system file.
   An event with a macro of `<cerastes.h>` in its chain is refused as "inside an annotation"; one with a macro of a
   verified file, of vlibc or of the command line in its chain, or with an empty chain at a position of a verified file,
   as the program's own, with today's tag and wording, at the outermost position that lies in a verified file. Last gate.
   **Not from the IL's macro invocation records** (draft 6). **What no event shows** (an annotation that prevents an
   expansion) is question 1020's comparison, which stays as it is; `internal/pending/m5b/s2/probes/audit-pa/rev1.c`
   becomes a test of it.
3. **Attributes.** An `ppek_unregistered_attribute` event at a position of a verified file is accepted when (a) its
   name is on 0011 item 7's list (`allowed_attribute_name`; no namespace or `gnu`), wherever it stands; or (b)
   `check_attributes` visited and accepted an IL entry of the same name at the same whole position: `seq`, `column`,
   `orig_seq` and `orig_column`, all four (on two a dropped `alignas(16)` in a macro's argument hides behind
   `cerastes::requires`). Any other is refused at the event: `unsupported_attribute`, or `unrecognized_attribute` by
   its kind, "an attribute that the front end drops here, or that cerastes does not read". Last gate. An entry that
   `check_attributes` never visits (a `using` declaration's, a `using` directive's, a namespace's) accepts nothing.
4. **Why sound.** The trusted base grows by the fork's list: an event is raised where the counter increments, where a
   pragma operator runs and where an attribute is scanned, so no paste, `-D` macro or second lexing goes around it; an
   event too many refuses, one too few is not known in cerastes's modes. Audit V reads that code, the chains' storage
   (`edb71fd4c7..67a4eb8498`, which no auditor has read) first.

**F. The flags.**
1. `RAF_FIRST_DECLARATION` on `predicate` and `pure` (draft 2): a mark that first appears on a later declaration is EDG's
   error at the attribute. cerastes's configuration also refuses a mark between a template's definition and its first
   instantiation.
2. Guards (`#error`, as the two in `register_attributes.cpp`): `EDG_PREPROCESSING_EVENTS`,
   `EDG_FIRST_DECLARATION_ATTRIBUTES`, `EDG_TYPEDEF_REDECLARATION_ATTRIBUTES`, `EDG_INCOMPLETE_PLACE_OPERAND_ATTRIBUTES`.
3. `RAF_INCOMPLETE_PLACE_OPERANDS` on `requires`, `ensures` and `decreases` (draft 5): in C, `*p` of a structure
   completed later may be passed to `cerastes_owns` and its kind. Table T-F: the Viper is that of the same contract
   written after the structure.

| Table | Question | Expected; else |
|---|---|---|
| **T-G** (il-analyst, before Commit 1's code; 45 min) | at the tip, does any form of `#pragma GCC diagnostic` change the severity of an EDG diagnostic, above all of those `verify_main.cpp` raises with `--diag_error`? From `gcc_pragma`'s code and one probe per raised number | none (the notes' `p13`); else `GCC diagnostic` leaves the list, its test stays `rejected` under the new text, and that line goes to the owner |
| **T-P** (il-analyst with edg-backend-G; 60 min) | does carrier (i) show every live pragma of a verified file, once, with its line: after a `#line`, in an own header, written `# pragma`, `%:pragma`, with a splice, in a macro's argument, left by a `_Pragma`? And do gcc 16 or clang 21 expand macros in the words of a listed pragma (`M4.6` session 11's comparison tools) | yes; no expansion. A listed pragma whose words name a macro defined there is refused. If (i) drops a line: (ii), counsel, the owner told |
| **T-E** (il-analyst; 60 min) | each class of event (position's file class by each chain member's definition class) over the corpus and the probes of `internal/pending/m5b/s2/` against today's outcome | V2's form refuses no verified or `error` test and accepts no program that today's rules refuse; else the form is narrowed (fail closed) and counsel told |
| **T-A** (il-analyst; 45 min) | the own-file attribute events of every verified and `error` test without an accepted entry under V3 | none (the rehearsal's row A); one that exists is a stop: it would flip |
| **T-B** (il-analyst; 30 min) | which builtin names `06d634f299` accepts as type specifiers, and what the IL keeps of one | a typeref the encoder can refuse; else the refusal reads the file's identifiers (`pp_identifiers`) |
| **T-F** (il-analyst, before Commit 2; 30 min) | 745's contract written before and after the structure: Viper and listing | equal but for positions; else the encoder's difference is found before the flag is set |

## 3. The sessions

**Step 0: the comparison** (Part E; no repository file changes). *edg-backend-E:* the baseline of `m5b` at the old pin
(`build/`); a second build of the same sources on the tip (`CERASTES_EDG_SRC=<m5b-fork> scripts/bootstrap.sh
--build-only`, `build/override/`; `edg-tree.stamp` names `9a224d16f2`); then, with the rehearsal's scripts: every `.vpr`
and map (`regen_vpr.py`, `vprdiff.py --strict-new`), the rejection corpus with raw texts, the other rejected and
front-end runs, the walker listing of every test and example, the walker oracle, the two readings, the `golden` and
`frontend-*` files through `run_tests.py`, the probes; then the probe rows Pc and A (`probe-rows.diff`, brought to this
tree) and rows for the two flags. No Silicon but for a test whose `.vpr` differs. *il-analyst:* the cause of every
difference, from T-U. *The orchestrator:* `S/comparison.md`, one line per difference: what, cause (a named commit),
whether an `expect:` line changes; then **Audit C (Opus, 60 min):** no must-fail test verifies at the tip, no rejection
vanishes without a named commit, the list of flips is complete. **Then one question to the owner** with every flip
outside §1's list (push, text; an `expect:` line waits for his word, the rest goes on). `internal/notes/m5b.md`, "What
the pin move changes", is replaced by this table (a documents commit; split point).

**Commit R** (documents): the drafts filed in their records with "filed" marked in `record-drafts.md`; §2's G and V
after **the advisor's read (Fable; the row's one advisor call)**. Written while Step 0 runs.

**Commit 1: the pin, with Parts G and V** (one commit: the tip is not pinned without them).
- *edg-backend-E:* `third_party/edg`, `scripts/edg_tree.py check`, record 0001's entry, the guards (F2), any switch the
  tip's new enumerators need; `internal/il-inventory.md`.
- *edg-backend-G* (holds `encode.cpp`, `register_attributes.cpp`, `src/driver/`): G as T-P and T-G decide, its item 5
  too; V3's accepted set out of `check_attributes`.
- *edg-backend-V* (new `src/backend/pp_events.{h,cpp}`, `back_end.cpp`, `macro_channel.cpp`): V1, V2, the list handed
  to V3; a self-test hook that prints the events (`--cerastes_verify_selftest=`, as 0011 item 13's).
- *test-mutator:* the flips; **must-fail:** `GCC ivdep` before a loop, with `CERASTES_INVARIANT` between in both
  orders, through `_Pragma`, in a macro; `GCC target`, `optimize`, `visibility`, `unroll`, `novector`, `STDC
  FP_CONTRACT`; a diagnostic pragma in an included system-style header; each dropped position of draft 8 (file,
  namespace and class scope, before `static_assert`, `using enum`, `extern "C"`, a tag without a declarator, a type-id
  under `sizeof`, in a cast and a compound literal, `(void)`, `using` declarations and directives, namespaces),
  `sizeof(int __attribute__((mode(__QI__))))`, `using T = int * alignas(16);`, `alignas(16)` beside
  `cerastes::requires` in a macro's argument; `__COUNTER__` and `_Pragma` formed by a paste, by `-D`, inside each
  annotation macro; `rev1.c`. **Must-verify:** `GCC diagnostic push`, `ignored`, `pop`; `once` in a header; an unknown
  pragma in a skipped group; `[[maybe_unused]]` in a dropped position; `noreturn` on a function; a libc++ header whose
  own macros run `_Pragma`.
- *The orchestrator:* `verifying.adoc` (pragmas, attributes), `annotations.adoc` (the six error numbers, +22),
  `error-messages.adoc`, record 0017 item 2, record 0076's "Known limit (question 744)" out.
- *Proofs:* the regeneration on the final cut equals Step 0's tip list (no `.vpr` differs but the six of
  `fnptr_typedef_repeated*`); the rejection corpus differs from Step 0's by the flips and the new tests only, raw texts
  compared; each new and flipped test at its line in both modes.
- **Audit V (Fable, `xhigh`, 120 min; session 1's one):** V4's reading of the fork; an event that is missing or
  classed as the platform's when the program had a part; a dropped attribute behind an accepted entry; the last gate (a
  report that is later dropped, a warning counted as a report). **Audit G (Opus, 60 min):** a live pragma the carrier
  does not see; macro expansion in a pragma's words; T-G's verdict.

**Commit 2: Part F.** *edg-backend-G:* the two flags. *test-mutator:* must-fail: a mark first on a later declaration
and on a definition after a plain declaration (C, C++), between a template and its instantiation; a typedef declared
again with a contract that differs behind a pointer, a parameter, a result; a structure never completed; a member before
the completion. Must-verify: the mark repeated and left out later; two spellings of one typedef; 745's program (the
flip), a structure that only the body completes pinned at what it gives; two files. *Pages:* `annotations.adoc`.
**Audit F (Opus, 45 min).**

**Commit 3: Part T.** *edg-backend-G:* 1042's refusal (T-B). *test-mutator:* its four forms and `__remove_extent(int[n++])`;
"Owed" 9 (the temporary whose destructor forbids constant evaluation), 10 (`internal/notes/m5.md`, "Templates [M2 audit
B]": the lost `operator=` test, the two overload tests, the never-instantiated templates), 11 (`auto [a, b] = s;`), 16
(each prefix of draft 7 on a hand-written lemma, both languages); a ghost write in a statement expression that a
`constexpr` local or a `static_assert` reads; the concept with a lambda and the concept-ids of "Open audit findings".
**Audit (Opus, 30 min)** of 1042's refusal only; the rest is tests.

**Commit 4: Part L.** *edg-backend-E:* merge the branch `vlibc-more` into `m5b`; fast-forward vlibc's `main` to
`more-functions` in its clone, **ask the owner at once to push vlibc** (`git -C /home/matt/Documents/cerastes/vlibc push
origin main`); `third_party/vlibc`; `scripts/vlibc_tree.py check`. *test-mutator:* `trusted_contracts.txt` (twelve
lines), the three tests of 1029. *The orchestrator:* record 0075 item 14's macOS paragraph, `verifying.adoc`,
`annotations.adoc`, `m8.md`. **Audit T (Fable, 90 min; session 2's one):** the twelve trusted lines against C23 and the
fortify argument; that the rewritten tests still pin 0046 item 7. Without the owner's push the commit waits in a side
tree and the handoff names it.

**Part D and the close:** the records' "As built"; `internal/pending/m5b/upstream-sections.md` into
`internal/upstream/attribute-registration.md`; `internal/notes/m5b.md` cut to what M5 and M8 read ("Open audit
findings", "For M8's list", "Owed by M5"); `plan.md`'s row 11 and `internal/notes/done.md`; the worktree `m5b-fork`, the
branch `vlibc-more` and vlibc's worktree removed. **The full check** once, after the last code change: propose a joint
one with any session that ends the same day; else the fastest machine by the handoff's §4, a lane of its own.

**Sessions:** 1: Step 0, Commit R, Commit 1. 2: Commits 2 to 4, the full check, the close. Split points: after Step 0's
table and after each commit. Sessions used against planned go into each status entry.

## 4. Ensemble (Fable twice a session at most, 1401)

- **The orchestrator** (Opus, `xhigh`): the comparison's table, the records, the pages, every briefing at spawn, every
  commit, `S/orchestrator-state.md`.
- **`advisor`** (Fable): one call, before Commit R. Refused for its limit: Opus reads, and the same read is owed.
- **`counsel`** (Opus): the checkpoints (after Step 0, before each commit, the close), the question batches, and the
  Sonnet agents' own calls (three an agent a part). Rule text, scope, an `expect:` line and anything unsound go back.
- **`soundness-auditor`**, fresh per round: Fable for V and T (no `model` on the call); `model: opus` for C, G, F, the
  refusal of Commit 3 and every re-read of a fix (30 min, its diff).
- **Sonnet, one owner per file:** edg-backend-E (Step 0, the pins, bootstrap, the full check, the box lane),
  edg-backend-G, edg-backend-V (files in §3), il-analyst (the six tables, the causes; no source file), test-mutator
  (`tests/`, the doc examples, `scripts/run_tests.py`'s tables). **No file under `src/vir`, `src/viper` or the lint
  changes: one that would is a stop.**
- Each agent: reports also to `S/<role>-report-<k>.md`, at most 40 lines back, a state file, replaced at about 350k
  tokens, stops what it starts. Local shares of the verifier runs: test-mutator 6, an auditor 2, the others 4 between
  them; one `run_tests.py` runner.

## 5. Test budget

| Run | When | Expected |
|---|---|---|
| Step 0's comparisons and probe rows (no Silicon) | once; again after a merge of `main` | every difference named |
| Silicon on the tests of a differing `.vpr`, both binaries | Step 0 | recorded |
| T-G, T-P, T-E, T-A, T-B, T-F | §2 | their tables |
| the proofs of Commits 1 to 4 (regeneration, rejection texts) | before each | as §3 |
| new and flipped tests through `run_tests.py`, once each | with their part | at their lines |
| `scripts/run_selftests.py` | before Commit 1 and the box | pass |
| `tests/vlibc` on the new vlibc pin; `test_vlibc_contracts.py` | Commit 4 | pass |
| `scripts/build_docs.sh`; `static-stages.sh`; `format.sh --check` | each commit with a page or code | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once, at the end | green |

No fork suites (no fork commit) and no other run. A test lost to the 300 s limit is run alone before a conclusion.

## 6. Questions, stop rules, acceptance, verification

Questions 1600 to 1649. `counsel` first; one that blocks goes to the owner at once by the handoff's §4 (push, text, the
15-minute timer; never the dialog; an existing `expect:` line always waits). **Stop and ask:** a flip outside §1; a
must-fail test that verifies at the tip; a verified or `error` test that a new net refuses; a `.vpr` that differs at the
tip beyond the six; an EDG change; an `inhale`; a change under `src/vir`, `src/viper` or the lint; anything of another
session's. A finding that fails closed and is open after three rounds is pinned with a home and committed.

**Acceptance.** Step 0's table with Audit C, and the owner's word for every flip outside §1. Commit R with the advisor's
read. **Commit 1:** the pin with G and V in one commit; every refusal with a must-verify and a must-fail test; the proofs;
Audits V and G passed. **Commits 2 to 4** as §3, their audits passed. The pages say what is refused and what is accepted;
the error numbers are the tip's. The full check green (or the joint one recorded as owed). Row 11 closed; the Fable
calls by name in each status entry; the cleanup per machine.

**End to end:** `git -C W submodule status` shows `9a224d16f2`; `build/cerastes verify` refuses a loop under `#pragma
GCC ivdep` and a file with `[[omp::directive(parallel)]];`, verifies `reject_pragma_gcc_diagnostic.c`'s program and
745's; the Viper of an untouched test (`tests/memory/own_list_loop_dispose.c`) is the old pin's byte for byte; `python3
scripts/run_tests.py tests/annotations tests/scalar/negative tests/vlibc` passes.

## 7. After approval: this planning session's close (documents only, on `m5b`; nothing pushed)

`git -C <W> merge --ff-only main`, then by absolute paths in `W`: this file as `.claude/plans/m5b-pin-move.md`;
`internal/questions.md`: "The planning of M5b's pin move" (1037 to 1049) and the owner's answers 842 (b), 1210 (b) and
1421 (b, with its `expect:` line) under their sessions, his words quoted; `internal/notes/s18.md` (the full texts of 842
and 1210 from the handoff's §8) and its line in `internal/notes/README.md`; `internal/notes/m5b.md` without "The
planning's facts" (F1 to F4: the fork sessions', in git); `plan.md`: row 11 "planned", a row 13 for S18 below row 12,
the order S14, S15, the pin move, within 45 KB; `internal/handoff.md` within 250 lines: §2 and §3 (S14's session 2 with
1421 (b); S15; this row's start; S18's planning; question numbers 1600 to 1649), §8 without the three answered
questions; the status entry with the start-up reading; one commit, no attribution trailer. **The pin move's passages in
the handoff** (to put back after a merge): the start command of §0, "M5b's pin move" in §3, S18 in §2. Then the main
checkout's uncommitted `internal/handoff.md` (the owner's three answers, by then quoted in `internal/questions.md`) is
restored, so that the fast-forwards of `s14` and `s15` into `main` go through. A memory note: a planning session plans a
comparison as the execution's first step and does not run it (the owner, 1041).
