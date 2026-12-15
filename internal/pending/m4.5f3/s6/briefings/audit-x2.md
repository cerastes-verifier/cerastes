# Audit X2 (M4.5f3 session 6): the re-read of Audit X's fix round, scoped, 25 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s6/audit-x2/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s6/auditor-report-4.md` (as well as handing it back). At most 3 verifier runs at a time
(a `run_tests.py` run of 28 files may be active). Stop every process you start. Time box 25 minutes (35 at most);
lead with the verdict.

**Background.** Part X gives C++20 programs the class `cerastes::seq<T>`, a second spelling of the ghost sequence
`cerastes_seq(T)` (record 0074 item 12 whole, `internal/decisions/0074-ghost-sequences-and-ghost-code.md`). Audit X
(`build/m4.5f3/s6/auditor-report-3.md`, read it all) found no wrong verification and three should-fix items plus
notes. The fix round (`build/m4.5f3/s6/edg-backend-x3-report-1.md`) changed only `src/backend/encode.cpp` (and two
internal documents): (1) a lemma body may use a class-typed parameter or local, by a walk that excuses the
`address_taken` flag of such a variable only when every reference to it is the object of a header member call or the
source of the header's copy constructor; (2) a dead `!=` branch deleted; (3) a ghost local and a lemma local of the
class with no initializer refused (the C spelling's text); (4) `sizeof` of a pointer-to-member or function type naming
the class refused; a `dynamic_init` kind check in `first_pure_write`.

**What you read:** in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`
(detached at snapshot `7e50d816`, whose parent `8f9d49e9` is Audit X's snapshot; `build/cerastes` = frozen/x5,
sha256 054f5b65…; `. build/env.sh` there): `git diff 8f9d49e9 7e50d816 -- src`.

**Check:** (1) the excusal walk is positive identification and fails closed: attack it with a lemma that takes a
class variable's address by any route the reader might not refuse first and that the walk might excuse (a member call
on a pointer to it, `(&t)->size()`, a reference bound to it in an argument, a member call whose object is a copy
written by hand, a lambda, `std::addressof` spelled by hand, an `operator=` call, a member call inside a nested
attribute argument); can an excused variable be made a cell or be written? Is a lemma's class parameter now treated
as a value everywhere the C spelling's is, with no row lost (the contract's `__wf`, the leak rows, the call's
precondition rows)? (2) the deleted branch: `s != t` in every place still reads as `!(s == t)` (one probe per place);
(3) the refusals of (3) and (4) are what the report says, and nothing previously accepted that the tests rely on is
now refused (the 85 earlier class tests' Viper was unchanged x4 to x5 by the implementer's proof). Classify blocking /
should-fix / note; mark each claim [R] or [I]; a program per finding.
