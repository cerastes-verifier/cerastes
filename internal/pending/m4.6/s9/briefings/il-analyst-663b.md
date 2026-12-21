# il-analyst-663b (M4.6 session 9; replaces il-analyst-663): rule P, a pointer comparison in a trusted contract (question 663)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `il-analyst-663b`: report
`$S/il-analyst-663b-report-<k>.md`, state `$S/il-analyst-663b-state.md`, scratch `$S/il-analyst-663b/`. **Machine share: 2
verifier runs; builds `-j 8`** through `flock $W/build/m4.6/build.lock cmake --build $W/build/cmake --target cerastes
cerastes-vir-selftest -j 8`.

**Your files (no other):** `src/vir/check.cpp`; a new `src/viper/selftest_cases73.inc` (then `git -C $W add -N` that one
file only: the orchestrator's commit needs it tracked; nothing else is ever staged by you); its registration in
`src/viper/selftest.cpp` (the include and the call, as `selftest_cases72.inc` is registered). `src/vir/vir.h` only if
a helper declaration is unavoidable (say why in the report). Nothing in `lower.cpp`: a second il-analyst designs
question 668 there and will edit it after your snapshot is cut.

**The rule** is decision 0037 item 12 as amended this session: read
`$W/internal/decisions/0037-pointer-parameters-and-contracts.md` item 12, the paragraph "Amended in M4.6 session 9" —
it wins over every design. The design it comes from: `$W/internal/pending/m4.6/s8/662/design-P.md` (all of it: §2 the
walk and verdicts, §3 the escapes, §5 the mirror) and the predecessor `design-B.md` §1 to §3 (where the rule lives,
the null exemption `lower.cpp:7545`, the S1 to S3 forms, `contract_atoms`, `atom_place`, `bool_core`, `vir.h:1699`).
Probes from session 8: `$W/internal/pending/m4.6/s8/662/probes/` (`pc.c`, `pc_polar.c`, `pc_polar2.c`, `e1`..`e6`,
`pure_ne.c`, `req_ne.c`).

**Differences from design-P that the record makes** (build the record's):
- The `requires` mirror **is built**: in the same functions' `requires`, an occurrence is accepted iff STRONG or
  STATED; WEAK and unstated VALUE occurrences are refused (design-P §5).
- The message cites **decision 0037 item 12 only** (design-P's "record 0075 item 18" is the lint's item: wrong). The
  message: "a comparison of two pointers in the contract of a function without a body must say which object a result
  or a stored pointer designates (`r == p`, `*pp == old(*pp)`), only weaken the claim (`!=`), or compare pointers that
  the contract shows are not one past the end of their objects; this one would read the model's identity as C's
  equality (decision 0037 item 12)", with a short tail per refusal: "(its answer is used as a value)", "(it asserts
  that two arguments are equal)", "(two equalities of one result or stored pointer joined by `&&`)", "(an operand of
  no accepted form)", "(the `pure` function '<name>' compares pointers)", and in a `requires`: "(a trusted `requires`
  may assert an equality, not a difference)". Keep the whole on one line as `encode.cpp:45100-45130` reports a
  `check_program` problem; check the C line it prints is the comparison's.
- STATED operands are **exactly** a bare parameter (or `old` of one) or a `GlobalAddr`: `p + i` is never stated, even
  beside `reads_range(p, n)` (a + 2 beside a range of 2 is one past the end).
- The chain rule spans the clauses: the clauses of the `ensures` are one root `&&`.
- Scope: positive identification of the trusted functions (`body == nullptr`, `trusted_reason` set, not `pure`, not a
  predicate, not a lemma). If you find another kind of function whose contract is assumed and not proven (a bodiless
  `pure` function or lemma that the encoder accepts, a `noreturn` view, a getter), report it: do not silently exempt it.

**Steps.**
1. Read, then write your implementation plan into your state file (which helpers, where called, the place key of an
   output, how the chain rule finds the nearest common position). **Wait for `$S/go-663.md`** (the orchestrator writes
   it after the advisor's read of the record) before editing `src/`.
2. Build the rule and the mirror; self-test cases in `selftest_cases73.inc`: rejection cases (`rc`) for every refused
   class of the record (value, two inputs, two outputs, chain across `&&` and across two clauses, not-owned load,
   non-bare stated operand, `pure` body direct and transitive, `old(a == b)`, `!(!(a == b))`, the mirror's weak and
   value forms) with a fixed `must_contain` fragment; accepted builds for weak, stated (each S form), designation
   (result, member of the result, owned load, `?:` arms, the chain's `||` form), the mirror's strong and stated forms,
   a null comparison. A description never starts with a header key (common rule 11).
3. `scripts/format.sh --check`; the self-test binary into a scratch directory (0 problems); freeze `cerastes`,
   `cerastes-fe`, `cerastes-vir-selftest` into `$S/frozen/p/` with SHA256SUMS and a README written last. Report 1.
   Do not run `run_tests.py` yourself: the orchestrator schedules the new cases' Silicon runs (one runner at a time).
4. The orchestrator resumes you for the audit's fixes, if any.

A comparison the walk cannot classify is refused (fail closed). If the record's rule cannot be built as written, or a
form of the suite you see would flip beyond the two `old_loop_entry` tests, STOP and report.

**You replace il-analyst-663** (context limit). Its first build is in the worktree (`src/vir/check.cpp`'s
`TrustedPointerEq`, `src/viper/selftest_cases73.inc`, the registration in `selftest.cpp`); read its state file
`$S/il-analyst-663-state.md` and report `$S/il-analyst-663-report-1.md` first. **Your go is `$S/go-663b.md`: it exists;
build what it lists now** (steps 1 and 3 of the briefing above are done; step 2's cases are extended by the go file).
Ignore the briefing's "Wait for go-663.md". The first build's frozen binaries stay in `$S/frozen/p/`; yours go to
`$S/frozen/p2/`.
