# test-mutator-663, report 3 (2026-12-20): rewrites installed, ordering / same-root / tie pins written, marker probes, old_cpp fixed. frozen/base only; frozen/p2 absent (`ls $S/frozen`: base, p)

**Outcome.** Everything asked is done except the runs on frozen/p2 (no `frozen/p2/README`). I have not started `run_tests.py`; **I ask permission to start the single runner when frozen/p2 appears** (`wrap_run_tests.py $S/frozen/p2 <the new files> -j 4`, then the mutation lane).

## 1. The two rewrites (question 669 (a)) installed [R]
`tests/memory/old_loop_entry_given_plain.c` (`expect: verified`) and `tests/memory/negative/old_loop_entry_given_equal.c` (`expect: error permission @ L20`, was L27: the only change to the expect line) are the `rw/final/` files; the negative's header now says it is close to `negative/old_loop_entry_cell_atom_false_alarm.c`. On frozen/base both modes: plain verified; negative `permission` at L20 ("reads the entry value of `a[k]` ..."). Headers parse. The old `eq` form stays pinned in `negative/reject_trusted_ptr_cmp_loop_eq.c`.

## 2. New pins (all pre-registered in each header; all probed on frozen/base, both modes; a refusal on base = the wrong claim verifies, the rule must refuse it)
Refusals (`negative/reject_trusted_ptr_cmp_<x>.c`, pre-registered `rejected cerastes-unsupported_expression` at the marked comparison, both modes):
- `order_lone` (`ensures(a <= b)`), `order_bridge` (`ensures(r, a <= r && r <= b)`), `order_bridge_eq` (`r == a && b <= r`), `order_value` (`r == (a < b)`), `order_req_not` (`requires(!(a < b))`): **all verify the wrong claim on base**.
- `tie_and` (`owns(*pp) && *pp == old(*pp) && *pp == q`: a tie joined to a designation of the same place): verifies on base.
- `member_addr` (`&s->a == &s->b`): **already refused on base** by the encoder, `unsupported_expression` "taking an address in a contract", at the `ensures` line: the rule is never reached; pin holds the combined outcome (header says so). So a member address cannot even be written in a contract; "not same-root" is moot.
Accepted + twins (`trusted_ptr_cmp_<x>.c` verified + native-ok + both modes; twin `negative/trusted_ptr_cmp_<x>_*.c`): all verify / fail as registered on base:
- `order_weak` (`r == 1 || !(a <= b)`) + `order_weak_distinct` (postcondition at the return); `order_req` (`requires(a <= b)`, one array) + `order_req_adjacent` (precondition at the call); `order_chain` (bodiless `last`: `p <= r && r < p + n`, caller `CHECK(a <= l && l < a + 3)`) + `order_chain_claim` (`error check`).
- `same_root` (`requires(owns_range(p, n) && n > 1 && &p[1] != p)` and the VALUE `r == (p + 1 == p + i)`) + `same_root_value_claim` (postcondition) + `same_root_requires` (precondition, `n == 1`).
- `tie_reads` (`*pp == old(*pp)` under `reads(*pp)` and under `owns(*pp)`, bodiless) + `tie_reads_claim`.
- The owning-chain tie: **no new file**: `owning_field_bodiless_chain.c` (+ `_untied`) is the bodiless owning chain and a second variant would repeat it; they and `not_invalidating_bodiless_chain.c` / `_guard_equivalent.c` are the checks for p2.
Also fixed earlier probes into the same files' naming; the scan, ordering probes and drafts are in `$S/test-mutator-663/{scan_src.*,scan_ord.*,ord/}`.
Existing refusal pins whose outcome the extended rule could change [I]: none found (their operands are different parameters, loads or results: `nonbare`, `one_stated`, `loaded`, `valout`, `readsload`, `cond_arm`, `old_c`, `pure*`); p2's run will say.

## 3. (b) The `not_invalidating` marker's splice, on bodiless declarations [R: `$S/test-mutator-663/ni/`, Viper in `vpr/base/ni_*.c.c23.vpr`]
- **Owns root** (`touch(struct mid *a NOT_INVALIDATING) requires(owns(*a)) ensures(owns(*a))`, chain `a->b->x`): the trusted method's `ensures` holds the spliced `loc(member(p_a, 0), 0).v_ptr_struct_0_leaf == old(<same>)` (`a->b == old(a->b)`) and, under a null test (`!(a->b == null) ==> ...`), the second level: 2 `old(` equalities.
- **Reads root** (`look(... a NOT_INVALIDATING) requires(reads(*a)) ensures(reads(*a))`): **no splice at all** (0 `old(` in the `ensures`): the marker adds nothing under `reads`; nothing for the rule to see.
- **Guarded atom** (`maybe(..., int c) requires(c > 0 ? owns(*a) : 1) ensures(c > 0 ? owns(*a) : 1)`): the same two equalities, **inside the guard's arm** of the `ensures` (2 `old(`), so they stand at STRONG polarity under a `?:` arm: frame ties.
Without the marker the guarded program fails `permission` ("returns the block of `a->b->x` without saying it is the one its `requires` took", two errors, `ni/guard_nomarker.c`), so the ties are what the caller's `m.b == NULL` rests on.
Pins: `trusted_ptr_cmp_ni_reads.c` and `trusted_ptr_cmp_ni_guard.c` (verified, native-ok, both modes; caller returns `m.b == NULL ? 1 : 0` under `r == 1`) with twins `negative/trusted_ptr_cmp_ni_{reads,guard}_claim.c` (`r == 0`, postcondition at the return). Both verify on base; whether p2 accepts them (the guarded ties as frame ties) is the question for its run.

## 4. (c) `reject_trusted_ptr_cmp_old_cpp.cpp` corrected
Expect line now `rejected cerastes-unsupported_annotation_expression @ L8` (was `cerastes-unsupported_expression`), with the reason and "CORRECTED after the first run ... (question 160)" written in its Pre-registered line: the front end itself refuses `cerastes::old(a == b)` (`enk_temp_init`) on frozen/base (probed: same text and line) and on frozen/p (il-analyst-663 report 1). `old_c.c` (`cerastes_old(a) == cerastes_old(b)`) holds the polarity of `old` over an input pair.

## 5. State / next
Header parse of all new and rewritten files: 0 errors (`run_tests.read_header`, no runner); twin files exist and every positive has an `error` twin; positives pass `-Wall -Wextra -Werror` on clang-21, gcc-16, clang++-21, g++-16 (order_chain needed `(void)l;`). Test counts under `tests/memory/`: 22 positives `trusted_ptr_cmp_*.c`, 73 files with `trusted_ptr_cmp_` in `negative/` (reject pins and twins). No process of mine is running.
Next on frozen/p2: ask you; run the new files (`trusted_ptr_cmp_*`, `negative/*trusted_ptr_cmp_*`, the two rewritten tests) at `-j 4`, timed; correct pre-registered lines only with reasons; then `viper_mutate.py` on the new must-fail twins in a background lane (own `--vpr-dir`).
Generators (overwrite the test files they list): `$S/test-mutator-663/{gen_reject.py,gen_accept.py,gen_663b.py,gen_ni.py,fixl.py}`.
