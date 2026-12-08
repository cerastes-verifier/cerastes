# Audit B, round 1 (soundness-auditor): Part B of record 0071 (items 6 and 9, F4)

(Saved by the orchestrator from the auditor's hand-back, verbatim in substance.)

Snapshot `build/m4.5f4/s2/audit-B` (dcaed298 over 51bf9899); probes with the frozen `build/m4.5f4/s2/b2/bin` (md5
equal to `b2/frozen.md5`). Time used: 00:39Z to about 01:10Z. One probe run at a time throughout.

**Verdict: no blocking finding.** No program built verifies wrongly. All seven checks HOLD, with the qualifications
under checks 1 and 7. Five should-fix items and four nits.

## Disclosure: wrote into the worktree by mistake, and undid it
First probe runs used `--keep-vpr` with the worktree root as the working directory: 16 files (`a`, `b2`, `l02`, `l03`,
`l06`, `l07`, `l08`, `l11`, each `.vpr` and `.vpr.map`) written there 00:45Z-00:48Z, found ~00:49Z and moved by name
to `/tmp/claude-1000/auditB/vpr/` (each checked untracked, timestamped inside the runs, its `.map` naming the probe
path). `git status` then showed nothing of the auditor's. Later runs used `--keep-vpr=/tmp/claude-1000/auditB/vpr/...`.
No process running; advisor never called; `cerastes-vir-selftest --help` never run.

## Findings
### Blocking: none.
### Should fix
- **SF1. Reader paths of item 6 with no test (invariant 2).** No must-verify/must-fail pair for: the `descend` path
  (`list_derefs_stmt` through `If` bodies and `Block`s, encode.cpp ~:26775-26795: a conditional or comma expression
  statement; probes `k_comma`, `k_cond_stmt` verify); the `StoreE` branch (`list_derefs` ~:26712: `n->value += 2;
  n->value++; --n->value;`, `k_compound` verifies); `assert(e)`, `else if`, a statement in a `switch` body; a `for`
  initialization as an expression (`l/l03.c`) and as a declaration (`n/n05.c`): both verify, the unfold before the
  loop (`vpr/l03.vpr:56`, the `while` at :66).
- **SF2. `do { } while (0)` holding an inserted `unfold` is accepted and lowered straight-line**, in neither the record
  nor a test. `is_predicate_loop` is false for `LoopForm::DoOnce` (vir.cpp:2627), `predicate_loop_ok` passes it,
  lower.cpp:25237 sends it to `do_once` before the inserted-fold check at :25277. Sound (`l/l02.c`: `f` verifies,
  `g`'s `CERASTES_CHECK(0)` fails at line 23); nested in a real loop it is refused naming Part C (`n/n07.c`). Fix: state
  the do-once exception in the record and add a pair of tests.
- **SF3. A variable assigned in the statement that dereferences it fails closed with a misleading message.**
  `if ((m = n->next) != NULL && m->value > 0)`: `b2.c:98: error: permission: reads m->value without owning it: the
  object it points to may have ended, or m may be one past the end of its object`. The unfold of `m` stands before
  the statement, over `m`'s old value (`m = n->next, m->value = 1;` alike, not probed); it may open the node the old
  value pointed to, harmless (the fold on demand closes it one node deep). Not in the listed limits. Fix: a listed
  limit with a pin (M8), or a refusal. Not affected: `struct node *m = n->next, *k = m ? m->next : NULL;` verifies.
- **SF4. The record's listed limit for `&v->m` does not match what is built.** Record: "the ordinary `permission`
  error at the read". Built: `m/m07.c:9: error: null-dereference: forms &n->next, but n may be null or point past
  the end of its object` (although `n != NULL` is known), then `m07.c:10: permission` at the write through the
  pointer. Pinned so by the test-mutator (its report 2 item 3). Fix: amend the record and `internal/encoding.md`;
  consider the wording ("may be null" of a pointer proved non-null).
- **SF5. The b2 proof run does not itself show the rejection corpus identical to base** (`rej done ... rc=1`, 7
  header mismatches, 23 "added", the test-mutator's files landing during the run). Sorted comparison: 0 lines of
  `base/rejections.tsv` missing or changed in `b2/rejections.tsv`; 25 added lines all in 11 new `own_list_reject_*`
  files and `fold_owns_block_two_args.cpp`; the 7 mismatches are first drafts since corrected. Fix: rerun
  `rejections.py --base` on the settled tree before Commit 2.
### Nits
- **N1.** encode.cpp:27213 says "an ordinary rejection (exit status 1)"; every such refusal exits 2 (internal/encoding.md
  says 2); the briefing's "exit 1" is 2 too.
- **N2.** internal/encoding.md claims `v[i].m` and `v->t.x` get an unfold; `n[0].value` is refused first (M4.8, 0064
  item 2) and a list node holds no array or by-value structure (item 1): the `ElemAddr` root and the
  `ArrayZero`/`ArrayCopy` cases of `list_derefs_stmt` are dead today. Harmless.
- **N3.** A loop with a list hand-over names Part C only when its invariant is written (`l/l09.c`, `h/h2.c`: 0070 item
  11's text; `n/n03.c`: Part C then "invariant holds a permission or block atom (M8)"; `n/n06.c` the dispose shape adds
  `missing_decreases`). All exit 2; none lowered.
- **N4.** A loop with no measure reports `missing_decreases` in place of item 6's condition/step refusal. Rejected
  either way.

## The checks
1. **Rules keyed on fold/unfold see the inserted one: HOLDS** (do-once: SF2). Kind-keyed sites never read `inserted`:
   vir.cpp:540-541, :2604; check.cpp:4601-4602, :9221-9222; lower.cpp:19969-19970, :22453-22454 (`stmt_touches`),
   :23303-23304 (`writes_in`). `inserted` read only at check.cpp:4613, lower.cpp:10426, vir.cpp:2513 (used by
   encode.cpp:27214, lower.cpp:25277). `predicate_loop_ok` runs for all three loop forms (encode.cpp:32327, :32362,
   :32428). Walkers follow every child field. Blame paths probed, none found (address taken after the dereference:
   `permission` at the read, `r/r2.c:10`; a `static` local pointer refused at the contract, `r/r3.c`; an `owning`
   parameter: `param_unmarked` = the checker's `pointer_var_unmarked`, check.cpp:1601-1625).
2. **The guard cannot skip an unfold and let a wrong program verify: HOLDS.** `a.c`, 18 errors, same in C++20:
   feasibility `a.c:22 check`; value across a hand-over `a.c:31 check`; two variables freed twice `a.c:41
   invalid-free`; one list handed over twice `a.c:52 permission`; open node never freed `a.c:62 leak`; write through
   an alias after hand-over `a.c:70 permission`; variable equal to a site parameter handed over `a.c:81 permission`;
   `n->next = n` then return `a.c:90 permission`; two instances two unfolds `a.c:98 check`; after written unfold+fold
   `a.c:110 check`; node folded into its predecessor then used after a call `a.c:123 lifetime`; `n->next` assumed
   unchanged across a call `a.c:134 check`; owning member second (`struct node2`): `b1` verifies, `a.c:157
   invalid-free`, `a.c:167 check`. Both member positions emitted correctly (`vpr/a.vpr:105`, `:1064`). `v` null:
   `null-dereference`. No `inhale`/`assume` in 18 probe Viper files nor in the 120 b2 files with a list predicate.
   **Cell test needed for soundness? No**: a skipped unfold leaves every later row to fail on its own; the guards
   differ only where the node's cell and `P(v)` are both held (more than `write`); measured: conjunct removed from
   all 30 guards of `a.vpr` and 13 of `q1.vpr`, same 18 errors and none for `q1`; `two_open` in `q/q1.c` gives no
   false alarm.
3. **No statement kind dereferences a node without the rule, a refusal or a listed limit: HOLDS.** Unfold inserted,
   verifies (`b2.c`): comma, `?:` as value and statement, compound assignment and `++`, `(*n).value`, `return (n->value
   = 3)`, a switch-body statement, `use(n->value)`, two declarators, `assert`, `else if`, `sizeof`; typedef'd and
   `const` pointers (`t/t2.c`); a label reached by a forward `goto` (`q/q1.c`). Refused: `n[0].value`, `(n + 1)->value`,
   `n[-1].value` (M4.8); `sink(n->next)` (M8, 0069 item 4); backward `goto` (`l/l05.c`); `memset`/`memcpy`/`realloc`;
   a call through a function pointer; `struct node tmp = *n`, `*n = *m` (M8, item 3); a pointer conversion; C++
   references, a declaration in an `if` condition, a statement expression, a lambda; a dereference in a `while`/`do`/
   `for` condition or step (`l/l17.c`). Listed limits, each an error: `(c ? n : n)->value` (`b2.c:121 permission`),
   `free(n->next)` (`b2.c:127 invalid-free`), a `switch` condition (`m/m16.c:9 permission`), `&n->next` (SF4), a
   global pointer (`m/m04.c:9 permission`). An ordinary loop reaching an open node through an unnamed form (`l/l07.c`,
   `l/l08.c`) is accepted with the node's cells as checked invariants and the later `check` fails (sound). A store
   through an alias of the owning member that drops the rest: `leak` (`m/m08.c:13`).
4. **The written forms: HOLDS.** Argument rule (`w/w2.c`, eight shapes, each `unsupported_annotation`: a global, `*pp`,
   `n->next`, `n + 0`, a cast, `(void *)0`, `0`, `nullptr`; plain-structure and stack-pointer refusals in
   `b2/rejections.tsv`). Rows: block row `w1.c:34 permission`; nested row `f5.c:74 permission: folds the list n owns
   without holding the list n->next owns`; unfold of a possibly null list then deref `w1.c:40 null-dereference`; fold
   with `next` NULL while the rest is held `f5.c:65 leak`; fold over a site parameter then the `ensures` site `w1.c:14
   permission`; one node folded and handed over twice `w1.c:49 permission`. Three nodes with two written folds and
   one on demand verify (`h2`, `f/f5.c`). Feasibility: `check(0)` fails after written unfold+fold (`f5.c:10`), unfold
   alone (`f5.c:17`), the two-deep sequence (`f5.c:32`).
5. **F4: HOLDS.** `f/f1.c`: `cerastes_owns_block(n, 4)`, `cerastes_owns`, `cerastes_reads`, a user function,
   `cerastes_owns_array` each `fold_callee_not_predicate`; `n == NULL || cerastes_owns_block(n)` and
   `!cerastes_owns_block(n)` `fold_argument_not_call`. `f/f2.cpp`: `x::` and `holder::cerastes_owns_block` keep the pin,
   `::cerastes_owns_block(n)` admitted. `f/f3.c`: the program's own `cerastes_owns_block` keeps the pin.
   `heap_call` tests `declared_in_cerastes_header` (encode.cpp:24777).
6. **Behaviour-neutral without a list predicate: HOLDS (reproduced).** 8990 entries; 78 `.vpr`, 86 `.map` differ;
   none without a list predicate; each `.vpr` = base minus 224 guarded blocks; maps: 224 `unfold.failed internal`
   rows, renumbering, 230 rows of the reworded value message; no row changed id, category, file, line, column. VIR
   self-test rerun: 4252 / 955 / 0 problems. Rejections: SF5.
7. **Refusals naming Part C: HOLDS for "never lowered as an ordinary loop"** (exit 2; N1, N3). `while` (`l/l01.c`),
   with a `switch` inside (`l/l13.c`), `do ... while (cond)` (`l/l15.c`), invariant written (`n/n04.c`), do-once inside
   (`n/n07.c`); hand-over call in a body refused (`l/l09.c`, `h/h2.c`), in a condition or step `unsupported_expression`
   (`h/h1.c`, `h/h3.c`, `h/h4.c`, `l/l16.c`); a loop with a written list fold/unfold refused (`l/l10.c`).

## Reproduced / not reproduced / not determined
Reproduced: the md5; the regeneration classification; the self-test totals; F4; the argument rule; edg-backend
report 2's per-kind table except as SF1-SF3 and N2 qualify it; the il-analyst's mutation (b). Not reproduced:
`format.sh --check`; the test-mutator's runs; the mutation lane; the lint (Audit BL). Not determined: whether the
`stmk_decl` and `stmk_init` hooks (encode.cpp ~:32241-32254) are each exercised by a test (P11: a C++ local with a
non-constant initializer is a decl + `stmk_init` pair); a `--cerastes_walk` listing of own_list_unfold_decl.c in each
mode would settle it. Probes: /tmp/claude-1000/auditB/.

## Addendum (the auditor's second delivery, 01:12Z): the guard mutated by hand
After the lanes ended the auditor rewrote every guard of four probe files five ways and ran Silicon with
`--exhaleMode=2` (`/tmp/claude-1000/auditB/mut2/`, 24 runs, four at a time):

| Probe (methods that must fail) | no cell test | no instance test | no null test | always unfold | never unfold |
|---|---|---|---|---|---|
| `a` (16; 18 errors) | 18, same methods | 18, same methods, 3 now `unfold.failed` | 18, same | 19; `b1` newly fails | 17; `b1` newly fails |
| `b2` (5; 5 errors) | 5, same | 5, same | 5, same | 13; 7 newly fail | 19; 13 newly fail |
| `f5` (5; 5 errors) | 5, same | 5, same | 5, same | 5, same | 6; `h2` newly fails |
| `q1` (0) | 0 | 0 | 0 | 3 newly fail | 4 newly fail |

In no mutant does a method that must fail come to verify ("never unfold" included). The instance conjunct keeps
errors in user terms (without it three become `unfold.failed`, internal); the cell and null conjuncts change no
verdict on these probes; the guard and the unfold are needed for completeness only. Cell test for soundness: No
(identical verdicts over 30 + 33 + 12 + 13 guards). No finding changed rank.
