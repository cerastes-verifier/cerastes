# Audit F3 (M4.5f3 session 2): the re-read of Audit F2's two fixes in the ghost series, 30 minutes

You are the soundness-auditor (read-only). Never call the `advisor` tool; never build, commit, push or check anything
out in the fork clone. Write only your probes under `build/m4.5f3/s2/audit-f3/` of the session worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3` and your report `build/m4.5f3/s2/auditor-report-6.md`
(and hand it back). Local only; at most 4 processes of yours; stop every process you start.

**Read:** Audit F2's report `build/m4.5f3/s2/auditor-report-5.md` (N1, N2) and its probes `build/m4.5f3/s2/audit-f2/`;
the fix diff `git -C /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork diff 0d814cfd06
c579a36ebc` (two commits: `22814699e6` (xii) no spec-only operator function, literal operators and operator
`new`/`delete` included; `c579a36ebc` a `using`-declaration in spec-only code refused by what it is); the rule text:
record 0074 item 14's Audit F2 sentences (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`); the fork
agent's `build/m4.5f3/s2/edg-fork-report-6.md` (its binaries and how to run them; it built `cerastes-fe` at the tip;
the stock `cpfe`/`cpfe-cp` at the tip: report 6 says where, else build nothing and use `build/m4.5f3/s2/edg-fork/
final/` for the parent `0d814cfd06`).

**The questions:** (1) do N1's probes (`a4/o01` to `o12`, `a6/t02` to `t04`) and N2's (`a6/p01`, `p03`) now give their
errors, front end alone and with code generation, C++20; (2) is the operator rule complete (every operator spelling:
conversion functions, `operator()`, `operator[]`, `operator->`, `operator co_await`, `operator<=>`, literal operators,
operator templates, a friend operator, an operator declared through a macro or a typedef'd name) and does it open a
route (an operator of real code that a ghost declaration now cannot name: not a cerastes need); (3) is the `using`
rule complete (`using` of an operator, of a conversion function, inside a ghost namespace-scope declaration list, via
`using enum`/`using namespace`, which were refused already); (4) does either fix refuse a shape cerastes needs (a ghost
local, a lemma, its call, a class-type ghost local of item 12's `cerastes::seq<T>`). Lead with the verdict (blocking /
should-fix / notes), mark each claim [R] or [I].
