# Audit A, second round (S16 session 1, lane A): the fix of finding 1 (the routed read of a covered place)

Diff `11a1032e5baa..18ea37d41d57 -- src tests doc` in `S/audit-a2-wt`; binaries `S/frozen/a2` (SHA256SUMS checked by hand, three
of three equal), compared with `S/frozen/a1` and `S/frozen/base`. `S` = `build/s16/s1`, `L` = `src/vir/lower.cpp` at `18ea37d4`.
[R] = read in code or in output I produced; [I] = inferred. 20:07Z to 20:24Z. Probes `S/audit-a2/p/*.c` (14 programs), logs and
Viper `S/audit-a2/out/`, batch lines `S/audit-a2/batch1..5.log`, `tests_new.log`, `tests_on_a1.log`, `st.log`, `sil.log`.
68 verifier runs and one 7-file Silicon run, one at a time under `lane-a.slot`.

## 0. Verdict: PASSED WITH SHOULD-FIX. Blocking list: empty.

Finding 1 of the first audit is closed in every form I could write: no wrong program verified on a2, in c23 or c++20 [R].
`z1_two_params_route.c` is refused on a2 in both modes (exit 1: `lifetime` L20, `invalid-free` L21 twice, `leak` L26); its
control `z2_two_params_free.c` verifies in both modes; the older hole (`h3`, `q3`) is refused. One should-fix (a form that the
fix turns from "well formed and unsound" into exit 3, which the record's "as before" does not describe) and five notes.

## 1. Findings

**1. SHOULD FIX (fail closed; a new outcome, and the record's sentence about it is inexact). Two cells beside a two-leaf
structure, with a read of `*r`, end in the internal check on a2; on the base and on a1 the contract was well formed.**
`S/audit-a2/p/w4_two_cells_struct.c`: `int *make(owning int *p, owning int *p2, owning struct two *s) requires(all != NULL)
ensures(r, r != NULL && owns(*r) && *r == 5);`, a caller `right` with `check(*q == 5)` (L14) and a caller `wrong` with
`if (q == &d) check(v.b == 5)` (L26).
- Expected by the rule: `right` verifies, `wrong` is `check` L26.
- Actual, a2: **exit 3**, `internal check: well-formedness of the contract of make (... insufficient permission to access
  res.v_int (program.vpr@60...))`, and the same at both calls [R `out/w4_two_cells_struct.a2.c23.log`, `.vpr` line 60].
- Actual, base and a1: exit 1, `check` L14 only: the correct check a false alarm, the wrong check at L26 **not reported** (the
  older hole in this form) [R `out/w4_two_cells_struct.base.c23.log`, `.a1.c23.log`].
- Cause [R the text, I the reason]: the read is now `by_leaf ? routed : res.v_int`; under `!by_leaf` the direct read stands where
  "a cell covers or nothing covers", and with two cells that is a disjunction Silicon cannot frame. The same reason as two cells
  alone: `w4b_two_cells_only.c` is exit 3 on base and on a2 alike [R], the limit record 0055 item 3 lists.
- Fail closed, not unsound; the change is from an unsound verdict to the internal check. But record 0055 item 3 says "Two
  `owning` parameters that can each cover one result end in the contract's internal check, **as before**": for cells beside a
  structure with two leaves that is new with this fix, and question 3 of my briefing has the answer "yes, this one form".
- Fix: the record's sentence and a line in `m8.md` (the form, and that exit 3 is an internal message where invariant 3 wants a
  diagnostic). No code change is needed for soundness. No suite program is touched (section 3).

**2. NOTE (a test's comment, not its expectation). `tests/memory/negative/owning_param_nobody_route_member_free.c`, line 5:
"on frozen/a1 predicted invalid-free at free(*q) instead".** Measured: a1 **verifies** it, exit 0
[R `out/T_owning_param_nobody_route_member_free.a1.c23.log`] (where `q == &c` a1's clause hands over the block of `v.k`, the
local `x` the caller already holds, so that branch is contradictory [I]). The `expect:` line is right and holds on a2 in both
modes. The comment should say "verified (measured)": the test is a stronger pin than its header claims.

**3. NOTE (tests; invariant 2 is met).** Run on the unfixed a1, seven of nine new tests miss their `expect:` line, so they pin
the fix [R `tests_on_a1.log`]: `cover_read_nobody_cell_wrong`, `cover_read_nobody_two_structs_wrong`,
`owning_param_nobody_route_leak` and `_route_member_free` **verify** on a1 (four wrong programs); `cover_read_nobody_cell`
(`check` L24), `owning_param_nobody_route` (`invalid-free` L25) and `owning_cover_body_route` (exit 3, `leak` L29) are refused
there. Two give the same error on a1 as on a2 (`cover_read_body_cell_wrong`: `postcondition` L25;
`owning_cover_body_route_unheld`: `permission` L26): a body was fail closed before the fix, so these two pin the outcome, not
the fix. Not run on a1: `cover_read_body_cell`, `cover_read_nobody_two_structs`.

**4. NOTE (fail closed, unchanged by the fix; a line for `m8.md`). A cell beside a ONE-leaf structure with a read of `*r` is
exit 3**, on base and on a2 alike (`w11_cell_one_leaf.c`: "insufficient permission to access res.v_int") [R], while a cell
beside a TWO-leaf structure verifies on a2 (`cover_read_nobody_cell.c`). `leaf_cover_read` returns null under two leaves
(`L` 12657: "one leaf: the plain read is framed"), which holds for a leaf-only cover but not beside a cell. With `by_leaf` the
one-leaf routing would be sound too [I]; not built, not asked for.

**5. NOTE (fail closed, unchanged). An output atom on a member place of the result (`owns(r->x)`, `r` a structure pointer)
beside a cell and a two-leaf structure is exit 3 on base and on a2 alike** (`w7_member_path.c`: the read of the member place is
never routed, `L` 15517 asks `path.empty()`) [R]. The direct read is the right value, so no wrong fact can come of it [I].

**6. NOTE (the page).** Every sentence of the new paragraph is true of the build (section 2 item 6). It is silent on a result
that is a MEMBER of the covered structure (`int **r == &s->a` with `a` owning: the block also comes back with the structure,
`t1`..`t4`, `m1`..`m7`), and it has no example. `internal/encoding.md` line 854 still describes the routing without "under the
leaf terms' condition only" (outside the diff; the implementer's report says so too).

## 2. The briefing's six questions

1. **Every form** [R runs on a2, c23 unless said; "base" where I ran the base too].
   - A cell and one two-leaf structure: `z1` refused (both modes), `z2` verified (both modes), `h3_nobody_wrong_fact` `check`
     L19, `cover_read_nobody_cell(_wrong)`, `owning_param_nobody_route(_leak, _member_free)` as their `expect:` lines.
   - Two cells and a structure: exit 3 (finding 1). Not unsound.
   - Two one-leaf structures beside a cell: `cover_read_nobody_two_structs` verified, `_wrong` `check` L24, both modes.
   - Two two-leaf structures of which one may be null: `w1_two_structs_null_wrong.c` (first one null; `check` L14 where the
     cell covers and `check` L23 where the other leaf of the live structure is asked: both wrong checks reported, both modes),
     `w2_two_structs_null_right.c` (the four right checks: verified, both modes), `w3_last_null.c` (the LAST structure null, so
     the chain's default leaf is the null one's: the right function verifies, the wrong check is `check` L24). The chain cannot
     pick a leaf of the null structure where it matters [R runs; I the argument]: under `by_leaf` some leaf of the chain's own
     set equals `res` (same atoms, same leaves, same kind test in `cov_of` 12569-12587 and `leaf_cover_read` 12633-12655), the
     chain takes the first leaf equal to `res` or else the last, which is then the equal one, and the value read is that of the
     reference `res` itself. So the routed value is `*res` whenever `by_leaf` holds, whatever the guards of the other atoms.
   - A `static` cell and a `static` structure with a body: `w8_static_body_right.c` verified, `w9_static_body_wrong.c`
     `postcondition` L13; `r1`, `r3` verified (exit 3 on a1); `cover_read_body_cell(_wrong)`, `owning_cover_body_route(_unheld)`
     as expected, both modes.
   - `reads`: `q3_reads_wrong` `check` L19.
   - `old(*r)`: cannot be written: exit 2, `"cerastes::old" applied to the result ... is not supported` (`w5b_old.c`; `w5_old.c`, my first text, was refused for an address-of in the contract).
   - A read of `*r` in a guard: `w6_guard.c` (`*r == 5 ? *o == 1 : *o == 2` in a second clause): a2 reports the wrong check
     only (L26); the base reports the RIGHT check (L16) and not the wrong one (the older hole in this form). And `z1` (the null
     test of the block clause).
   - In a `check` after the call: the caller's read is not a contract read; `cover_read_nobody_cell.c` verifies `*q == 5`.
   - In a `forall`: cannot be written: exit 2, `an element of a pointer argument of a quantifier that is not a bare pointer
     parameter of the contract (a loaded pointer, the result, ...)` (`w10b_forall.c`; with a contract on the quantified
     function, `w10_forall.c`, another exit 2).
   - `r` a member path: finding 5 (exit 3 before and after).
2. **Other readers** [R code]. `leaf_cover_read` has one caller (`L` 15527); nothing else chooses among leaves. `cov_of`'s
   callers: 13100 (`distinct` under `!cov`), 13256-13261 (permissions and facts under `!cov`; `by_leaf` is used only as the flag
   the old `leaf_cover` was: set in the same branch on the same test), 23067 (return rows under `g && !cov`), 24526
   (`closure_cover`, through `terms`, unchanged). Each of these needs the whole cover (a covered atom gives nothing) and has
   it. The leak row [R `out/r1_route_fresh.a2.c23.vpr` line 203]: its null test is the routed read, its pointer the direct
   one; equal under `by_leaf` by the argument above, so "one pointer in every case" holds. `src/backend` is not in the diff
   (`encode.cpp`'s `by_leaf` at 27609 is an unrelated local).
3. **Framing**: with ONE covering cell the direct read is framed (all the tests and probes above verify their right twins);
   with two cells beside a two-leaf structure a contract that was well formed is now exit 3: finding 1. No suite program
   changes (section 3), and nothing else I ran became ill formed.
4. **Byte for byte** [R]: `tests/memory/owning_param_nobody_leaf.c` (one `owning struct cell *`, a leaf-only cover with the
   routed clause), c23, run by me on a1 and on a2: the `.vpr` and the `.vpr.map` are identical (`cmp`, `batch3.log`). And `z1`,
   a1 against a2: one line differs (60), and it equals a1's line with the cell's term deleted from each routing condition (no
   whole-cover routing left).
5. **Reruns** [R]: `z1`, `z2` (both modes), `r1`, `r2`, `r3`, `m2`, `t1`, `l1` rerun by me on a2: each equal, message for
   message, to the implementer's a2 log. All 61 programs, the first audit's a1 logs against the implementer's a2 logs
   (compared by my script): 56 equal, 5 differ (`z1`, `z2`, `r1`, `r2`, `r3`), each the intended way; `m1`..`m7`, `l1`,
   `t1`..`t4` equal. The eleven new tests `cover_read_*` (6), `owning_param_nobody_route*` (3), `owning_cover_body_route*`
   (2): 22 runs on a2, c23 and c++20, **22 of 22 as their `expect:` lines** (`tests_new.log`; compared by
   `audit-a2/cmp_expect.py`: the set of (category, line), `verified`, the exit code; `native-ok` not run).
6. **The page** (`memory.adoc`, "A block promised through such a result") [R runs named]: "a promise of its own" and "the
   caller receives the block whether or not the result is the covered object: it frees the block, or the loss is reported":
   `owning_param_nobody_route` (free: verified), `_route_leak` (`leak` L28), `z2`, and from the implementer's a2 log `q727_p1`,
   `n4_free_only_cov` (`leak`). "A function with a body has to hold the block at its `return` in both cases":
   `owning_cover_body_route_unheld` (`permission` L26), `b3_unchanged` (log). "The exception is a structure whose member is
   marked `owning` ... not given a second time": `m2_mixed_leak_cov` (`leak: owning field v.a still holds its block` L32),
   `t1_two_ok` verified (mine); `n7_carried_tied`, `va_owning_field_cover` (log). True; see finding 6 for what it leaves out.

## 3. Claims reproduced, and not

Reproduced [R]: the checksums of `frozen/a2`; the self-test on the frozen binary (`audit-a2/st`): 4857 lowering cases, 1418
rejections, 0 problems; the seven `s16a_route_*` programs byte-equal to the implementer's, and Silicon on them through
`wrap_run_tests.py frozen/a2 -j 1`: 7 passed, 0 failed, 0 skipped (three carry `expect: error assert:assertion.false` at a
line: `body_unheld`, `nobody_leak`, `nobody_value_other`); no `inhale`, `assume`, axiom or domain in the diff; no existing test
modified (14 files added, `--diff-filter=M` empty); `git status` of the s16 worktree shows nothing of mine.
Read from the implementer's logs, not run by me: the regeneration (12910 files) and `vprdiff-a2.log` ("12882 in both, 12882
identical, 0 differences"), which is the evidence that no suite program's Viper changed against the first build; 53 of the 61
programs on a2; `h1`, `h2`, `h4`..`h7`, `q1`, `q2`; `classify_va.py` against the base.
Not reproduced: `format.sh --check`; the 22-file a1-against-a2 Viper comparison of the lane's tests (one program, `z1`, done).

## 4. Not checked

C++-only forms (a reference result, a method); an implicit `reads` atom on a structure beside an `owns` cell (I found no way to
write one); a nested structure's leaves and three or more leaves (read in code only: the chain and `by_leaf` take the same
paths); a value read of `**r`; pairs of files; M4.7's `may_cover` filter (Merge M: `by_leaf` is collected beside `terms`, read
only); the `native-ok` lines; the mutation run; the lint; the full suite; any timing (my runs shared the slot).
