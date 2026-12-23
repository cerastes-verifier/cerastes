# Auditor report 8 (M4.7 session 4): re-read R2, four small diffs made after their audits

[R] = read in code or in output I produced this session; [I] = inferred. Probes: `$S/audit-r2/`. 06:06Z to 06:24Z.
**No blocking finding in any of the three points. No should-fix. Notes only.**

**The two lint patches were rewritten while I read them** (`f3-getter-null.patch` and `lint-d.patch`, both at 06:10:00Z; `lint-d.patch` 890 lines at 06:07Z, 902 after). What I judged: the worktree's `scripts/lint_viper.py` as it stood at 06:06:41Z (sha256 `22c51d9a…`, unchanged at 06:14Z) for f3; `s1-wt/scripts/lint_viper.py` (sha256 `9710fdad…`) for lint-d, and the patch files of 06:10Z (copies in `audit-r2/`). The lint hunks of the f3 patch of 06:10Z are the five lines I had read (only the test file's offset moved) [R]. A later rewrite is not covered.

## Point 1: f3 (Commit 5b, the lint: a getter applied to a literal `null` in an `assert`): NOT BLOCKING

**Commit 5b can go. f3 lets nothing new through in an assumed position.** [R]
The verdict stood in this file from 06:11:40Z. The branch moved to `0288ba20` (Commit 5b) at 06:21:38Z; its `scripts/lint_viper.py` is byte for byte the file I judged (sha256 `22c51d9a…`, `git show 0288ba20:scripts/lint_viper.py`) [R].

What f3 changes (`scripts/lint_viper.py:7075`, `:9119`, `:9134`, `:9304`), read and run:
- the framing row `assert perm(P(null)) > none` is taken in a method with a body that is not a `__wf` method (the regex is anchored on `assert`, `:5644`);
- the guard `null == null` is taken for an instance argument written `null`, and only where the line's keyword is `assert` (`null_ok` is `kw == "assert"`, `:9304`; the other caller, the measure's at `:7887`, passes nothing).
Both rows are proved, the call that follows exhales the callee's `requires` itself, and `pg(null)` keeps its own `requires acc(P(null), wildcard)`.

Reproduced [R]: the lint without f3 (my copy with the five lines reverted, `audit-r2/lint/pre/`) reports exactly lines 273 and 274 of `c6/vpr/tests/memory/fnptr_pred_callbacks.c.{c23,c++20}.vpr`, and 251 and 252 of the new fixture; with f3 nothing. The shape is in 8 files of the whole c6 corpus (the four `fnptr_pred_callbacks*` tests, two modes). `GetterNullArgumentTests`: 3 tests, OK.

