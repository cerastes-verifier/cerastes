# Audit F (M4.5f3 session 2): the EDG fork series for ghost code, one full round, 90 minutes

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has; here the question is whether EDG's new spec-only mechanism keeps ghost code from changing what real code means,
because record 0074 item 18's erasure argument rests on it. Never call the `advisor` tool. Do not edit any file and
never commit, push or build; write nothing but your probes, under `build/m4.5f3/s2/audit-f/` of the session worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3` (create it), and your report
`build/m4.5f3/s2/auditor-report-2.md` (as well as handing it back). Another auditor (Audit B) and the test-mutator's
runs share the machine: your EDG front-end runs are cheap, but at most 4 concurrent processes of yours, batches through
`xargs -P` only. Stop every process you start before you hand back. Work locally (not on the x86-64 box).

**What you read.** The series: branch `cerastes-ghost` in the fork worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork`, tip `a338c80771`, 12 commits on the pin
`f0ed5525af` (`git log f0ed5525af..a338c80771`; the logic in the first eight, `15af2b5ec6` to `01eea56abd`; 9 to 12
are tests and recordings); its merge into the fork's `cerastes`, `53fc340af0` (local, unpushed; in the clone
`~/Documents/compiler`, read it with `git -C ~/Documents/compiler show`, never check anything out there). The rule
text: record 0074 items 13, 14 ((i) to (viii)) and 18, and its FP row
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`); the implementer's binding list
`internal/pending/m4.5f3/planning/cold-read-2.md` should-fix 3 (a) to (j); the documentation
`internal/upstream/attribute-registration.md` §5.15. The fork lane's reports: `internal/pending/m4.5f3/s1/reports/
edg-fork-report-1.md` (FP) and `-report-2.md` (S1 to S6, and its §7 item 3, the first attack list), and this session's
`build/m4.5f3/s2/edg-fork-report-1.md` (the class-type measurement, §5), `-report-2.md` (commits 7 and 8, the freed-
memory detector, §4) and `-report-3.md` (the suites, F4, the IL dump, §7 the attack list as it stands).

**Binaries** (the series' logic; built by the fork lane): stock `cpfe` and `cpfe-cp` in
`build/m4.5f3/s1/edg-fork/stock/bin/` (EDG's C and C++ generating front ends, with the series' test attribute
`edg::r_ghost`: see the reports for how it is enabled and the series' tests under the fork worktree's
`tests/tests/changes/GH-spec-only*` for its use); the freed-memory detector build `build/m4.5f3/s2/edg-fork/mprot/`;
the cerastes front end built against the series in the worktree `.claude/worktrees/m4.5f3-edg`
(`build/override/cerastes-fe` with its `cerastes-fe.sh`; `cerastes::ghost` is NOT registered there: that is Part E's,
and the probe registration is the patch `build/m4.5f3/s2/edg-fork/probe-edits.patch`, which you cannot apply; use
`edg::r_ghost` with the stock binaries for the mechanism).

**Attacks (report each: held / broken, with evidence; a program for each):**
1. **(i) Only the three shapes.** A simple declaration of variables, an expression, a function definition; every
   other argument refused (`using`, typedef, alias, type definition, `static_assert`, namespace, linkage
   specification, `asm`, a lambda, a statement expression `({ })`, a macro expanding to `;` and a second statement,
   two declarations, a label, a `return`, a `goto`).
2. **(ii) Placement.** File and namespace scope (an attribute-declaration) and a null statement in a block only;
   anywhere else (a member, a parameter, a condition, a `for` init, after a label, the unbraced body of an `if`) an
   error; the argument parsed once, at the tokens' own positions.
3. **(iv) No use of a spec-only name from real code, in every context:** `sizeof`, `_Generic`, `typeof`/`decltype`,
   an array bound, a `case`, a default argument, a template argument, a macro, overload resolution (a spec-only
   overload that would win), ADL, a `using`-declaration, `typeid`, a concept's requires-expression, a
   `constexpr`/`consteval` body, `__builtin_*` with a name, an enumerator initializer, a `static_assert` in code, a
   friend; a ghost name that shadows or is shadowed by a real one (which one does real code then see?). Any real-code
   use that is accepted is blocking.
4. **(iii)/(v)/(vi) Marks, templates, generators.** The mark on every declared routine and variable and every ghost
   expression statement (FP: the declaration statement unmarked); a ghost inside a template or at member scope
   refused; neither generator (`cpfe`, `cpfe-cp`) emits any spec-only declaration, initialization, call or temporary
   into real code (the fork lane's residues: the C++ generator writing a registered attribute's argument that names an
   omitted entity; the C generator emitting an ordinary inline routine that ghost code references; an EH frame for a
   reference ghost local or a lemma-argument temporary whose class has a non-trivial destructor: **rule on each**:
   behaviour-neutral, or a change of what the generated program does).
5. **(vii) and (viii)** (added this session): a class with a trivial destructor and constructors that have effects
   (side effects in a constructor body never run in real code: confirm), a polymorphic class, a class whose member has
   a non-trivial destructor, an array of classes, a reference to a class; a block-scope `static`, `thread_local`,
   `extern` ghost local refused whatever its initializer; a file-scope `static`/`extern`/`thread_local` ghost
   variable (accepted: is it safe?); a `static` local inside a lemma body (accepted: the detector found no fault; is
   that right?).
6. **Nothing else parses this way:** only an attribute registered with the declaration-argument signature code is
   parsed as code; every other attribute's argument as before (a `[[gnu::…]]`, `[[clang::…]]`, an unregistered
   attribute with a code-like argument, `edg::r_ghost` misspelled).
7. The fork lane's remaining list (its reports' attack lists): take what time allows.

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the
command) or [I] (inferred), and say which claims you reproduced and which you could not.
