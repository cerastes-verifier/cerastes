# Audit L1 report 1 (soundness-auditor): question 657's fix, a held group beside a loop's place

Audited: `git diff refs/tmp/m4.6-s7-m3 refs/tmp/m4.6-s7-l1` (`src/vir/lower.cpp`, `src/viper/selftest_cases72.inc`,
`src/viper/selftest.cpp`, record 0075 items 9 and 17 (f)); binaries `$S/frozen/l1` against `$S/frozen/m3`.
Clock: 14:02:40 to 14:28 UTC (26 of 45 minutes). At most 3 processes at a time, each under `setsid -w timeout`;
`scripts/run_tests.py` never run; nothing of mine is still running; advisor not called; nothing written in the
repository. Scratch: `/tmp/claude-1000/s/069860729182/scratchpad/l1/aud` (`AUD` below): probes `AUD/q/k*.c`, the
implementer's probes copied to `AUD/src/`, outputs and kept Viper `AUD/l1/` and `AUD/m3/` (`<stem>.out`, `<stem>.vpr`),
runners `AUD/gen.sh` and `AUD/sil.sh`.

## Verdict: PASS. Blocking list: none.

No program was found that verifies wrongly, and none can come from the snapshot's value: see "Why". Five should-fix
items (two are false or incomplete sentences of the record, one is a limit inside the scope the record claims, two are
tests), and two landing conditions that are not soundness findings (the lint, decision 0038 item 9).

## Why (questions 1, 3, 5)

1. **No permission is created, in any model (Q1).** The diff adds no `inhale`, `assume` or axiom. The snapshot is a
   pure expression assigned once to a `Perm` local before the loop; the loop exhales `acc(.., k)` on entry and inhales
   the same clause with the same `k` on exit, so any value of `k` returns exactly what it took. Every other use of
   `kl`/`kv`/`kd` is an automatic invariant or an `assert` (I read every site: `lower.cpp` 6513, 27316-27336,
   28673-28787, 29510-29592); the only value use is a user invariant's read `((v_p == p && kv > none) ? p.v : 0)`,
   and a read with `kv == none` is refused (`permission: this loop invariant reads *p, which this loop does not hold`:
   `k52`, `k53`, `k54`). Measured:
   - `AUD/q/cons_r1.vpr` (the emitted Viper of `r1_char_cell_lit.c` on l1, with ghost snapshots of
     `perm(p.v_schar)`, `perm(lvloc(block_of(p)).lv)`, `perm(lvloc(block_of(LIT_1())).lv)` before the loop):
     after the loop the three `== before` asserts hold and `> before` fails (Silicon: 1 error, line 127).
   - `AUD/q/neg.vpr` `m_held_more`: the same on a three-line model.
   - Consume / free / write / lend / reassign, all on l1: `k08` (callee consumes the `char` cell) exit 3; `k16`
     (callee consumes through the literal) exit 3; `x1_consume` exit 1 `permission` at the loop; `k03` (`free(p)` of an
     `owns_block` parameter in the loop) exit 1; `k11` (`*p = 'z'` under `if (p == s)`) exit 3 with the `permission`
     error; `k31` (`argv[i] = NULL`) exit 1 `permission`; `k32` (`argv[i][0]`) exit 1; `k27`, `k28` (the loop assigns
     `p`) exit 1; `k12` (`if (p == s) check(*p == 'y')` after the loop) exit 1 `check`; `k51` (a false user invariant
     reading `*p` in the aliased branch) exit 1 `invariant-entry`.
   - Not vacuous: `k10`, `k14`, `k20`, `k24`, `k30`, `k33`, `k42` (a false `check` after each verifying shape:
     cell, two cells and two literals, `string(s)`, `owns` cell with a `char` store, `owns_range` store, the entry,
     nested loops) all fail at the `check`; `k36` and `k50` (the true facts in the aliased branch) verify.
   - "Carried but not held": `k26` (a callee consumes part of the literal before the loop) exit 3, with
     `Fraction kl_p_p__0__0 might be negative` and the same for `kv`.
   - "Held and not carried" cannot print the term: places survive only when `frame` is true (`lower.cpp` 27940-27968),
     which is `loop_carries_groups`'s own condition; no return stands between the snapshot site and the group rows
     (29127). `for` and `do` loops print both (`k06`, `k07` verify; `k43`, a `return` inside the loop, verifies).
2. **The amount (Q3).** `held_groups` walks `held_globals` then `held_literals` with `read_only_share()` and
   `literal_share()`, as `held_group_rows` does (`lower.cpp` 13575-13590 against 13626); the emitted chain is in row order
   (`AUD/l1/m2roLit.vpr` line 92 against its rows at 110 and 116; `t2_two_lits.vpr` line 120, `write / 3` twice). A
   wrong amount cannot be unsound by item 1: too little is the old double count, too much leaves part of the cell
   outside the loop (framed) or goes negative. A negative amount is ill-formed, never clamped: `neg.vpr`
   `m_not_held` gives `Contract might not be well-formed. Fraction kl might be negative` and `Loop invariant ... might
   not hold on entry. Fraction kl might be negative`; `k26` shows the same from C (exit 3).
