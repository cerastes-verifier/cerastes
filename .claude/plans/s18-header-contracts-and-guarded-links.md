# S18: a header's contract uses nothing that the `.c` file sets (842), and a link read under a flag is opened under that flag (1210) (two sessions, likely three): plan

Planned 2026-12-25 on `s14` (`813b96edfc` = `main` `eb69d67dd5` + S14's session 2), beside S15's live session 1; read
only but for the spikes the owner allowed (1700). Repository copy: `.claude/plans/s18-header-contracts-and-guarded-links.md`,
on the branch `s18`. **It runs after the pin move's Commit 1 and S15's session 2 are in `main`** (the owner, 1704).

## Context

**Why.** Two repairs the owner asked for on 2026-12-25 (`internal/notes/s18.md`; a row of their own by 1040).
- **842 (b), unsound today.** A header's contract takes its meaning from what the `.c` file writes above the `#include`.
  Spike, on S14's build: `int cap(void) CERASTES_ENSURES(r, r == N);` in `h.h` verifies in `a.c` under `#define N 3` and
  in `b.c` under `#define N 4`. Question 841's rule (record 0076 item 8) refuses a file's own variables, functions,
  enumerators and constants there; macros, types, typedefs, aliases and C++ constants with external linkage pass.
- **1210 (b), fails closed.** Since S13 a read through a link (`n->next->value`) is opened by an inserted `unfold` in
  front of its whole statement. In `v = have && n->next->value > 0;` with the link written only under `have`, the link's
  value is arbitrary where `have` is false and may be another list `o`, which is then open when a written
  `CERASTES_UNFOLD` of `o` needs it closed: `permission` on a correct program that verified before S13.

**What a user gets.**
- **A wrong verification closed:** nothing that a `.c` file writes can change how a header of the program reads: no
  macro, type, typedef, alias, constant or using-directive of its own, directly or through what a header builds from
  it; and a header's contract may not own a structure that the `.c` file defines.
- **What a user may have to change** (each on the page with its way out):
  - a header configured by a `#define` above its `#include` is refused, with or without a contract in it (1717): an
    X-macro list (`#define X(...)`, `#include "list.def"`), a per-file value (`#define LOG_MODULE "net"` above
    `#include "log.h"`) and a single-header library (`#define FOO_IMPLEMENTATION`). The way out for each: a small header
    that holds the `#define` and then includes the other;
  - **a feature-test macro at the top of a `.c` file** that includes one of the program's headers (`#define
    _GNU_SOURCE`, `_POSIX_C_SOURCE`, `NDEBUG`) is refused (1721): it goes on the command line (`-D_GNU_SOURCE`) or into
    one header that every file includes first. A file that includes only system headers is untouched;
  - the opaque API whose contract owns the structure (`struct stack;` in the header, `cerastes_owns_block(s)` in its
    contract, the definition in `stack.c`) is refused (1718): the definition goes into a header, a private one that only
    `stack.c` includes is enough. A pointer that is only compared, copied or passed on stays accepted;
  - **includes first** (1720): a `.c` file with any code of its own above an include of one of the program's headers
    is refused at that code (a declaration, `using namespace std;`, an `extern "C" {` around the include, an `#undef`).
    A `#define` there is accepted if no file the run reads names or expands it. A data file included in
    the middle of a file (`#include "table.inc"` inside an initializer) is refused too: M8's narrower rule. No verified
    test has own text above such an include (a count over the 117 test files that include one).
- **Newly accepted:** the program of 1210, and the same read under `||` and `?:`.
- **What (b) of 1210 costs** (inherent in it; found by the Fable read): `int v = have && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(m));` with `m == n->next` verifies today, because the node is opened whatever `have`
  is, and is `permission` at the fold afterwards. The way out: no written fold (cerastes folds on demand), or the fold
  under the same `if`. No test or page has it; it is pinned and on the page.

**The owner's answers at this planning** (2026-12-25, the question dialogs):
- **1700** Spikes during planning: yes, 2 Silicon runs at a time.
- **1701** The Fable read of S13's whole diff (owed by 1202): now, beside the planning (its result: "The Fable read", below).
- **1702** 842's reach: **also what the contract reaches** (against "the contract's own text only" and "plus `-D` macros").
- **1703** The one flip: `tests/memory/negative/own_via_limit_unset_link_written_unfold.c` from `error permission @ L34`
  to `verified`, only if the repaired build gives exactly that; it leaves `negative/`.
- **1704** S18 runs after the pin move's Commit 1 and S15's session 2 (Commits 3 and 4) are in `main`.
- **1717** The macro rule holds for **every user header, always** (after the cold read broke the planner's narrowing to
  units with a header contract: a `#ifndef QUIET` around a header's only contract). Against "only headers a contract
  depends on": M8's narrower rule.
- **1718** An ownership atom or a predicate over a structure that the `.c` file defines is **refused** in a header's
  contract (against "keep accepting it, state it").
- **1721** A `#define` above the includes that a system header tests (`_GNU_SOURCE`) is **refused** (against "keep it
  trusted, as 672 (ii)"): the third cold read's pair, `PATH_MAX` under `#ifndef` in a header.

**Settled by the planner, for his review** (each fails closed or has no soundness content):
- **1711** Part H before Part U: the unsound one first.
- **1712** Part U guards chains only (item 18's prefixes). Not the root variable's own `unfold` (0071 item 6): an unset
  variable starts at `null`, and the freed-variable and unassigned-variable forms verify today (spikes `root_freed.c`,
  `p2_unassigned_root.c`); 3 existing programs change instead of about 17. Not a kept walk's head and step (0077 item
  10: `lower.cpp` about 10786 relies on the head's opening) and not the `unfold` before a hand-over (1421: the lint
  asks its exact text). A root face that a table or an audit finds: counsel, then M8 or a question.
- **1713** No new record number and no new tag: amendments of 0076 item 8 and 0073 item 18; both halves of Part H report
  `unsupported_annotation`. The macro half is reported in the primary file, as `static_header_named_by_macro.c` is
  today (L7, its `#define`), so no test expects a line in a header.
- **1714** `-D` macros, an include that differs per file, C against C++ and the options stay trusted and on the page
  (M8). The include form cannot be read from the IL: the front end records no guarded second include (spike `p1`: `h.h`'s
  only child is `<cerastes.h>` though it includes `g.h`).
- **1715** Fable (1401): the advisor reads §2 before Commit R; **Audit H, of the rule that carries the claim (H1),
  before Commit 1.** Every other round is Opus.
- **1719** From the cold reads, in §2's U: a `C` total in Viper only; the range of an `if` ends with its condition;
  later uses that relied on the opening are stated as a class.
- **1716** The planning's commit is on `s18`, cut from `s14`: `main` lacks S14's session 2 until tonight's joint check.
- **1720** Rule H is written as **what is accepted** above a `.c` file's last user-header include (includes, harmless
  defines), not as a list of what a contract may not use: the lists leaked at both cold reads. It refuses more than
  his answers named (any own code above such an include; a data include in mid-file), fails closed, and flips no
  verified test by the planning's count. The narrower rule: M8.

**What the planning found, and the cold reads:** `internal/pending/s18/planning/` (three Opus surveys, the spikes with
their README, three cold reads). In short: the macro invocation records are in the IL at the old pin
(`MACRO_INVOCATION_TREE_IN_IL`; `src/backend/macro_channel.cpp` reads them), `#ifdef N` leaves no record; 1210 is
record 0073 item 18, and Audit U of S13 had tried its cure by hand; 3 of the 55 chain programs change. **Each of the
three cold reads found ways through rule H** (five, three and four blocking faults); the rule was rewritten as what is
accepted after the second (1720), the third's four pairs are entered, and no fourth read was made: the advisor's read
and Audit H get all three reports as models, and a pair inside H4's claim that is found after Commit 1 is repaired
before the row closes.

**The Fable read of S13's diff** (1701, the read 1202 owed; `internal/pending/s18/planning/s13-fable-read.md`): **no
finding.** By reading, on `s14`'s tree: items 17 and 18 emit only `assert`, `fold`, `unfold` and `if`; no leak is hidden
(the leak rows stand behind every fold); an `unfold` of the wrong instance justifies no measure (the pinned termination
plugin read); `open_nodes` and the caps have no soundness content; no lint row whose loss Silicon would not notice. Not
determined: the caps under Silicon, and S14's `package` scripts under a predicate measure (outside S13's diff).
**For Part U it found what (b) costs** (confirmed by the spike `p4_written_fold.c`, which verifies today): a written
`CERASTES_FOLD` of the link's node after a read under a flag relies on today's unconditional opening and becomes
`permission` where the flag is false. No test or page has the form (a grep; T-U2 confirms). §2's U5 and the page say so.

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S18, session 1, from Step 0 (.claude/plans/s18-header-contracts-and-guarded-links.md)`.
- **Start condition:** `main` holds the pin move's Commit 1 (the pin with its Parts G and V) and S15's Commits 3 and 4.
  If not, stop and tell the owner. Then `git -C <W> merge main` (never a rebase; `handoff.md`: `main`'s text with §8's
  passages put back; `status.md`: every entry; `plan.md`: each side's rows).
- **Worktree** `W` = `.claude/worktrees/s18`, branch `s18`. No submodules and no build: `git -C W submodule update --init
  --reference` against the main checkout's modules, then `scripts/bootstrap.sh`. Session directory `S = build/s18/s<k>`;
  builds under `flock build/s18/build.lock`; kept reports in `internal/pending/s18/s<k>/`. **Never `cd` into a worktree.**
- **Tools:** edg-backend copies what is used from the newest of `internal/pending/s15/s*/tools/` (else
  `internal/pending/s14/s1/tools/`) to `S/tools/` with this worktree's paths and the slice `cerastes-s18.slice`:
  `baseline.sh`, `sidecut.sh`, `land.sh`, `rejtexts.py`, `static-stages.sh`, `memrun`, the watchdog; `unnest.py` as the
  model of Part U's inverse transform.
- **Machines:** the handoff's §4 binds. Count the live sessions first (`pgrep -af 'agent orchestrator'`); with another
  live here at most 6 verifier runs, each through `memrun`; the old computer for targeted runs, its load read first.
- **Read at start** (about 100 KB): this plan; `internal/handoff.md`; record 0076 item 8's paragraph "A contract that
  other files can read ..." with its "Still trusted" list; 0073 item 18 and "The lint" below it; 0011 item 4, "No program
  macro inside a trusted file". To the briefings only: `internal/pending/s18/planning/` (the surveys, the spikes);
  0071 item 6; 0077 item 10; 0067 items 1, 3 and 17 (the lint); `tests/README.md`.

## 1. Scope, with each part's consumer

Every form's consumer is the owner's row (842 (b) with 1702; 1210 (b) with 1703).

| Part | What | Session |
|---|---|---|
| **R** | §2 filed as "Amended by S18" in records 0076 and 0073, after the advisor's read | 1 |
| **H1** | §2's H1: what stands above the last user-header include (Commit 1) | 1 |
| **H2** | §2's H2: a structure the `.c` file defines, owned by a header's contract (Commit 2) | 1 |
| **U** | the condition in front of a chain's inserted `unfold` (Commit 3) | 2 |
| **D** | pages, "As built", the notes, the full check, the close | 2 |

**Beside the live sessions** (S15's sessions 3 to 5; the pin move's session 2). No function in common by the plans and
S15's live tree; Step 0 reads both again (`git -C <their worktree> diff HEAD`, their briefings) before a briefing is written.

| File | S18 edits | Theirs, near |
|---|---|---|
| `src/backend/encode.cpp` | H1: one call at the last gates (about 52855); H2: `contract_type`, `contract_expr`, `walk_contract_attribute`, `reject_private_names`, `reject_private_names_in_counts` (10921 to 11810; `contract_variable` only if T-H2 asks); U: `NodeAccess`, `note_chain`, `note_place`, `list_derefs`, `list_derefs_stmt`, `inserted_unfolds`, `insert_unfolds`, `switch_unfolds` (39570 to 39848), the sites at 41513 and 48091 | S15 session 2: `contract_variable`'s `named_` branch (landed before S18 starts); the pin move: the pragma filter above the last gates |
| `src/backend/il_query.{h,cpp}` | H1 and H2: the positions of the primary file's declarations and of a structure's definition (`collect_entry`, its maps) | nobody |
| `src/backend/macro_channel.{h,cpp}`, `src/backend/pp_scan.{h,cpp}` | H1: a new reporter beside `report_config_macro_reads` (the lines above the last user include, the `#define` names against the headers' tokens and the records) | the pin move's Commit 1 (both files; landed before) |
| `src/vir/vir.h`, `vir.cpp` | U: `Stmt::when`, `unfold_stmt`, a classifier of U2's conditions (`writes_local` exported) | S15: fields of `Stmt` beside `at_head` (both add) |
| `src/vir/check.cpp` | U: `stmt()`, the `Unfold` case (8737 to 8790) | S15: `frozen_rules`, `ro_*` |
| `src/vir/lower.cpp` | U: `inserted_unfold`, `guarded_unfold` (11607 to 11660) | S15: `freeze`, the exits, `ap_perm`, `range_perm` |
| `scripts/lint_viper.py`, `lint_mutate.py` | U: `chain_unfold_head`, `chain_unfold_problem`, `lint_list_blocks`; one new mutant class | S15: `lint_freezes` |

**A named check of Step 0:** S15's session 3 is planned "as session 2 for item 7's shapes", and session 2's
private-name exemption uses `array_of_integers`, which `contract_variable` calls: if S15's session 3 is live or still to
come, read its briefing for `contract_variable` and its helpers and agree the order with that session's handoff.

**Where both add:** `src/viper/selftest.cpp`'s include list (S18 takes the next free `selftest_cases<n>.inc` at its
start), `scripts/check.sh`'s two floors (left to the merge), `internal/questions.md`, `internal/notes/m8.md`, `plan.md`.

**The one approved flip (1703):** the pin of 1210, exactly as above. Every other changed `expect:` line is a stop.
`static_header_named_by_macro.c` keeps `rejected` @ L7 with its text: the macro half runs after 841's walk.

**Not built** (each keeps today's outcome; on the page; home M8): `-D` and `-U` macros in a header; an include that
differs per file, or its order; C against C++ and every option; `__INCLUDE_LEVEL__`; a contract written in the `.c` file
about that file's own things; the feature-test macros toward system headers (0011 item 4's list); Part U for the root
variable's own `unfold`, for a kept walk's head and step (0077 item 10), for the `unfold` before a hand-over (1421), and
for a condition that reads memory or a local written in the statement, `have = have && n->next->value > 0` among them
(pinned as it behaves). **Refused more widely than the hole needs** (1717, 1720; M8's narrower rule): a header without a
contract that a macro of the `.c` file configures; own code above the include of a header that no contract depends on;
a data include in mid-file.

## 2. Rule texts (filed as Commit R; revised only by the tables and the audits)

**H. A contract written in a user header uses nothing that the primary file sets** (amends 0076 item 8 and its
"Still trusted" list; 0011 item 4 points to it). No new tag, no `inhale`; only refusals are added. A **user header** is
a file that is neither the primary file nor protected by 0011 item 4.
**It is written as what is accepted** (1720). The first two texts listed what a contract may not use; two cold reads
found eight ways around the lists (a name found through a using-directive or a type alias, an include wrapped in a
namespace, a macro named only in another header's body, a pushed macro, an unnamed parameter's type), as
`internal/notes/process.md` warns of closing rules.
1. **Above its last user-header include the primary file holds only what cannot reach a header.** Above the last
   `#include` line of the primary file that brings in a user header, directly or through other files, are accepted:
   comments; `#include` lines (not `#include_next`, `#embed`); conditional directives (0011 item 4 judges what they
   read); `#error` and `#warning`; the pragmas `once`, `mark` and `GCC diagnostic`; and a `#define` whose name (i) is
   no identifier token of **any file that the run reads but the primary one**, system headers included (1721), their
   skipped groups and `#define` bodies too, nor of a command-line macro's replacement, and (ii) is expanded in no such
   file (a macro invocation record whose own start or whose root's start lies in one, an erasing one included; roots,
   not parents: `internal/notes/m5b.md`).
   **Everything else of the primary file above that line is refused at its own line:** a declaration or a definition
   (so a type, a typedef, an alias, a using-directive, an overload, an inline namespace), an `extern "C" {`, a namespace
   or a body opened around an include, `#undef`, `#pragma push_macro` and `pop_macro`, `#line`, any other pragma, and a
   `#define` that fails (i) or (ii). The text: "this stands above `#include "<h>"` (line `<n>`): a header means the same
   in every file only if nothing of this file comes before it; write it below the includes, or in a header". Where a
   carrier cannot tell a live line from a skipped one, the line counts as live. **A user header ends where it began:**
   its own text has balanced `()`, `[]`, `{}` and `[[ ]]` and ends behind a `;`, a `}` or a directive, so no
   declaration or contract that begins in a user header is finished by the `.c` file (`... ensures(r, r ==` at the
   header's end, `3)]];` below the include).
2. **What the primary file completes.** A structure or union that the primary file defines, and an array whose bound
   it gives (`extern int table[];` in the header), is refused where a contract written in a user header (item 8's
   kinds; an `owning` marker, with or without a count, on a parameter or a result, is one) holds an ownership atom, a
   range atom or a predicate application over it or over a pointer to it, or reaches it through the `owning` members of
   what such an atom covers, to any depth, or through the body of a specification function that item 8's walk enters,
   or needs its complete type in another way (C on the pin move's Commit 2: `cerastes_owns(*p)` over a structure
   completed later) (1718). A pointer that is only compared, copied or passed on as
   a plain pointer asks nothing. **Written in a user header** is judged at the text of the atom's own argument: its
   `orig_seq` or `seq` position lies in a user header, or is not known; a token of a protected file's macro is read at
   its `seq` (`cerastes_old`'s cast belongs to who wrote `cerastes_old`), and a header's macro that the `.c` file
   invokes over its own structure (`#define OWNED(p) CERASTES_REQUIRES(cerastes_owns_block(p))`) is the `.c` file's own
   contract.
3. **Item 8's rule stands unchanged** (a header's contract over a file's own `static`, constant or specification
   function body). Items 1 and 2 are last gates: only in a run with no other report, after item 8's walk, so each of
   the 21 tests that have own text or a `#define` above a user include today (all `rejected`) keeps its report.
4. **What it claims** (1702, 1717, 1721). Two files for which the front end reads the same files, system files
   included, in the same order, in the same language and with the same options, read every user header in the same
   state: nothing of either file's own text can reach it. So every contract written in a user header reads alike in
   both, and each has the contracts the other has; item 2 covers what a file may complete afterwards. Not claimed:
   §1's "Not built" (among them a file that reads other files: another system include, an include chosen by a
   conditional or a macro of its own, another `-I`), and C++'s one definition rule (`extern const int N;` in the
   header, `inline const int N = 3;` below: trusted as before). An inconsistent invocation
   tree is an internal error (exit 3), never a skip.

**U. The condition of a read goes in front of the chain's inserted `unfold`** (amends 0073 item 18 and its listed
limit; question 1210 (b)).
1. **The condition.** For each chain prefix that item 18 opens in a statement: `C` is the disjunction, over every place
   of the statement where the prefix or a longer chain through it is read, of the conjunction of what the place stands
   under: the left operand of an enclosing `&&` (true), of an enclosing `||` (false), the condition of an enclosing `?:`
   (true in its second operand, false in its third), and the conditions of the `If`s that the reader's own lowering of
   such an expression made. A place under none of these makes `C` absent.
