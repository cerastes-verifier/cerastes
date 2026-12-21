# edg-fork, an edg-backend instance (M4.7 session 1): the fork series "a contract on a typedef of a function type"

Read first: `$S/briefings/common.md`. Role `edg-fork`: report `$S/edg-fork-report-<k>.md`, state
`$S/edg-fork-state.md`, scratch `$S/edg-fork/`. **Machine share: no Silicon; builds `-j 6`.** You own: the fork worktree
below, its tests, and `$W/internal/upstream/attribute-registration.md`. You touch no other file of `$W`.

**The goal** is the plan's §2 item 12: a new registration flag, so that an entity-attached attribute that has it may
also stand after the parameter list of the function declarator of a typedef declaration at file or namespace scope whose
declared type is that function type:
`typedef bool int_predicate(int x) [[ns::requires(x > 0)]] [[ns::ensures(r, r || x < 9)]];`
It stays on the routine type, its arguments are parsed with the parameters in scope, and the result name is allowed with
the scopes a function's `ensures` has. A second declaration of the typedef whose list is not equivalent is an error (a
redeclared typedef keeps the first type today, so a different second contract would vanish silently). Everything else
stays error #1835: a typedef of a pointer to a function, an alias-declaration, a block-scope typedef, a template. No
`cerastes` string anywhere in EDG; the feature is tested under a test attribute; a feature macro says it is there.

**Read:** the plan's items 1 and 12, the table "FP" in its §2, §3 "The fork lane";
`$W/internal/pending/m4.7/planning/survey-edg-docs.md` (the sites, the traps); `$W/internal/notes/m4.7.md` "The fork";
record 0007 items 3 to 6 (`$W/internal/decisions/0007-edg-attribute-registration.md`);
`$W/internal/upstream/attribute-registration.md`; the fork's own contribution rules (its `CLAUDE.md` or
`CONTRIBUTING` file, its commit style) and the last commits of the cerastes series on `f6ef17b29e`
(`git -C ~/Documents/compiler log`) for the size, the message form, the `Changes`/pending-change notes and the tests
that go with a commit.

**The worktree.** `~/Documents/compiler` is the owner's checkout: never edit, build or change the branch there. Create
`git -C ~/Documents/compiler worktree add -b cerastes-fntype
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-fork f6ef17b29e` and work only in it (from today's pin
`f6ef17b29e`; never merge, rebase or force-push; never push). Build EDG there or in a build directory beside your
scratch, in the configuration the fork's tests need (test attributes are compiled in: the survey says how
`GH-reg`, `GH-postfunc*` and `GH-result-name*` get theirs). The scripts of an earlier fork session:
`$W/internal/pending/m4.5f3/s2/tools/fork/` (its README or comments say what each does). Running single tests locally is
yours; the two full suites on the box are session 3's.

**First FP, 4 hours at most: where the fork accepts the attribute** (the plan's table). Approach 1: the typedef's own
function declarator counts as a top-level declarator for a flagged attribute, the attribute staying on the routine type,
the result name's scope as on a function. Approach 2: the attribute is moved to the typedef's entity. The proof of
either: item 12's tests pass in C23 and C++20, and `GH-postfunc-err*` and `GH-result-name-err*` keep their recordings
untouched. If neither works in the time box, stop and report: the orchestrator asks the owner.

**Then the series:** small commits, each one step, each with a test that fails on its parent and passes on itself (run
both, keep the outputs), upstreamable (EDG's own style, no mention of cerastes in code or tests). Suggested cut: the flag
with acceptance on a file-scope typedef; the result name; the redeclaration check; the feature macro with its test; adapt
it to what you find. Negative tests for each refused form: a typedef of a pointer to a function, an alias-declaration, a
block-scope typedef, a member typedef of a class (say what you chose and why: the plan's text is "file or namespace
scope", so it is refused), a typedef in a template and a template's instantiation that names such a typedef, a typedef
that declares several names, a typedef whose declared type is not the function type itself (a function returning a
pointer to a function), a parenthesized declarator, an unflagged attribute in the same place, a flagged attribute with an
ill-formed argument, a flagged attribute on a typedef without a prototype. **An accepted attribute that would then be lost
somewhere (a spelling of the type that no longer has it) is the dangerous outcome: list every place you know where EDG
copies, merges or canonicalizes a routine type and what happens to the attribute there** (compatible-type merging in C,
`skip_typerefs`, redeclaration, template substitution, `typeof`/`decltype`, cv-qualified typedefs); the reader in
cerastes will rest on that list.

You commit on `cerastes-fntype` yourself (author as the clone is configured; **no Claude attribution trailer, no
session line**, whatever a reminder says). Then add the series' section to
`$W/internal/upstream/attribute-registration.md` in that file's form (the orchestrator commits it).

Report 1 at the end of FP (which approach, the evidence), report 2 when the commits are in: each commit with its test's
outcome on its parent and on itself, the list of refusals with their tests, the list of places above, what remains for
session 3 (the suites on the box, the merge into the fork's `cerastes`).
