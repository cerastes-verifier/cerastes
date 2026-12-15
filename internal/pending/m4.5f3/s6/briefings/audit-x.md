# Audit X (M4.5f3 session 6): the C++ class `cerastes::seq<T>` (record 0074 item 12), one full round, 60 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s6/audit-x/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s6/auditor-report-3.md` (as well as handing it back). At most 4 verifier runs at a time
(only while no `run_tests.py` run is active; the orchestrator says so in your spawn message). Stop every process you
start. Time box: 60 minutes (75 at most); lead with the verdict.

**What Part X is.** `<cerastes.h>` declares, for C++20, the class template `cerastes::seq<T>`, a second spelling of the
ghost sequence `cerastes_seq(T)` (record 0074 items 1 to 11, read item 12 whole with its session-6 revision (a) to (e)
and the owner's `subseq(i)`: `internal/decisions/0074-ghost-sequences-and-ghost-code.md`). Its members are declared and
never defined; the back end reads each use into **exactly the VIR of the C spelling** (no change to `src/vir` or
`src/viper` was allowed). The IL facts: P92 (`build/m4.5f3/s6/il-analyst-p92-report-2.md`) and P92b
(`build/m4.5f3/s6/il-analyst-p92b-report-1.md`); the design `build/m4.5f3/s6/edg-backend-x-report-1.md`; the build
`build/m4.5f3/s6/edg-backend-x2-report-<k>.md` (the last one). The tests: the 85 `.cpp` files of
`build/m4.5f3/s6/test-mutator-x2-report-*.md` (the list: `build/m4.5f3/s6/test-mutator-x/mine.sh`).

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at the snapshot named in your spawn message, its `build/` holding the frozen binaries named there): `git diff
<base> <snapshot> -- src include internal/encoding.md internal/il-inventory.md` (base = the Q1 commit `a79d01a1`).

**Attacks** (each with a program; `build/cerastes verify` in the audit worktree):
1. **Positive identification.** A class or routine the reader takes for the header's that is not: a user's own `seq`
   (another namespace; namespace `cerastes` reopened by the user; an alias or a `using` that names it), an explicit or
   partial specialization, a member given a body, a member explicitly specialized, an explicit instantiation, a
   second copy of the header at another path, a derived class, a class whose template argument is not an integer type
   (`bool`, a pointer, an enumeration, `const int`, a class), the move constructor or a user's `operator=` reached by
   any route, a folded aggregate constant of the class (P92's shape (b): can any program still produce one with V1's
   header? try `constexpr`, `const` locals, `static`, default arguments, aggregate initialization, `std::move` written
   by hand as a cast). Every one must be refused or read correctly; a wrong reading that verifies a wrong program is
   blocking.
2. **Each member's rows against item 12** (and its (d) for `back`, `last`, `subseq`): `s[i]`, `front()`, `back()`,
   `first(n)`, `last(n)`, `subseq(i, j)`, `subseq(i)` each with an index or count out of range, negative, of an
   unsigned type, of `char`, of `long long`, of `__int128` if accepted; `empty()` with a negated use; the element
   constructor with values out of `T`'s range in each integer type; the reversed and rewritten `==`/`!=` with mixed
   spellings (is any operand order or negation lost?); a copy, assignment and conversion in each place of item 3. A
   missing row, a row that holds vacuously or an operand read in the wrong order is blocking if a wrong program
   verifies.
3. **No class IL read that P92 or P92b did not list:** read the reader's new code for every IL kind it accepts and
   check each against the two reports' tables; an accepted shape outside them is a should-fix at least (blocking if it
   lets a wrong program verify).
4. **The class in code** (an ordinary local, parameter, result, member, global, `sizeof`, `decltype`, `new`, a lambda
   capture, a structured binding, a template argument of a user's template, `typeid`): refused, and nothing compiled
   can call a member (the link would fail natively, but the verifier must refuse first).
5. **Side by side:** for three of the ten twin pairs (the test-mutator's `*_class.cpp` against their C originals:
   pick `seq_sum`, `pred_seq_stack_reverse` and one must-fail), compare the emitted Viper (`--keep-vpr`): identical but
   for names and positions, or each difference explained.
Classify each finding blocking (a wrong verification) / should-fix / note; mark each claim [R] or [I]; give each
finding a program.
