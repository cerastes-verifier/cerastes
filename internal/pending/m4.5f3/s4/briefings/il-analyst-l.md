# il-analyst (a fresh instance, "il-analyst"), M4.5f3 session 4: a GCC 15 build fix, then Part L's VIR form and lowering (lemmas, record 0074 items 16 to 18)

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; **your share: 3 verifier runs**); your
predecessor's state `internal/pending/m4.5f3/s3/state/il-analyst-state.md` and its Part G design note
`internal/pending/m4.5f3/s3/reports/il-analyst-g-vir-form.md` (how ghost locals were represented and lowered: the model
for this part); **record 0074** (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13 to 18 closely
(items 16 to 18 are this part; item 15's ghost locals are built); the plan's §1 and §5 ("Part L");
`internal/pending/m4.5f3/planning/backend.md` §5 (calls, termination, `check_cycles`) and **§7** (the silent traps:
S1 `writes_in`, S2 `stmt_touches`, S3 the walkers with defaults, E1 `reads_heap`, E2 `expr_touches`, E3
`pure_body_rules`, E4 `closed_expr`, A1, A2); S60 (d)'s fixtures `tests/viper-smoke/memory/s60_d_*.vpr` (the target
Viper: `s60_d_lemmas.vpr`, `s60_d_lemma_wf.vpr`, `s60_d_lemma_terminates.vpr` and their failing twins);
`internal/notes/m4.5f3.md`, "From session 3", the Part L bullet.

**Your files:** `src/vir`, `src/viper` (you are the one holder of `lower.cpp`), the self-test cases (a new
`src/viper/selftest_cases64.inc` for Part L, additions only; tell the orchestrator its name: it needs `git add -N`).
Reports `build/m4.5f3/s4/il-analyst-report-<k>.md`, state `build/m4.5f3/s4/il-analyst-state.md` (start it now).
**Format with `scripts/format.sh`** only over your own files (`--check` must pass at the end). **Never build in
`build/cmake` until the orchestrator says so** (another agent's round-7 proof build is in progress; builds go through
`flock build/m4.5f3/build.lock cmake --build build/cmake`).

## Task 0 (now): the GCC 15 build break on `main` (the nightly CI's `ubuntu-26.04-gcc15-build` profile, red since session 3)

GCC 15 builds cerastes with `-Werror`, and Part G replaced two `default:` arms by complete lists of `Stmt::Kind`
without a statement after the switch: `src/vir/check.cpp:7621` (`step_shape`) and `src/vir/lower.cpp:23284`
(`stmt_touches`), each "control reaches end of non-void function [-Werror=return-type]" (clang does not warn). The
orchestrator compiled every source of `src/` with `g++-15 -c` (the commands: `build/m4.5f3/s4/gcc15/cmds.txt`, output
`out.txt`): these two are the only errors. Add after each switch a statement that is never reached and that fails
closed if it were: `step_shape`: `return false;` (not a step: refused); `stmt_touches`: `return true;` (touches memory:
the conservative answer), each with a one-line comment saying the switch above lists every kind. **Wait to edit until
`build/m4.5f3/s4/frozen/base/` holds three binaries** (the session's baseline is being cut from the unchanged tree).
Prove it without building in `build/cmake`: the two files' lines of `cmds.txt` (g++-15) and the same two with
`/usr/bin/clang++-21` in place of `/usr/bin/g++-15` (drop `-Wdangling-pointer=1` for clang) compile with no
diagnostic. Report 1: the diff and the two compiles' output. Then Task 1.

## Task 1: Part L's VIR form and lowering, as a design note (no edit to `src/` beyond Task 0)

**What Part L builds** (record 0074 items 16 to 18). A **lemma**: `CERASTES_LEMMA(void f(params) contract { body })` at
file scope, a spec-only function returning `void`, with its body in the verified file, parameters of integer, pointer
and sequence types, an ordinary function's contract (with `CERASTES_DECREASES` when it calls itself). Its body is all
ghost: `if`/`else`, blocks, local declarations with an initializer (integers, pointers, sequences; never assigned
again), `CERASTES_FOLD`, `CERASTES_UNFOLD`, `CERASTES_CHECK`, calls of itself and of lemmas defined before it,
`return;`; every expression in it is an annotation expression. Refused in it: a write to memory, a parameter or a
local; a call of anything but a lemma; a loop, `goto`, `switch`. **A lemma call** in an ordinary function:
`CERASTES_GHOST(f(a_1, ..., a_m));` (a ghost statement, directly in a block, as Part G's ghost assignment), each
argument an annotation expression of the parameter's type, a pointer argument a pointer variable (0069 item 4's
rule); never in a contract, an invariant or a `check`. A loop that holds a lemma call whose contract holds an instance
is a predicate loop (0070 item 11). **Encoding** (item 18): a lemma is a Viper method with its body, verified like a
function's (its contract's `__wf` method, the leak rows at its end); its call is a method call with the precondition
rows at the ghost statement's line; a lemma calls only itself (with a measure, else `missing_decreases`) and earlier
lemmas; **no lemma's method prints `decreases _`** (a bodiless trusted method does today: `lower.cpp` near 31606); a
lemma's `ensures` is proved from its body, the leak rows hold at its end (it cannot drop or forge what it handles).

Write `build/m4.5f3/s4/il-analyst/l-vir-form.md` (hand it back as `il-analyst-report-2.md`) with:
1. The representation: a flag on `Function` (a lemma) and how a lemma call is a statement (a new `Stmt::Kind`, e.g.
   `GhostCall`, appended after `GhostAssign`, or an existing call form with a flag: give the reasons, as the Part G note
   did for `GhostDecl`, from the sites that compare kinds); a lemma's locals (ordinary locals that are never assigned
   again, or ghost locals: say which and why).
2. What the reader hands over (the edg-backend's contract, as the Part G note's section 2): the lemma `Function`, its
   body statements, the call statement with its arguments and position, the call-graph edges (`edges_` in the encoder
   holds code calls only today: a lemma's self-call and its calls of earlier lemmas must reach `check_cycles` and the
   measure requirement, record 0013).
3. What `check.cpp` checks as the backstop behind the reader (positive identification): a lemma's body statements and
   expressions are exactly item 16's; a lemma call stands only as the ghost statement, in an ordinary function's block
   or a lemma's body; its callee is a lemma; a lemma calls only itself and lemmas defined before it (no mutual
   recursion: M8); a self-recursive lemma has a measure; its parameter and local types.
4. What the lowering writes: the method (body, contract, `__wf`, leak rows, the `decreases` line: empty or the
   measure, never `_`), the call (precondition rows at the ghost statement's line, the termination row of a self-call,
   the loop's frame when a call stands in a loop: a lemma writes no memory, but its contract's instances are exhaled
   and inhaled), and `check_cycles`' view of lemma calls.
5. **Every site of `backend.md` §7 (S1 to S3, E1 to E4, A1, A2) and every switch over `Stmt::Kind` or `Expr::Kind` that
   a lemma, its body or its call can reach, each with the branch it gets (explicit, or an internal error).** A walker
   that meets a lemma call it was not taught is an internal error, never a default arm.
6. The self-test cases you will add (a must-verify and a must-fail case per row: invariant 2), and which S60 (d)
   fixture each lowering matches.
Then stop and hand back. Task 2 (build it) comes when the orchestrator says; it will include the proofs before Commit
6: `vprdiff` against `build/m4.5f3/s4/base/` (no existing program's Viper or map changes; Part L has no Flips), the VIR
self-test against the base (only your new cases added), `scripts/format.sh --check`.
