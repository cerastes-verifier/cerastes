# cerastes — C/C++ verifier (EDG → Viper/Silicon → Z3)

Plan: plan.md (not imported since 2026-12-04, owner: planning sessions and the orchestrator read it; its "Session
  protocol" holds the planning, running and cleanup rules; every planning session ends by cleaning the plan, `plan.md`
  and `internal/handoff.md` to their budgets)   Status: internal/status.md (session log; read when needed)
Session plans: .claude/plans/<milestone>-<topic>.md (the approved plan of each session, e.g.
  m4-5b1b-pointer-params.md; from M4.5b1b)
User docs: doc/ (Antora) → https://cerastes.dev/cerastes/doc/ (decision 0004): a tutorial
  (pages/tutorial/), the reference pages and a developer guide (pages/dev/) (decision 0049); the
  session that completes a concept adds its tutorial chapter (0049 item 4)

## Commands
- Bootstrap: scripts/bootstrap.sh   (idempotent; macOS on Apple silicon)
- Everything: scripts/check.sh   (the full check, CERASTES_CHECK_BASE unset; must be green before code
  reaches main; it runs once for a batch of sessions, and a session closes with it recorded as owed: plan.md,
  "Running a session")
- CI: .github/workflows/ci.yml runs scripts/ci.sh (toolchain asserts, bootstrap) then check.sh on
  GitHub's xcode-27 with the owner's Command Line Tools (decision 0016); CERASTES_JOBS sets the default -j;
  pull requests and pushes run the PR tier (CERASTES_CHECK_BASE, 0016 item 14), the full check runs
  nightly at 07:00 UTC and on workflow_dispatch
- Tests only: python3 scripts/run_tests.py [file|dir ...]   (-v shows tool output; --long adds tests/long/,
  the long-running tier, decision 0057; CERASTES_LONG=1 scripts/check.sh runs it in the full check)
- Script self-tests: python3 scripts/run_selftests.py   (every scripts/test_*.py suite in a pool, --jobs N or CERASTES_JOBS; --serial;
  it rebuilds build/, so no other build beside it; one suite or class: python3 scripts/test_run_tests.py [Class])
- EDG front end (stock): scripts/cpfe.sh --c++20 [cpfe options] <file>   (adds system headers)
- EDG in the cerastes configuration (decision 0002) + our back end:
  scripts/cerastes-fe.sh --c++20 [--cerastes_walk | --il_display] <file>
  (--cerastes_walk prints the IL walker listing; --il_display is IL evidence)
- Golden tests: python3 scripts/run_tests.py --update-golden <test>   (a golden is
  an expectation: invariant 1 applies; review the diff, give the reason)
- Pinned tools in your shell: . build/env.sh   (Z3_EXE, SILICON_JAR, CERASTES_JAVA, CPFE, CERASTES_FE)
- Build against the EDG fork (topic branches only; check.sh refuses it on main; decision 0005):
  CERASTES_EDG_SRC=~/Documents/compiler scripts/bootstrap.sh, then the same
  variable for check.sh and run_tests.py (builds in build/override/)
- Contracts that also run: python3 scripts/run_contracts.py [file|dir ...]   (g++ 16; record 0008, "Amended by S17"; --sweep --level 1|2 compares every verified program with a `main`)
- Mutants: python3 scripts/mutate.py <dir>   (from M3)
- Verify one file: build/cerastes verify <file> --keep-vpr   (from M3)
- User docs: scripts/build_docs.sh   (from M1.5; builds doc/ into build/doc, fails on warnings)
- Format: scripts/format.sh [--check]   (the pinned clang-format over src/ and include/cerastes.h; decision 0051)
- Behaviour-neutral refactor: python3 scripts/object_identity.py --before <rev> [--tokens none|braces]
  (same objects and IR for every TU; decision 0051)

## Invariants (non-negotiable)
1. Never edit an `expect:` line to make a test pass; stop and ask instead.
2. Every encoding rule: ≥1 must-verify and ≥1 must-fail test.
3. Unsupported constructs are rejected with a diagnostic, never approximated.
4. No inhale/assume in emitted Viper without `// cerastes:inhale-ok <reason>`.
5. third_party/edg pins the organization's EDG fork (cerastes-verifier/edg-compiler,
   branch `cerastes`: upstream main + our series; decisions 0009, 0066). EDG edits
   are small commits with tests on that branch, kept upstreamable; never edit EDG
   in third_party/edg.