2. **What qualifies.** A conjunct is kept only if it is built from integer, boolean and null constants, plain locals and
   parameters (scalar, not address-taken, not `volatile`, **neither written nor declared anywhere from the inserted
   step to the end of the statement's own expression**: for an `if` or a `switch` its controlling expression, not its
   branches), `!`, `&&`, `||`, `==`, `!=`, `<`, `<=`, `>`, `>=` over integers, and a pointer local against `NULL`. Any
   other conjunct is dropped, which only weakens `C` toward today's text. No division, shift, call, memory read or
   pointer ordering: `C` must be total in Viper. A prefix met again merges its conditions (`note_chain` drops a repeat
   today).
3. **What is emitted.** The inserted `Unfold` of a chain prefix carries `when` (absent: today's text byte for byte) and
   the extent of its statement (how many VIR statements behind it belong to the same source statement, and a flag
   where the last one counts by its controlling expression only: `if (have && n->next->value > 0) { have = 0; }` keeps
   its `C`), so that the checker can judge item 2's range; the lowering writes `when`, without rows, as the first conjunct of item 18's
   guard: `if (C && r != null && perm(V1) > none && ...) { unfold acc(Q(Vi), write) }`. Statement forms: all of item
   18's. Not on the forms of §1's "Not built".
4. **The checker:** `when` only on an inserted `Unfold` of a chain, of type `Bool`, built by item 2's list, none of its
   locals address-taken or written in the range. **The lint** (default deny): `chain_unfold_head` admits one leading
   conjunct made only of the method's `v_<name>__<n>` variables, integer literals, `null`, `true`, `false` and item 2's
   operators: no field access, no `perm`, no application.
5. **Why it is sound.** As item 18: an `unfold` exchanges a held instance for its body, and the guard decides only
   whether that happens; `C` is read without rows from Viper locals, so it assumes nothing whatever its value.
   **What can newly fail.** Not a read that the step guards: by item 2's range rule `C` has the same value at the step
   and at every such read. **What does: any later use of the chain's node that opens nothing itself** and found it
   open on every path; among them a written `CERASTES_FOLD` of it, `&n->next->value` (stored, or passed as in
   `bump(&n->next->value)`: item 18 opens nothing for an address, `negative/own_via_limit_address_of_chain.c`), and a
   read through a form item 18 does not open (`(*pp)->value`, `(c ? n->next : m)->value`). Each is `permission` where
   `C` is false: a listed limit, pinned by the fold and the address forms, on the page with its way out. `free`, a callee's block site and a `return` open what they need themselves.

| Table | Question | Expected; else |
|---|---|---|
| **T-H1** (il-analyst; before Commit 1's code; 45 min) | which verified or `error` tests and doc examples would H1 and H2 refuse: every file with own text or a directive above its last user-header include (nested includes and angle-bracket user headers followed), and every structure a `.c` file defines that a header's contract owns; then the probe rows under an environment switch on the first build | none for H1 (the planning's count over 117 files: 21 with own text or a `#define` there, all `rejected`; one `verified` with a `#define`, to be read); for H2 unknown; a verified or `error` test that would flip is a stop and a question to the owner |
| **T-H2** (il-analyst; 45 min) | the carriers of H1: which of the IL (the primary scope's entries and their positions, the macro entries with `is_undef`, the source files' include positions), the scan (`pp_scan.cpp`: directive lines, `pp_identifiers`, which also returns the contents of character literals and raw strings and gives no line for an `#include`) and the readings of `two_readings.cpp` shows every line above the last user include, live or skipped, once; and for H2 the position of a structure's definition against its first declaration | every kind of line of H1's two lists is seen by a named carrier; a kind none sees is refused as "not known" (fail closed), counsel told |
| **T-H3** (il-analyst; before Commit 1's code; 45 min) | an accepted `#define N` against: `N` in a header's contract, enumerator, bound, `#if N`, `#ifdef N`, `defined(N)` in another header's macro body, pasted by a header (`CAT(LIM, IT)`), erased, function-like, in a skipped group; `N` tested by a system header and held in a `-D` macro's text; which `#define`s of the corpus above a user include a system header names; and the builtins that name the primary file in a header (`__BASE_FILE__`, `__INCLUDE_LEVEL__`, `__TIMESTAMP__`) | (i) or (ii) refuses each `#define`; a form neither sees is a stop: counsel, and the owner told before Commit 1 (a hole inside item 4's claim); the builtins: refused today, or added to H1's refusals in a header |
| **T-U1** (il-analyst-V; before Commit 3's code; 30 min) | the VIR of `a && chain`, `a \|\| chain`, `c ? chain : 0`, nested, one prefix read twice, in an `if`, a `return`, a `check`, a call argument, a `switch`; `x = 1, y = x && chain` and `int k = 1, v = k && chain;` (how many statements, how many steps) | `C` computable where `list_derefs` runs; both forms drop the written or declared local |
| **T-U2** (test-mutator; 30 min) | the 55 chain programs: which Viper changes; the pin's Viper with `C` in front in Silicon, and with `assert false` behind it; every test and doc example with a written fold or an `&chain->x` behind a read under a condition | the three named, verdicts kept but the flip; verifies; fails; none relies on the opening (a verified one that does is a stop) |
| **T-R** (test-mutator; 20 min) | the root face: the planning's `root_freed.c`, and a node parameter owned only under a flag | both verify; else 1712's route |

## 3. The sessions

**Step 0** (session 1). *edg-backend:* the merge of `main`, submodules, build, `S/tools/`, the frozen base (README last),
the baseline (`regen_vpr.py`, the self-test's files, `rejections.py` with raw texts), the watchdog. *il-analyst:* T-H1,
T-H2. *The orchestrator:* the routing table of §1 read again against the live trees; record text from §2; **the advisor's
read** (Fable; the row's one advisor call) of H and U; **Commit R** (documents).

**Commit 1: Part H1.** *edg-backend* (holds `macro_channel.*`, `pp_scan.cpp`, `il_query.*`, the call in `encode.cpp`):
§2's H1 from T-H2's carriers, T-H3 first. *test-mutator:* **must-fail**, each as a pair of files that both verify on the
base with two answers, C and C++ where valid, above a user-header include: `#define N 3` with `N` in the header's
contract, enumerator and bound, in `#if N`, `#ifdef N`, `defined(N)` held in another header's macro body, pasted by the
header, erased, function-like; **the header's only contract inside `#ifndef QUIET`**; the header's guard defined;
`#undef` over a header's macro that hides an enumerator; `#pragma push_macro` and `pop_macro`; a typedef, a structure,
an enumerator, an `inline constexpr` variable, an overload; `using namespace v1;`, a using-declaration, a namespace
alias, `using cfg = v1_traits;`, `inline namespace v1 {}`; an include wrapped in a namespace, in `extern "C" {` and in a
function body; a declaration between two user includes; an X-macro list and a data include in an initializer (1717,
1720); `#define _GNU_SOURCE` with a header's `#ifndef PATH_MAX` (1721); `-DH='defined(N)'` with `#if H` in the header
and `#define N` in the `.c` file; a header that ends inside its contract, finished below the include. **Must-verify:**
includes first, then anything; a `#define` that no file of the run names or expands; `#define N 16` **below** the
includes while a header's prototype names a parameter `N`; system includes above user includes; a conditional and an
`#error` around an include; the X-macro list included by a header that defines `X`; `using namespace std;` below the
includes; `#define _GNU_SOURCE` in a file without user headers, unchanged. *The orchestrator:* `verifying.adoc`
(the passage at 1713 to 1719: the rule, each refused form of the Context with its way out, what stays trusted).
*Proofs:* the regeneration is the baseline's byte for byte; the rejection corpus differs by the new tests only, raw
texts compared. **Audit H (Fable, `xhigh`, 120 min; session 1's one), before the commit:** anything of a `.c` file's
own text that still reaches a user header inside item 4's claim (the pairs of
`internal/pending/s18/planning/spikes/p1` and the cold reads' faults as models); an accepted `#define` that a header
can still see; a line the carriers do not show; the last gate (a report that is later dropped).

**Commit 2: Part H2.** *edg-backend* (holds `encode.cpp`): §2's H2 in the walk of item 8. *test-mutator:* **must-fail:**
a structure that the header only declares and the `.c` file defines, under `cerastes_owns_block(p)`, a range atom, a
predicate, the bare `CERASTES_OWNING` marker and `owning(N)` on a parameter and on a result, as the pointee of an
`owning` member of a header structure that the contract owns, and `extern int table[];` owned by the header's contract
with the bound in the `.c` file (the cold reads' pairs: two definitions, two answers). **Must-verify:**
the opaque type that the contract only compares and passes on; the structure defined in a private header that only the
`.c` file includes; `extern int counter;` in the header, defined in the `.c` file; a header's contract macro that the
`.c` file invokes over its own structure; the `.c` file's own contract with `cerastes_old`, `cerastes_whole` and
`cerastes_seq` over its own typedef. `cerastes_owns(*p)` over a structure completed later is EDG's error until the pin
move's Commit 2: where the base has that commit it is a must-fail of H2 too, else the handoff names it for the row that
lands second. **Audit H2 (Opus, 60 min), before the commit:** an atom nobody writes as an atom; a way to the `.c`
file's structure that the walk does not see; the "only passed on" exception; a correct program that is refused.

**Commit 3: Part U** (session 2, after a merge of `main` and a new baseline). *edg-backend:* the condition threaded
through `list_derefs` and its callers, `when` set by item 2. *il-analyst-V:* `Stmt::when`, the classifier, the checker's
rule. *il-analyst-L:* the guard's first conjunct; the next `selftest_cases<n>.inc`. *lint-owner:* item 4's lint and its
mutant class. *test-mutator:* the flip (1703; `git mv` out of `negative/`); **must-verify:** an `if` whose branch writes the flag (`if (have && n->next->value > 0) { have = 0; }`), the read under `||`, under
`?:`, in an `if`, a `return` and a `check`, one prefix read twice, a chain of two links; **must-fail:** under a true flag
the link's node is not owned (`permission` at the read), a null link (its row), a wrong value; **pinned as they behave:**
a condition that reads memory, one over an address-taken local, one over a local written in the statement (`have =
have && ...`, the comma and the two-declarator forms of T-U1), and the two later uses that relied on the opening: the
written fold behind a read under a flag (the planning's `p4_written_fold.c`: `permission`) and `&n->next->value`
behind one, each with its way out as a must-verify test. `C` is a field of the `Unfold`, never a VIR `If` around it: the exact-shape readers
(`vir.cpp` about 6244, `check.cpp` 11385 to 11535, the lint's head compare) stay as they are. *Proofs:* an
inverse transform (`uncond.py`, with its test) takes `C` out of every changed file and gives the baseline byte for
byte; the changed programs are T-U2's and keep their verdicts but the flip; the rejection corpus identical but the
flip; the lint over the final cut. **Audit U (Opus, 60 min):** a reader for which "opened only under `C`" differs from
"opened whenever its state guard held" (the termination plugin's nested fact, the leak rows, `open_nodes`, kept walks);
a `C` that Viper cannot evaluate; a later use that relied on the opening beyond U5's two; a program that verified and
now fails for any other reason. **Audit UL (Opus, 30 min):** the lint.

**Part D and the close.** `memory.adoc` 3104 to 3109 (the limit of 1210 becomes what is left of it: the conditions that
do not qualify, and U5's two later uses with their ways out); the records' "As
built"; `internal/notes/m8.md` (what stays trusted, the pinned conditions); `plan.md`'s row 13 and
`internal/notes/done.md`; `internal/notes/s18.md` cut to a pointer. **The full check** once, after the last code change:
a joint one with any session that ends the same day, else the fastest machine by the handoff's §4, a lane of its own.

**Sessions:** 1: Step 0, Commit R, Commits 1 and 2. 2: Commit 3, Part D, the full check, the close. Split points: after
each commit. **No commit is cut before its audit:** a commit that session 1 does not reach opens session 2 with
its audit (Audit H is then that session's one Fable audit), and Part U follows there or in a third session, which is
the likely outcome. Sessions used against planned go into each status entry; at four the next step is a question to the owner.

## 4. Ensemble (Fable twice a session at most, 1401)

- **The orchestrator** (Opus, `xhigh`): the records, the pages, every briefing at spawn, every commit,
  `S/orchestrator-state.md`.
- **`advisor`** (Fable): one call, before Commit R. Refused for its limit: Opus reads, and the same read is owed.
- **`counsel`** (Opus): the checkpoints (after Step 0, before each commit, the close), the question batches, and the
  Sonnet agents' own calls (three an agent a part). Rule text, scope, an `expect:` line and anything unsound go back.
- **`soundness-auditor`**, fresh per round: Fable for Audit H (no `model` on the call; once in the row); `model: opus`
  for H2, U, UL and every re-read of a fix (30 min, its diff).
- **Sonnet, one owner per file:** edg-backend (build, tools, `src/backend`, the full check); il-analyst (the tables; no
  source file in session 1); il-analyst-V (`src/vir/vir.*`, `check.cpp`); il-analyst-L (`lower.cpp`, the `.inc`);
  lint-owner (the lint and its tests); test-mutator (`tests/`, doc examples, `viper_mutate.py`, the mutation lane with
  its own `--vpr-dir`). Reports also to `S/<role>-report-<k>.md`; replaced at about 350k tokens; one `run_tests.py` runner.

## 5. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline | Step 0; after a merge of `main` | recorded |
| §2's tables | as they say | their rows |
| the proofs (regeneration, `uncond.py`, rejection tags, lines and texts, self-test cases, the lint) | before each commit | as §3 |
| new and changed tests through `run_tests.py`, once each, both modes | with their part | at their lines |
| `test_lint_viper.py`, `test_lint_mutate.py` through `run_selftests.py` | before Commit 3 | pass |
| `viper_mutate.py` on Part U's must-fail tests | after Commit 3, background lane | each row killed by a named test, or listed |
| `scripts/run_contracts.py` at levels 1 and 2 over the new verified programs with a `main` | each commit | none stops |
| `scripts/build_docs.sh`, `static-stages.sh`, `format.sh --check` | each commit with a page or code | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once, at the end | green |

No other run. A test lost to the 300 s limit is run alone before a conclusion.

## 6. Questions, stop rules, acceptance, verification

Questions 1730 to 1749. `counsel` first; one that blocks goes to the owner at once by the handoff's §4 (push, text, the
15-minute timer; never the dialog; an existing `expect:` line always waits). **Stop and ask:** a flip outside 1703; a
verified or `error` test that Part H refuses; a program outside T-U2's three whose Viper changes; an `inhale`; an EDG
change; a function of §1's right-hand column. A finding that fails closed and is open after three rounds is pinned with
a home and committed.

**Acceptance.** Commit R with the advisor's read. Commits 1 and 2: every kind of §2's H with a must-fail and a
must-verify test; the proofs; Audit H passed before Commit 1 and Audit H2 before Commit 2, with no two-file pair left
that verifies with two answers inside the rule's claim. Commit 3: the flip as 1703 says; the proofs; Audits U and UL passed. The pages say what is refused, what
to write instead and what stays trusted. The full check green (or the joint one recorded as owed). Row 13 closed; the
Fable calls by name in each status entry; the cleanup per machine.

**End to end:** `build/cerastes verify` refuses the planning's `p1/a.c` at its `#define N 3`, a `.c` file with a typedef
above its user include at that line, and `cerastes_owns_block(s)` in a header over a structure that the `.c` file
defines; it verifies the same file with its includes first, the opaque type that is only passed on, and the former pin
of 1210; the Viper of an untouched test (`tests/memory/own_list_loop_dispose.c`) is the baseline's byte for byte; `python3
scripts/run_tests.py tests/memory/negative tests/annotations` passes.

## 7. After approval: this planning session's close (documents only, on `s18`; nothing pushed)

`git -C /home/matt/Documents/cerastes/cerastes worktree add .claude/worktrees/s18 -b s18 s14` (by absolute path), then in
that worktree: this file without its appendix as `.claude/plans/s18-header-contracts-and-guarded-links.md`, its
Context's "What the planning found" and "The cold reads" cut to pointers so that it stays within 40 KB;
`internal/pending/s18/planning/` (the three surveys, the two cold reads, the Fable read, the spikes with their outputs);
`internal/questions.md`: "The planning of S18" (1700 to 1704, 1717, 1718 and 1721 with the owner's words; 1711 to
1716, 1719 and 1720); `internal/notes/s18.md`
(item 18 for 17; a pointer to this plan); `internal/notes/m4.8.md` and `m4.8-triage.md`: A11 (the Fable read of S13)
done with its findings, and the corrections the facts survey found (F1 is not one rule; C9 can also move a wrong
program to exit 3; 529's trial flips a test by design); `plan.md` row 13 "planned", within 45 KB; `internal/handoff.md`
within 250 lines: S18's start in §2 and §3, **the appendix's six questions in full in §8** (or, where answered by then,
in `internal/questions.md`), question numbers 1730 to 1749; the status entry with the start-up reading; one commit, no
attribution trailer. **S18's passages in the handoff** (to put back after a merge): the start command, "S18" in §3, §8.
Cleanup: no process of this session is left (the slice `cerastes-s18plan.slice` is empty), the scratch spikes are
copied and deleted; nothing ran on another machine.
