# il-analyst-c3, report 1 (S16 session 1, lane C, phase 3: conditions (T) and (H))

S = .claude/worktrees/s16/build/s16/s1, L = S/lane-c, A = S/il-analyst-c3.

## 0. Outcome
- [R] (T), (H) and finding 3 are built in L and frozen in S/frozen/c2 (README written). The re-proof holds: no correct program was found that the rule sends to an error.
- [R] The holder probes confirmed the advisor's model before any code: base verified, c1 exit 3 at the call; on c2 verified with the file's Viper byte-identical to the base's.
- Nothing needs a decision. Audit C not run by me.

## 1. Holder probes (A/holder, c23)
| probe | base | c1 | mine |
|---|---|---|---|
| h_c1_lit (get reads "abc"[0]) | verified | exit 3, internal check: precondition of `get`, line 35 | verified, Viper = base |
| h_c1_ro (get reads K[1]) | verified | exit 3, the same for `get` | verified, Viper = base |
| h_c2_ro (`const char *q = K; if (p == q) return getk(p);`) | verified | exit 3, precondition of `getk`, line 19 | verified, Viper = base |
The front end rejects `p == K` as written (`unsupported_expression`), so q is a pointer local.

## 2. The diff (git -C L diff --ignore-submodules=all; on top of il-analyst-c2's)
- src/vir/lower.cpp: `Fn::runs_last`; static `calls_in`, `nothing_runs`, `calls_run_last` (before `gives_back_reads`); one line after `collect_local_inits` in the method lowering; `older_text` now starts with
  `atom != Reads || fn_.runs_last.count(&e) == 0 || holds_blocks(callee)`, and `is_struct()` stands above the C2 line. Comments updated.
- src/viper/selftest_cases79.inc: 11 new cases (10 `s16c_t_*`, `s16c_h_callee_holds`); 12 old kept, expectations unchanged.
  Old text check corrected: it searched the whole file for `? (write / 2) : none`, and a holder's loop snapshots carry the same term, so loop cases were judged by the loop, not the lend. It now reads only the lines that bind a lend's amount (`t__N := ...`) and fails if there is none.
- src/viper/selftest.cpp: unchanged since c2.

## 3. (T) as built: where it could be read differently (please check against the record)
- Walk of the body from the end, every `Stmt::Kind` named: Decl/Assign/ExprStmt/Store/Check/Fold/Unfold/Ghost{Decl,Assign}: clean after stays clean if the statement holds no call; a `Return` restarts clean; `If` needs both arms; a loop: body and step walked with "not clean", and nothing before the loop is clean.
- A call = `Expr::Kind::Call` or `Apply` (a pure function's application, counted out of doubt). `ArrayZero`, `ArrayCopy`, `GhostCall`, `Break`, `Continue`: not clean. `Switch`, `Case`, `Goto`, `Label`: the function's set is empty.
- Stricter than the record: a call qualifies only if it is the ONLY call among its statement's expressions (so also not beside a sibling call).
- `do { } while (0)` is walked as straight-line code, not as a loop (`do_once`: no snapshot, no back edge).
- Not counted: the `alloc_`/`zero_arr_` method calls the lowering writes for a cell or a zero-filled array; they take only the fresh block's own permissions.
- (H) is `holds_blocks(callee)` (the same test as `!held_groups(callee).empty()`, without building the groups).
- Finding 3: no VIR program has a group-rooted structure pointer (literals are characters, read-only arrays are scalars), so the moved `is_struct()` test has no case. [I]

## 4. Proofs
- [R] Build under build.lock clean; `scripts/format.sh --check`: 142 files conform.
- [R] Self-test: 4861 lowering cases (4838 base + 23 s16c), 1418 rejections, 0 problems; no file common with base/st differs. The 23 s16c cases through Silicon (run_tests, -j 1): 23 passed, 0 failed.
- [R] Regeneration (A/regen, A/regen.log): 12882 expected, 12882 written; against base/vpr 25660 common files, 0 differ, 0 missing; 104 new, all the 26 `heldgroup_{pred,alias}_*` tests.
- [R] Silicon on the c2 build, c23 (A/silicon.log): 36 runs, 24 verified, 12 `permission` (exit 1), 0 exit 3. Two of the 24 are the base's runs of a1/a2.
  - n1, n6, n7, n8 and the holder probes: verified, Viper = base (n2, n3 also identical; not rerun).
  - T-C2: the 16 probes whose Viper differs from base: every correct one verified, every `_keep` `permission` alone (w8k too). The other tc2 probes are byte-identical to base (e_loop, e_loop_keep now too: a continuing loop); p_reqK, p_reqK0 are front-end rejects.
  - p2 verified, p3 `permission` alone. p5, p6 are now base text ((H): `g` reads a literal).
  - T-C1: of 45 probes 7 differ from base: r3reads x4, x_twolit x2, x_twice_ok: correct verified, keeping `permission` alone. x_twice_ok differs from c1 too (first lend own, second older): verified.

## 5. My attack (A/attack; a1, a2 verified on base AND on c2; older text in 14 of their functions)
- a1 (C1): two params that may be one cell with the promise on one; lend in both arms; `?:`; `&&`; `return` in `do {} while (0)`; recursion with a holding `f`; two older sites; one older and one own site; `get2(p, p)` beside literal and read-only array; a read of `*p` after the lend.
- a2 (C2): `p == a && p == b`; two lends in the branch with `q != a`; a `[[noreturn]]` callee last; `return` inside a loop inside the branch.
- a3 (no Silicon): `h(get(p), 1)` and a callee holding only through its own callee keep the base's Viper; only the lend that qualifies differs.

## 6. For the auditor, attack first
1. The premise for correct programs: the older text differs only where a callee keeps the cell, and then every return fails. Find a path after the lend on which something other than the return reads the share: a row the lowering writes between the call and the return (scope exits, leak rows, `decreases`).
2. The `do {} while (0)` choice and "a `Return` restarts clean" inside a loop (the lend's state is then the loop body's).
3. `runs_last` is keyed by the call node's address: a lowering that copies the node would silently take the own amount (safe direction).
4. Merge M: one more per-function set beside `equated`/`local_init`.
Still listed, fail closed (exit 3 as on the base): a keeping callee that holds a group, or whose lend is followed by a call or a loop.

## 7. Processes, files
None of mine running. No git add. State: S/il-analyst-c3-state.md. c1 is superseded; lane-c/build links point at frozen/c2.
