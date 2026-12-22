# Audit F (M4.7 session 3): the EDG fork series for a contract on a typedef of a function type, one round, 60 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool. Rules: `$S/briefings/common.md`
(`W=/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S=$W/build/m4.7/s3`). You write nothing but probes, under `$S/audit-f/`,
and your report, `$S/auditor-report-1.md` (as well as handing back its path, the verdict and the blocking list). Machine: front-end runs only
(`cpfe`, `cerastes --cerastes_verify_selftest=silicon_timeout`), at most 3 processes at a time, `nice -n 19`, no Silicon run except point 5's (one at a time).

**Why it matters.** Record 0076 item 1 (`$W/internal/decisions/0076-function-pointers.md`; read items 1, 3, 4, 5, 12): a typedef of a function
type will carry `requires` and `ensures`; a call through a pointer of that type assumes its `ensures` and must meet its
`requires`, and each function converted to it is proved against them. cerastes's reader is not written yet (Part B). The front end
must never (a) accept a contract at a place where no reader will look for it, (b) drop or swap one silently where the reader cannot tell,
or (c) accept anything more than before for an attribute that does not have the new flag. After this audit the series is merged and
pinned, so a gap found later costs the whole round again.

**What you read.** The series: branch `cerastes-fntype`, worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-fork`, `git log -p
f6ef17b29e..59c521cb6e -- src doc` (four commits; about 330 lines of source); its documentation
`$W/internal/upstream/attribute-registration.md` §5.16; its tests `tests/tests/changes/GH-typedef-fn*`; the implementer's report
`$W/internal/pending/m4.7/s1/edg-fork-report-2.md` (its list of refusals, of choices, and of places where EDG copies, merges or drops the
list). Binaries: the fork worktree's `build/` (EDG's own `cpfe` with the test attributes `edg::r_tpre`, `edg::r_tpost`, `edg::r_tany`; the tests' headers
show the options; `$W/internal/pending/m4.7/s1/edg-fork/sft.py` is a small runner). The two full suites and cerastes's regeneration
against the series run on the box meanwhile: not yours.

**Attack, each with a program (report held or broken, with the output):**
1. **Every refusal of item 12**, in C23 and C++20, also through macros, `extern "C"`, nested and inline namespaces, `__extension__`, GNU
   `__attribute__` beside it, attribute lists in several positions of one declaration, `typeof`/`__typeof__` of a function type, a typedef in a `for`
   init, a function parameter list, a structure, a linkage block, a module or header unit if the configuration has one; a typedef whose declarator is a
   function type through another typedef (`typedef F G [[...]];`), a K&R declarator, `typedef void F(void) [[a]], G(void);`, an abstract declarator.
2. **Nothing else accepted.** An attribute without the flag, an unregistered one, a standard one (`[[noreturn]]`, `[[nodiscard]]`), a GNU one, on a
   typedef's function declarator: exactly the errors of the pin (compare with a pin build's or the recorded expectations where you
   can; the pin's `cpfe` is `$W/build/edg` ... `cpfe`). The flagged one on a function declaration: unchanged.
3. **A redeclared typedef**: every way to write a second declaration (same scope, `extern "C"` and C++, another namespace fragment, through a
   header included twice, a different but equivalent parameter spelling, a different result name, parameters renamed, `x > 0` against `0 < x`, a macro, one list
   missing, one more clause, the clauses reordered, the same text naming a different global through a scope): an equivalent one is accepted only when it is
   the same contract, and a different one is never accepted silently. Which list does the type keep?
4. **The lists' content**: the parameter levels and the result name (nested function declarators in an argument, a parameter that shadows a global,
   the result name equal to a parameter's, a lambda or a statement expression in an argument, `sizeof` of a parameter, an array parameter), a parameter list with
   `void`, with unnamed parameters; and what happens to the list when the type is **copied, composed or substituted**: composite types of
   redeclared functions and variables, `?:`, `typeof`, `auto`, `decltype`, templates, `const F *`, a type qualifier on the typedef, `F *` in a cast,
   a compound literal, `_Generic`. The implementer's list says where it is lost: is the list complete? For each place, say whether a reader that goes
   from **each declaration's own type** (`declared_type`), and compares source and destination itself, can still tell; a place where it cannot is a finding (say
   whether the fork or the reader must close it).
5. **One question that is cerastes's, not the fork's** (record 0076 item 8, the bullet "Handed-out `static` locals", rule (C), its last sentences): two structures without
   a tag and with the same members are distinct types in cerastes, and C calls both compatible with one type of another file. Can a function defined
   elsewhere return the address of a handed-out `static` local of the one type under the other, without a cast or a diagnostic there, so that this file verifies a
   wrong comparison? Write the pair of files, look at what gcc and clang say about the other file, and run cerastes on this one (the
   binary `$W/build/cerastes`, built at `c17d04a6`; at most one Silicon run at a time, `timeout 300 nice -n 19`). Say also whether a structure WITH a tag has the
   same gap (C's compatibility across translation units goes by tag and members). If a wrong program verifies, give the smallest one, say whether it does on the
   base of the row too (reason from the rule; no build of the base), and what the narrowest fail-closed rule would be.

Order your time: 1 to 4 first (45 minutes), then 5 (15). Lead with the verdict (blocking / should-fix / notes); mark each claim [R] (read or run, with file:line
or the command) or [I] (inferred); say what you did not reach.