6. Non-obvious semantics → internal/decisions/NNNN-*.md before code.
7. Errors shown to users point at C++ source lines.
8. User-visible behavior lands with its page in doc/ in the same milestone;
   every code example in doc/ is a test with `expect:` lines (from M1.5).

## Layout
src/backend (EDG IL → VIR) · src/vir · src/viper (VIR → .vpr + pos map) ·
src/driver · include/cerastes.h · tests/<area>/ · scripts/ ·
doc/ (user docs, Antora, published) · internal/ (developer docs, not published) ·
third_party/edg (EDG: the organization's fork, decision 0066) · third_party/silicon (Silicon + silver)

## Toolchain
- Pins and the reasons for them: internal/decisions/0001-toolchain-pins.md.
  scripts/bootstrap.sh is the executable form; change a pin in both.
- EDG twice: stock build in build/edg (cpfe, edg-smoke tests) and the cerastes
  configuration compiled by our CMake into build/cerastes-fe (build/cmake;
  decision 0002). The EDG macros live only in the `edg_config` target; every
  TU that includes EDG headers links it (IL layout depends on them). EDG IL
  facts we rely on: internal/il-inventory.md.
- EDG builds out of tree into build/edg; never build inside third_party/edg.
- EDG source changes: fork https://github.com/cerastes-verifier/edg-compiler,
  branch `cerastes` (decisions 0003, 0009, 0066), committed in the local clone
  ~/Documents/compiler (remote `cerastes-verifier`; its `origin`, the owner's
  personal fork mborland/compiler, is not cerastes's: never push cerastes work
  there); the owner pushes (`git -C ~/Documents/compiler push cerastes-verifier
  cerastes`). All cerastes EDG work stays in the organization (0066). The
  submodule pins that branch; an
  unpushed pin is fetched via the `fork-local` remote and reported NOT YET
  PUSHED (handoff: push the fork before cerastes). Uncommitted EDG work: build
  with CERASTES_EDG_SRC (0005). The pin moves, and upstream main is merged into
  the fork's `cerastes`, only in a session planned for it or on the owner's word
  (owner, 2026-12-23, question 1016): the fork's tip can need changes in cerastes
  first (internal/notes/m5b.md, "Owed by the pin move"). Fast-forward or merge,
  never rebase or force-push: old cerastes commits pin fork commits.
  NEVER open issues, PRs or Discussions against upstream edgcpp/compiler; the
  owner files them (draft the text in internal/handoff.md).
- A real upstream EDG bug (reproduced on unmodified upstream main) gets
  internal/edg_bugs/NNNN-*.md in the format of edgcpp/compiler#252 (see its
  README). Once fixed, it also gets a fork branch named NNNN, based on
  upstream main, holding the one discrete commit (with its test) that fixes it;
  the branch tracks and pushes to `cerastes-verifier`.
- Silicon needs JDK 17 (its sbt 1.6.2 cannot run on newer JDKs); use
  $CERASTES_JAVA, not the java on PATH.
- Z3 is the pinned 4.16.0 in build/tools, not Homebrew's z3.

## Conventions
- Commit to local `main` without asking (end of session, and after each
  change the owner asks for). Never push; the owner pushes.
- No `Co-Authored-By: Claude` (or any Claude attribution) trailer on any
  commit, here or in the EDG fork (owner, 2026-10-16).
- C++20 for tool code, in the owner's Boost style (0051): Allman (lambda bodies too), braces on every
  control statement, 4 spaces, `T* p`, `U` on unsigned literals, brace initialization (lambdas keep `=`),
  one declarator per declaration, no comment on a line with a brace (`{ // …`, `} // …`: the comment goes
  on its own line; owner, 2026-11-05); `scripts/format.sh` lays it out. EDG code follows EDG's own style in
  third_party/edg; tests and doc examples are never formatted.
- Test files start with `// expect:` lines; grammar and categories in
  tests/README.md (see also plan.md §0).
- Annotation names: never `assert` (macro collision); use `check`.