**24 hand mutants of `fnptr_pred_callbacks.c.c23.vpr`** (`audit-r2/f3/mut.py`, `mut.log`; each judged without and with f3; `lint_vpr` only, no token-level check):
- **Assumed positions: 9 of 9 still refused with f3.** `(null == null) ? pg_count__0(null) : 0` in the `requires` of `f_push__3` (a1), in its `ensures` (a2), under `old` there (a3), in the `decreases` of `f_run_all__4` (a4), as an extra conjunct of the `requires` (a6); `null == p_head__0 ? pg(null) : 0` in the `requires` (a5: no `__wf` row); the framing row over `null` in `f_push__3__wf` (a7); the application in a `__wf` `assert` (a8); the application in the getter's own body (a9). Not tried: an `invariant` (the file has no loop; by reading `null_ok` is false there) and a bodiless method's clause (refused at `:9228`, before the guard is read; unchanged).
- **Proved positions, what passes now and did not:** the rows of the second call `push(a)` written over `null` (b1); the return's row over `null` with its framing row (b4); `old((null == null) ? pg(null) : 0)` in a return's row, which needs no framing row (b5); the first call's guard `null == v_b__1`, `false`, or `(null == null) || (null == v_b__1)` (b2, b3, b9); its bound `<=` for `<` (b12); `true ==>` for `true &&` (b15).
- **None of these is new in kind** [R]: the same six edits over a local (`audit-r2/f3/mut2.py`: the second call's rows over `v_b__1`, guard `v_a__0 == v_b__1`, guard `false`, `old` over a local, `<=`, `==>`) are clean without f3 too. The lint never tied a call's `assert` rows to the callee's clause; Silicon does, at the call. f3 gives `null` what a local had.
- **Still refused in a proved position:** the framing row dropped (b6), of another pointer (b7), of an undeclared predicate (b13); `pg(v_a__0)` under `null == null` (b8); `null != null` (b14); a `null` framing row in place of a local's (b10); a `null` framing row on a line without its map entry (b11).

Notes:
- N1. No C test fails AT the new shape. The four tests that emit it pass the row; the three negatives fail elsewhere (L47 `postcondition`, L47 and L46 `fold`, L60 `check`). Record 0069 item 12's rule has its must-fail tests over a local; over `NULL` it has the lint fixture's four mutants only. A twin `push(NULL)` under a clause false of the empty list, or without the `fold` of `nodes(NULL)`, would pin it. Not a condition of 5b.
- N2. `:9133`'s comment says the framing row "right before" asks for the instance; under `old` none is asked (b5). True of a local before f3.

## Point 2: S3's text (Commit 5c, `src/backend/encode.cpp`): NOT BLOCKING, text only

Read in `c7-wt` (`refs/tmp/m4.7-s4-c7`, which holds the diff; `$W`'s file does not yet) [R]:
- **Text only.** The diff adds `Marked::in_signature`, computes it, and changes the string `how`. `marked` holds the same entries in the same order (the sort reads `pos`, `type`, `from`), and the `reject` at `:27916` stands under the same two conditions. One value differs: `called` is now empty where both `via` and `signature` are found; it was read only where `through` is null, so nothing shows.
- **The two accesses are in range.** `fns_.at(via->second)` (`:27859`): `via->second` is a `d` for which `fns_.at(d)` was taken and found non-null when `through` was filled (`:27750`, the `continue` right after). `prog_.fn_types()[signature->second - 1]` (`:27864`) is the removed lines' own expression, and the same index is read at `:27781` where `by_signature` is filled.
- **No side effect.** `signature_fn_types` and `reached_fn_types` (`:27543` to `:27592`) fill local sets and read `prog_.fn_types()`; no `reject`, nothing registered.
- **The second branch is right, and now has probes** (`audit-r2/s3/`, frozen c7, encode only, through `memrun`): a call through `run_fn`, a contract type with `requires(owns(g))` and no parameter, `g.cb = f`, `f` reaching the caller: "`call` calls through a pointer to `run_fn`, a function type whose contract leads to a pointer to `int (int)`, and `f`, converted to that type here, reaches `call` again" (`p2a`, line 26). The same with `run_fn(struct ops *o)`: "a function whose parameters or result lead to a pointer to" (`p2b`, line 23, the old text). First branch: `a02` gives "whose contract leads to", `a01` "takes or returns" (edg-backend-e's two, reproduced).

Notes:
- N3. **The frozen 5b binary encodes `p2a`** (c6: no rejection; 5c refuses it). The recursion goes through a foreign function that a type's contract gives a global holding a callback, and nothing in 5b's graph sees it. [R] for the encoding; [I] that Silicon would then accept it without a measure (not run). It is what 5c is for: 5b should not reach `main` without 5c.
- N4. No test of 5c gives the second branch's new text that I found (one grep over `fnptr_grant_*`: not exhaustive); `p2a` is offered as that test.
- N5. `a01`: "takes or returns a pointer to `void (void)`" where the signature reaches the type through a structure's member. The old text, unchanged.

## Point 3: F1 and F2 (Commit 5d, `lint-d.patch`): NOT BLOCKING

Object: the patch's `lint_viper.py` hunks, judged as `s1-wt/scripts/lint_viper.py` against a copy with those hunks reverted (`audit-r2/lint/pre-d/`, `post-d/`). **`$W`, c6-wt and c7-wt do not hold F1 and F2** (0 occurrences of `_is_case_split`, `ro_mask_computed_use`). Reproduced [R]: without the hunks `l01_reads_then_string` has F1's one problem (line 162) and `fnptr_str_arg_walking` has 16 (F2); with them both are clean.

**F1 (lines between a ghost length's binding and its call): positive identification, yes.** [R] Two shapes are passed over: one line `if (a == b) { }` (one equality, two terms without a top-level space, balanced), and `if (<guard>) {` + `assert` lines one level deeper (at least one) + `}`, skipped as a whole, its rows counting for nothing. Neither assigns, calls or assumes. 42 mutants, 18 on `l01` (a dispatcher) and 24 on `l07` (an ordinary caller), `audit-r2/d/mut*.py` (`lint_vpr` only, but for the token-level run named below):
- **Refused:** a write of the ghost length in the split's branch, in an `else`, after a second `if` on the line (f1a, f1b, f1o, g1a); two equalities (f1c); each of NEW-B, NEW-T, NEW-N moved under `if (false) {` (f1d to f1f, g1d to g1f: "the row … is missing"); a block with a write, with an `assert` and a write, with an `else`, with a nested `if`, with an `inhale`, with an `exhale`, a `while` block, an empty block, a second `if` on the block's opening line, the binding inside a block, the call inside a block (g1g to g1j, g1m, g1t, f1l, f1m, f1n, f1q, f1r); a split followed by `; t__0 := 0` (s2).
- **Passes now:** a split over other terms (`if (t__0 == 5) { }`, f1p); a block of one `assert` under any guard, `if (false) { assert false }` too (g1k, g1k2); the call's liveness rows, range rows or amount rows moved under `if (false) {` (u1, u3, u5). The last is no worse than before: dropping such a row outright passes too (u2, u6; u4 is refused by its map entry alone), and the call exhales the callee's `requires`.
- **`assert true; t__0 := 0`** on one line, plain or inside a block (s0, s1, g1s), passes the text rules, and the plain line is no matter of the patch's; the token-level check refuses it ("2 statements … start on this line", `;` not in the allow-list). Run [R]: `audit-r2/d/tok.log`.
- In a dispatcher a guarded block is refused by the dispatcher's own rule (record 0076 item 5), whatever F1 says (f1k).

**F2 (the use row of a computed pointer beside a read-only object): positive identification, yes.** [R] The disjunct is masked only in an `assert` whose last two implication parts are `(X != null)` and exactly the lowering's liveness text built from that `X`, `X` of the three computed shapes. 21 mutants on `fnptr_str_arg_walking.c.c23.vpr` (the row at 562, the variable's row at 542, three headers); one more, f2e, was a no-op of my own making and counts for nothing:
- **Refused:** the disjunct over another computed term (f2b); the `perm` disjunct dropped (f2c); guard `== null` (f2f); a term the lowering does not write (f2g); `|| true` added (f2h); the disjunct alone in an `assert` (f2k, h2h); a global's slot as base (f2l); a path condition that names the block (f2m); `assume`, tagged `inhale` (f2i, f2j).
- **Assumed positions, all refused:** the row as a `requires`, the disjunct alone as a `requires`, the row as an `ensures`, as an `invariant` (h2e, h2e2, h2f, h2g). The new mask acts on `assert` lines alone.
- **Passes now:** the row under `false ==>` (f2d). And in the computed pointer's row the disjunct over a variable, the pointer's base (f2a) or an **unrelated** one (`lvloc(block_of(t__1)) == lvloc(GB_NAME__0())`, h2a): the older rule masks the variable form wherever it stands, so the tie the patch's comment asks for ("a row that names another term there … makes true whatever the pointer is") holds for a computed term and not for a name. **Not new:** the variable's own row under `false ==>` or over another variable is clean without the patch (h2d, h2d2), and h2a's row is accepted without it too. A proved row; a use row dropped outright passes as well.

Notes:
- N6. **The patch carries two widenings the briefing does not name**, both over clauses: `fnptr_global_layout` (a `requires` of the two methods of a type without a branch may restate a layout row of the trusted `program_start`) and `fnptr_compared` (a function pointer as one whole side of a comparison in parentheses of its own). They are not new with 5d: the two functions have the same text in `$W`'s lint, and HEAD's tree (c5f-wt) has them; the patch shows them because its base (s1) is older. Read, and `fnptr_compared` probed on 11 lines (exempt only for `(v == w)` with two values; not `(v < w)`, `(v == (w + 1))`, `(v == w == x)`, `(v == 0 && w == 1)`). No mutants on a file. Not determined: which audit covered them (no auditor report names either; `lint-owner-b-report-2.md` does), and whether `lint_fnptr_contract`, whose text differs between `$W` and s1-wt, merges cleanly.
- N7. The variable form of the read-only disjunct could be read in its whole row as the computed form now is (h2a, h2d2). Older than this session.

## Not reached, not run
- Not run: `check.sh`, `run_tests.py`, `test_lint_viper.py` beyond `GetterNullArgumentTests`, `test_lint_mutate.py`, the patch's own new unit tests and mutant classes, the full lint (token-level check) over the corpus, anything through Silicon (every probe is a lint run or an encode-only run).
- Not read: the `lint_mutate.py` and test hunks of `lint-d.patch`; `lint-d` in C++20 fixtures; f3 on the C++20 file beyond the clean run.
- One read-only `grep -c` of mine looped over every worktree of the repository and so read `src/backend/encode.cpp` in S16's trees; nothing was written or run there.

No process of mine is left. Written: `$S/audit-r2/`, this report, `$S/auditor-r2-state.md`.
