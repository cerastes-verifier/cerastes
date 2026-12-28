# edg-backend-X: empty braces and the reach of a call, closed (M5b keep-written, half B, session b2)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2. **Your tree is S/asm** (main's code + S/drafts/final/{macos,c7,literals,commit3}.diff; build and freeze: `S/tools/build-asm.sh asm <name>`, read its head first). No commits, no `cd` into a worktree, no `git stash`, no edit of a golden, an `expect:` line, the fork, doc/ or internal/. Nothing large in /tmp. Two sessions wait for this tonight: **time box 75 minutes to a frozen build.**

**Why.** Re-read Z (S/auditor-report-z.md, read all of it) found two of the final build's rules open; I confirmed ten programs (S/orch/auditZ; Z's under S/auditor-Z/{fin,p}). `main` verifies them too. A wrong program that verifies is the worst outcome of this project. The rule texts are new and committed: W/internal/decisions/0084-what-the-front-end-vouches-for.md C7 (v) and C8. Read both before code; the record decides, not this summary.
**The implementer before you:** S/edg-backend-C3-state.md, S/edg-backend-C3-report-1.md.

## 1. C7 (v): every `{` `}` pair behind the macro expansion
The text at one constant's position is the wrong thing to ask: parentheses, outer braces, comments, splices, digraphs, macros and `sizeof(T{})` hide the name from it. The driver has the program's tokens behind the expansion already: `evaluation_mode_findings` (src/driver/two_readings.cpp, about 996; the rule for numbers of question 2038 (A) is there), with the file of each token and what is a system file. Scan there for `{` directly followed by `}` in verified files (C++ only; digraphs too), and classify what stands in front, as the record lists it.
Which names are types, and of which kind, only the IL knows (`vouched_entities()`, `plain_aliases_of_a_fundamental_type`, encode.cpp about 61000). Find the smallest honest way to bring both together: the encoder hands the driver the set of names it can vouch for, or the scan's occurrences go to the encoder's last gate. Look how the driver and the back end already exchange facts and in what order they run. **Fail closed:** the facts missing or unreadable is a refusal or exit 3, never a pass.
Points to get right: the declarator (`T n{}`, `T* n{}`, `auto n{}`, a member, several in one declaration `T a{}, b{};`: a name behind a comma is then a declarator or an operand; decide by the entities of that name, a type's name there refuses); expression keywords in front of a name (`return`, `case`, `else`, `do`, `throw`, `new`, `typename`, `co_return` ...) make it no declarator; `(x) T{}` behind `)` is a cast or a statement; class heads with bases; a trailing return type (`-> T {}`); member initializers (`S() : a{} {}`); `override`, `final`, `noexcept`, `const`, `&` before a body; `X<...>{}` with the arguments skipped backwards; `N::T{}`; `>>`. If a form is unclear, refuse it and list it for me.
Is a type that the IL drops because nobody uses it a danger (a name that then "no type has")? Measure it: an alias used only in `T{}`; where the IL lost it, the constant is the only witness, and "a name that nothing explains" must refuse.
Keep the check at the constant's place as it is, unless it is now plainly redundant; do not widen it.
The refusal's text: write `T(0)`, not `T()` (which cerastes refuses). It needs file, line and column of the name.

## 2. C8: the reach
As the record says: (a) a directive that names an inline or unnamed namespace: compare by `lookup_key`; (b) a function of the name with C linkage: all of the program's declarations count; (c) an argument that names a function with more than one declaration, or a template: the reach is unknown.

## 3. One text
`kLaterContract` ends "write the contract once, or in the same words": the same words can be refused too. It ends "write the contract once, on the first declaration".

## Proof, in this order
1. All of Z's programs in his tables and controls (hook `--cerastes_verify_selftest=silicon_timeout`: exit 3 "Silicon did not finish" = accepted; none of the wrong ones may be); S/orch/{tbrace,auditZ,auditB,auditB2,auditT,auditT2,cbound,ext,real,underlying,alignfn,litz,rawmacro,badutf8}.
2. Self-tests in src/driver/selftest.cpp for the scan: each accepted and each refused class of what stands in front.
3. **Every C++ run of the verified and `error` tests and doc examples** (the 9,580 of C3's report, same script): none refused. One that is refused: stop, tell me the file and the line of the rule; an `expect:` line does not move.
4. The refusal texts of the C++ tests that p3base's differ from (S/tools/rejtexts.py, or C3's way): only new differences named.
5. `scripts/format.sh --check` on the changed files; `cerastes --selftest`.
At most 6 provers, through `MEM_ONE=16G S/tools/memrun`; hook runs at most 10 at a time (another session tests on this machine).
Then freeze **S/frozen/asm4**, write S/drafts/final/{macos,c7,literals,commit3}.diff anew (section 1 and 3 belong to c7, section 2 to commit3; they apply in that order on main's code 89aeba1843), and send **one line to "main"**. Tell me early if the box will not hold.
State file S/edg-backend-X-state.md; report S/edg-backend-X-report-1.md, handed back too. Counsel: two calls.