3. **The listed limit (Q5)** is fail closed in every case tried: `cs_store`, `cr_store_char`, `cr_store_int` on l1 are
   exit 3 with the user's `permission` error beside the internal check, and `k11` (the store in the branch where `p`
   IS the literal) the same. A verification would need the store's row to hold in the model where the cell is not the
   group's, where the place holds `amt_0 < write`.

## Should fix

S1. **The record's byte-identity sentence is false (Q4).** `internal/decisions/0075-chars-and-strings.md` item 9, "every
   program that did not end in this internal error keeps its Viper". `AUD/q/k37_null_path.c` (`requires p == NULL ||
   reads(*p)`, the loop under `if (p == NULL)`, its body reading `*p` under `if (p != NULL)`, a literal in the
   function): **m3 exit 0, l1 exit 0, and the Viper differs** at line 83, `kl_p_p__0__0 := perm(..)` against
   `perm(..) - ((lvloc(block_of(p_p__0)) == lvloc(block_of(LIT_1()))) ? (write / 2) : none)`. Cause: the place's row
   is guarded by `p != null`, so on a path where the formal is null the old loop never met the double count. The
   verdict does not change. Reword to what holds: the snapshot text changes for every loop of a holder that carries a
   formal's place; no verdict other than the internal error changes. The suite evidence stands (below).
S2. **The record's scope sentence omits place kinds that meet the double count and are not fixed (Q2).** "Local, heap
   and global places, which never met the double count, are unchanged". A place through a loaded pointer and a place
   through a global pointer do meet it and keep the old text: `AUD/q/k39_derived.c` (`reads(*pp) && reads(**pp)`, a
   literal, a loop reading `**pp`) and `AUD/q/k40_global_ptr.c` (`int *g`, `reads(g) && reads(*g)`) are **exit 3 on
   l1** with 657's own internal check (`Loop invariant eb_2 != null && ... ==> acc(lvloc(block_of(eb_2)).lv, kl_eb..`);
   the literal-free twin `k41_derived_nolit.c` verifies. Correct programs, fail closed. List them as limits with the
   session that fixes them, or extend the predicate (`place_beside_groups`, `lower.cpp` 13692). The implementer had
   marked this unprobed.
S3. **Inside B-V's claimed scope, a loop that lends the `char` cell to a callee still ends exit 3.**
   `AUD/q/k09_lend_cell.c` (`peek(p)` with `requires`/`ensures reads(*p)` on a `char`, a literal, in the loop): l1
   exit 3, `internal check: Silicon's own check of the precondition of peek ... insufficient permission to access
   lvloc(block_of(v_p__0)).lv`. It is not this diff's: `AUD/q/k25_lend_noloop.c` (no loop at all) is exit 3 with the
   same text on **m3 and l1**. With an `int` cell (`k21`) or a range (`k17`, `k18`, `k19` with `argv`) the lend
   verifies. Cause, by reading the emitted call (`AUD/l1/k09_lend_cell.vpr` lines 116-123; inferred, not proved):
   the lent amount `min(t, write / 2) / 2` takes `t` from `perm(..)`, which in the model where the cell is the
   literal's counts the literal's share and can exceed the place's own unquantified `lv` chunk (record 0075 item 10
   (i)'s cap bounds it by a group's share, not by the place's). Consequences: the record should list it beside the
   store limit, and B-V can have no consuming twin at exit 1 (`k08` is exit 3). Needs an owner for the fix.
S4. **The self-test's scope claim is not pinned.** `src/viper/selftest_cases72.inc` line 4 says "Local, heap and global
   places keep their text (a case pins it)"; the only `lacks` is `mb_range_lit_untouched` (line 346), a loop with no
   place at all. By reading, `place_beside_groups` returning `true` survives the 24 cases (not run as a mutant). Add a
   case with a local cell, a heap place and a global place in a holder's loop that `lacks` `? (write`.
S5. **B-V (`kv`, `kd`) has no rule-specific must-fail test.** In the self-test its only failing twins are the
   `check(false)` ones (`cell_prog` variant 1 is declared "no case", line 368). Shapes measured clean at exit 1 on
   l1: `k12` (`check`, line 14), `k51` (`invariant-entry`, line 10). At the audited ref there is no C test of the rule
   at all (`git ls-tree refs/tmp/m4.6-s7-l1` has 0 `heldgroup_*` files); 13 `tests/memory/heldgroup_loop_*.c` and 15
   negatives appeared in the working tree during the audit and I did not audit them (a glance: 11 of the 15 negatives
   are an off-by-one `check` after the loop, which no fault of the subtraction can make pass or fail differently).

## Landing conditions (not soundness findings; known pending work)

L1. **The lint rejects the new text.** `python3 scripts/lint_viper.py AUD/st/mb_*.vpr` with the audited ref's lint and
   with the working tree's as of 14:23 UTC: `181 problems in 24 files`, 64 of them on the new snapshot lines (31 "a
   snapshot is perm(...), none, write or a conditional of those, never arithmetic or another variable (decision 0038
   item 9)", 21 "uses a literal block's pointer in a place the lowering does not write it", 12 "uses a read-only
   block's address ..."). `scripts/check.sh` runs this lint over the self-test output, so it cannot be green at this
   ref. The ref's lint is also behind for Part M (143 problems on `ma_*`), so I could not separate cascades. The new
   lint rule must be the exact form (the same `X` in `perm` and the conditions, the method's own groups and shares,
   row order), with must-fail twins; I have not seen it.
L2. **Decision 0038 item 9 and `internal/encoding.md` are not amended at the ref.** Item 9 (line 185) still says a
   `Perm` local is assigned only `perm(...)`, `none`, `write`; record 0075's amendment changes that without a
   cross-reference, and the diff does not touch `internal/encoding.md`.

## Notes

N1. Pre-existing, not this diff: a callee that consumes a share through the literal's pointer in a loop is exit 3 with
   internal checks only and no user-level error (`k22_lit_consume_noplace.c`: identical on m3 and l1).
N2. `k52`/`k53`: on a path where the place holds nothing of its own and the cell is the literal's, a user invariant
   reading `*p` is refused (`permission`) though the body may read it. A false alarm in programs that already fail at
   `p == s` (`lifetime`, `pointer-comparison`); fail closed.
N3. Scope by construction (Q2): `pl.param` is the key; formals are `0 .. params.size()-1`, heap places are negative
   (`kHeapPlaceBase`), globals and derived keys are above (`lower.cpp` 25964, 26303, 13694). No new text for an
   `owns_block` parameter (`k01`-`k03`, byte-identical to m3), a non-holder (`k34`, identical), a local, global or heap
   place (`s1`-`s4`, `u2`, identical), a struct member's `kv`/`kd` (`k05`: only `kl`), an `unsigned char` cell beside a
   `char` literal (`k49`: only `kl`). A wide literal as a pointer value is rejected (exit 2: `k47`).
N4. Record 0075 item 17 (f)'s new limit names `tests/memory/negative/main_args_reject_ensures_argc_deep.c`: it exists
   in the working tree, not in either ref (the Part M tests are untracked there). Not examined further.

## Claims reproduced

- `frozen/l1`: `sha256sum -c SHA256` OK for the three binaries; the audit worktree's `find src -type f | sort | xargs
  sha256sum | sha256sum` is the README's `0e31bdff...c595`; its HEAD is `refs/tmp/m4.6-s7-l1` (`b3ef1c32`).
- Self-test on `frozen/l1` into `AUD/st`: "4689 lowering cases written ..., 1323 rejection cases checked, 0 problems";
  `diff -rq $S/m3/st AUD/st`: 48 lines, all `Only in`, all `mb_*`; `AUD/st` equals the implementer's `st`.
- Six `mb_*` cases through Silicon match their `expect:` lines (`mb_range_lit_consume` 170 and 171,
  `mb_cell_char_lit_vacuity` 118, `mb_entry_lit_store_literal` 117, `mb_entry_lit_wrong` 119; `mb_cell_char_lit` and
  `mb_entry_lit_ro` verify).
- `vprdiff.py $S/m3/vpr $S/il-analyst-l1/vpr`: "compared 12208 entries (12186 in both): 12186 identical, 0
  differences", 22 only in new; no file of the regenerated suite has the new text.
- Of the implementer's 42 probes that compile, 24 differ between m3 and l1; with my own, 31 differing probes, and
  every differing line is a `kl`/`kv`/`kd` assignment. I ran all 31 on m3: 30 are exit 3 there with 657's internal
  check (the 24, and `k04`, `k05`, `k07`, `k09`, `k23`, `k35`); the one that is not is `k37` (S1).
- The listed limit: `cs_store`, `cr_store_char`, `cr_store_int` exit 3 with the `permission` error on l1.
- C++ mode: `k44` (the entry with a literal) and `k45` (the `char` cell) verify.

## Not reproduced, not determined, not reached

- The regeneration itself (12208 files) was not re-run; I compared the implementer's two trees and regenerated 87
  probe programs myself.
- The other 18 `mb_*` cases through Silicon; the mutant of S4; the in-progress C tests; the lint's new rule.
- Heap-array parts beside a group, `owns_string` with stores, `live(p)`-only places, predicates beside a group.
- Whether S3's cause is the one I give: settled by a case split on `lvloc(block_of(p)) == lvloc(block_of(LIT_1()))`
  before the call in `AUD/l1/k25_lend_noloop.vpr` (if Silicon then verifies, it is the unquantified `lv` chunk).
