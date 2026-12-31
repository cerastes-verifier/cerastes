# soundness-auditor, report 2: Audit O (S21 session 1, Part 2: record 0087 items 1 to 3)

Audited: snapshot 9abb4e5424 (S/p2src, frozen S/frozen/p2; the lane's binary has the same SHA-256 as S/frozen/p2/cerastes)
against its parent 0f7c709538; base 6a648313a2 (S/frozen/base, same check). W = .claude/worktrees/s21, S = W/build/s21/s1,
D = S/auditor-O, L = S/p2src/src/vir/lower.cpp. Every run: `F=<p2|base> S/tools/lane_verify.sh <file> --std=<c23|c++20>`,
limit 300 s, two at a time; outcomes in D/res/<file>.<build>.<std>.log, the fetched Viper in D/out/, the table D/summary.txt
(`python3 D/summ.py`). No local verifier run, nothing written into a tree.

## Verdict: BLOCK

**No wrong program verifies.** 31 wrong programs in C23 and 5 of them in C++20 are refused by p2 (exit 1), each at the
faulty statement or at the loop's row for it; a 32nd (`c02`) ends as an older internal error beside its mapped rows, the
same on the base (N2). **The block is four right programs that the base verifies and p2 refuses** (plan §2, "Stops": "a program that
verified and is now refused"). One is a slip in the code beyond the record's text (B1, one line); three follow from item 2
and item 1 as the record states them (B2, B3, B4) and need a decision, not only a patch.

## Blocking

Expected for each: `verified`, as on the base (each is a right program: no leak, no use of the left pointer, every read
has a value).

| # | Program (D/p3/) | Base | p2 | Where |
|---|---|---|---|---|
| B1 | `k01r_root_type_store.c`: an `owning` local `struct mid *v` (address not taken), a loop that reads `v->m` and stores NULL through a `struct mid **` to **another** variable (`*pw = NULL`, `pw == &w`); `check(v->b->k == 7)` after it | verified, 137 s (C++20: verified, 132 s) | `error check @ L28`, 222 s (C++20: the same, 208 s) | L:39027-39031 |
| B2 | `d03_uninit_leaf_ok.c`: `a.b = malloc(sizeof(struct leaf))` (the owning member `x` has no value yet); the loop frees `a.b` and stores NULL | verified, 36 s | `error permission @ L16` twice ("needs to own the whole allocation `a.b->x` points to"; "`a.b` and `a.b->x` ... may be one allocation"), `leak @ L22`, 60 s | L:38743-38770, item 2 |
| B3 | `d01_dangling_leaf_ok.c`: `free(a.b->x)` before the loop, the pointer left in the member and never used again; the loop frees `a.b` and stores NULL | verified, 57 s | `error permission @ L20` (the same row), `leak @ L26`, 36 s | item 2 |
| B4 | `d02s_dangling_leaf_byname.c`: the leaf freed and left as in B3; the loop writes an address-taken `int z` by name and `a.m`, and does not touch `a.b` | verified, 97 s | `error permission @ L19` (the same row), 66 s | item 1 (L:39075-39108) with 0056 item 6 |

- **B1, cause.** `site_path_pointers` adds the **type** of the root local to the families that `LoopWrites::fields` is
  asked for (L:39029), beside the local itself (L:39030). A local whose address is not taken has no cell: a store through a
  pointer, or a callee's atom, cannot reach it; only an assignment can, and `scan_assigned` already covers that
  (L:39094-39106). The record's item 1 says "a pointer **loaded** on the site's path" and, for the root, "counts when the
  loop assigns it": the code goes beyond both. Effect: every site rooted at a pointer local of type `T *` counts as written
  in any loop that stores a `T *` anywhere through a pointer (or calls a function that owns such a cell); the block then
  has live places without `vsb_` (base's Viper of k01r: `epb_`/`eob_` and 8 `vsb_` lines; p2's: `lpb_`/`lob_`, none), and
  a value of the block is lost across the loop. Control `k01n_root_no_store.c` (the same without `*pw = NULL`): verified on
  both (129 s, 139 s). **Fix:** drop L:39029 (an address-taken local is read as a `Deref` node, which L:39023-39026
  already counts: by reading `site_cell_var`'s `*&v`, not checked on an IL dump). It is fail-closed either way; with the line gone the entry ghosts' own invariant and row would catch a
  missed write. No test and no self-test case would notice the line (see S1).
- **B2, B3, cause.** Under item 2 the closure behind a written site is live: its guard reads the member through the
  site's place, so a member that is non-null (dangling, B3) or has no value (B2) makes the site "on" and the loop's entry
  row asks for the block. The base read null there (no place) and left the deeper block out. Advisor report 1, Q5, named
  this class ("a dangling non-null owning field that the base left out and that is now carried"); it was not run. The
  rule itself is the base's for a site the loop does **not** write: `d04_uninit_leaf_unwritten.c` (the B2 program with
  `a.b->k = i;` as the whole body) is refused by both builds with the same row (`permission @ L15` twice). So item 2
  extends an existing false alarm to written sites, where the base verified.
  B2 looks curable (a closure whose base cell has no value owns nothing: the cell's flag in the guard; `wfc_` already
  tracks it); B3 is not curable that way. Either way plan §2 makes it the orchestrator's stop and, for what stays
  refused, the owner's to accept with a pin and `m8.md`.
- **B4, cause.** The base counts the site as written (the broad test: any address-taken local written by name), gives
  it no place and so leaves the closure out. Item 1 counts it as not written, the block gets the entry ghosts of 0056
  item 6, the closure reads the dangling member through them and the entry row asks for the freed block. The same
  decision as B3 covers it. (`d02r`, the first version, has an `overflow` of my own at its `return` on both builds.)

## Should fix

- **S1. What no test would notice losing** (invariant 2; from the 46 tests, the 18 `lown_` cases and their text checks):
  1. **L:39029** (B1): nothing fails without it, and nothing fails with it.
  2. **The exits of item 2, L:37292-37299** (`carried_ghosts && (is_do || top_test || leaves_by_goto)`): the tests
     `null_owner_do`, `null_owner_goto` leave the loop with the pointer already NULL or the block still held, so the
     unguarded splits would be well formed too; `lown_ghosts` counts ghost assignments only. Programs that leave with the
     block freed and the pointer not yet stored: `x01r_do_exit_dangling_ok.c` (verified on p2, 90 s),
     `x02s_goto_exit_dangling_ok.c` (verified, 91 s), wrong twin `x01w_do_exit_dangling_uaf.c` (`lifetime @ L31`, both
     modes). **Not determined** whether the clause is needed for them: `lane_silicon.sh D/hand/x01r_unguarded.vpr` (the
     same Viper with the four splits after `l_brk__1` replaced by their unguarded forms) settles it; not run.
     `top_test` in that clause looks unneeded (such a loop leaves from the head, where the ghosts are the state's).
  3. **A write by name that moves the pointer.** The three `write_*_by_name` tests do not move it (their author says so),
     so without the `w.cells` clause (L:39087-39093) they would get entry ghosts and still verify; only the text checks
     of `lown_live_named` and `lown_live_array` hold the clause. A program in which a structure copy by name moves it
     (`r03r_copy_ok.c`, `a = z;` after the frees; wrong twin `r03_copy_leak.c`): **not measured**, both hit 300 s on p2 (and `r03_copy_leak.c` hits 300 s on the base too).
  4. **`apg_moves`' second half (L:38788)**: no test has an array part under a pointer that only the new test sees.
     `g05r_root_arr_ok.c` (root local nulled, `int arr[4]` in the block): verified, 95 s; twins `g05w` `leak @ L26`,
     `g05u` `permission @ L21`.
  5. **A pointer of the path that is not the last, through `fields`** (only the root-local route has a verified test):
     `h01r_chain3_ok.c` (three levels, the top freed and nulled, no store of the middle's own type): verified, 192 s;
     twins `h01a` `leak @ L30`, `h01b` `permission @ L31`.
  6. **The `for` step:** `e06f_for_step_root_ok.c` (the step is `v = NULL`): verified, 65 s; twin `e06g` `leak @ L24`.
     (A step that stores into memory, `a.b = NULL`, is `rejected cerastes-unsupported_expression`, decision 0012.)
  7. The must-fail twins of the exits are faults of their own, apart from the exit (`null_owner_break_double_free`: a
     second `free` after the loop; `null_owner_goto_double_free` and the three `write_*_by_name_double_free`: two `free`s
     in a row): each fails for the reason its `Pins:` line states, and each would fail the same on any build. Twins that
     fail **because of** the exit: `e01_cont_dfree.c`, `e02_cont_uaf.c` (`continue` between the `free` and the NULL:
     `permission @ L27`), `e03_break_dangling.c`, `e04_goto_dangling.c` (`lifetime` at the use after the loop),
     `e05_do_uaf.c` (`permission @ L25`), all in D/p/.
- **S2. Cost.** Loops in sequence and nested loops over one carried site run 230 to 295 s on p2 on the lane (D/p/e08*,
  e09*: all wrong ones refused in time); a whole-structure copy by name in the loop is not measured at 300 s on either
  build (S1.3), so nothing says the time-out is new. k01r: 137 s on the base, 222 s on p2.
- **S3. Record against code:** item 1's first bullet says "loaded"; the code counts the root local's type too (B1). Item 2
  should say what B2 and B3 show (a non-null or valueless owning member behind a written site is now asked for at the
  loop's entry), whatever is decided.
- **S4.** The snapshot has no lint rule for `lob_`/`lpb_` (the record's "The lint"); it is in W's working tree,
  uncommitted, and was not audited here.

## Notes

- **N1. Structure (why no wrong program can come from this diff by reading).** The diff adds no `inhale`, axiom, trusted
  row or body-less method to the encoder (the one `k.trusted(g)` is a callee of a self-test program,
  `selftest_cases123.inc:296`); the 79 Viper files fetched from p2's runs have no `inhale`/`assume`. The new text is ghost
  assignments, two invariant conjuncts, case splits and the first value of a flag ghost. In `e01`'s Viper the back edge
  is: `l_cont__`, site 0's rows, `lpb_0`/`lob_0` reassigned (470-471), the closure's read (472), the token exemption
  computed after that (530-532): reproduced as the advisor's Q1 describes. After a `do` loop the splits behind
  `l_brk__` are read-guarded (`e05`'s Viper, 529 on).
- **N2. Older internal errors (exit 3), the same on the base:** a read after a loop that lost its owner
  (`q1k`, `q1n`, `q1p`, `q1r`: "Silicon reported assert.failed ... insufficient.permission" at the flag assert that
  follows a failed permission assert) and `c02_replace_dangling.c` (the `free`'s token row). Each also prints its mapped
  errors; base and p2 give the same lines. Fail-closed, not this change's.
- **N3. Item 3:** `f01`, `g03`, `g04` (a block from `malloc` in the loop beside a store by name, read after it):
  `uninitialized @` the read; `f07r_calloc_name.c` (the same with `calloc`): verified. The moved-in variant of the
  advisor's N1 (`f06r_move_in.c`, a block filled before the loop and moved into the member in it) is refused by **both**
  (base `uninitialized @ L22`, the back edge; p2 `uninitialized @ L26`, the read): no flip, another line.
- **N4.** Five of the 46 tests re-run on p2 in C23 with their expected outcome: `chain_null_owner` verified (34 s),
  `struct_copy_int` verified, `chain_live_value_stale` `check @ L47`, `chain_nulled_freed_read_mid` `permission @ L39`,
  `flag_given_copy_stored` `uninitialized @ L42`. Every `twin:` path exists and every new test lists both modes.

- **N5. Right programs that verify on p2** (C23): `e07r_cond_ok` (the condition reads the cell, 50 s), `s02r_inv_ok` (an
  invariant over a cell of the written site's block, 102 s), `x01r`, `x02s`, `e06f`, `g01r_arr_ok` (87 s), `g05r`, `h01r`,
  `f07r`, `p2c`, `p2e`, `k01n`, `q1u`. No exit 3 on p2 that the base does not give (the plan's "a read before the earlier
  site's rows"): the two kinds seen are N2's. A replacement that is not null: `c01_replace_leak.c` gets the pinned false
  alarm's rows (`invalid-free @ L26`, L27, `leak @ L31`), `c02` is N2.

## The coordinator's two probes

1. **The root local saved and restored** (`t = v; v = NULL; v = t;` and four kin, D/p3/q1*.c): **nothing is lost,
   because the base verifies none of them.** `q1k`/`q1m` (as asked): the base and p2 give the same lines (`leak @ L20` at
   `v = NULL`, then the reads; `q1k` exit 3 on both, N2). Without the NULL (`q1n`, `q1o`), with `v = t` under a condition
   (`q1p`, `q1q`, `q1r`), and with a dead `if (i == 7) v = NULL;` (`q1t`, `q1v`): refused by both with the same lines,
   p2 one row fewer on `q1t`/`q1v`. Control `q1u` (no assignment): verified on both. What does lose its proof is B1.
2. **A read of a written site's cell inside a `pure` function or a predicate: no spelling reaches the lowering; the
   outcomes are the base's.** `get(&a.b->k)`: `rejected cerastes-unsupported_annotation` (a cell's address as the
   argument; 0062 item 4, 0065 item 10). A `pure` function over `const struct leaf *`: `rejected cerastes-pure_function`
   (0062). In the loop's condition: `rejected cerastes-spec_call_in_code`. A predicate with `owns_block` over a structure
   with an `owning` member: `rejected cerastes-predicate` (0069). Through a pointer local (`int *pk = &a.b->k;`,
   `get(pk)` in the invariant; `p2q`, `p2r`): mapped `permission` at the `while` ("the invariant of this loop owns `a.b`,
   which may be `*pk`"), exit 1, same text and line on both. The measure: the same refusals. A site is placed only if its
   structure has an `owning` leaf, and every such structure is refused by the two front-end rules, so `reads_family`'s
   `Deref`-only walk has no program today. It becomes a hole in the gate (a false alarm, never a wrong `verified`) the
   day M8 admits either form: worth a line in the record at 2306.
   Beside it: the direct reads `a.b == NULL || a.b->k == 5` (`p2e`) and `v != NULL && v->n == 5` (`p2c`) verify on p2
   and are `permission` on the base: lifted.

## Reproduced, and not

- Reproduced: the three pins' programs verify (two of them re-run); wrong twins fail at mapped rows; the advisor's Q1
  order in emitted Viper; "no inhale"; the lane binaries' checksums.
- **Not confirmed:** O2's "no program seen to verify on the base is refused" holds for the corpus only: B1 to B4 are
  outside it.
- Not reproduced (not run): the corpus comparison (19,957 programs, 10 files differ), the self-test (6234/2012), the lint
  and token runs, Silicon on the 18 `lown_` cases, the other 41 of the 46 tests on p2, C++20 beyond six programs.

## Not reached

- The must-fail and must-verify tests on p2 beyond the five above; C++20 for more than `k01r` (both builds), `e01`,
  `e03`, `e05`, `t01`, `x01w`.
- Not measured (limit): `r03r_copy_ok.c` (p2: twice, the second time the driver's own "Silicon did not finish within 300
  seconds"; the base not run), `r03_copy_leak.c` (p2 and base, 300 s), `r08_swap_dup.c` (p2, interrupted at the limit).
  Written and not run: `f02`, `f03`, `r05b`, `r12`, `r13`, `e06d`, `e08s`, `e09s` (D/p2, D/p3).
- A nested loop and two loops in sequence as **right** programs: my first versions lacked `i == 0 || a.b == NULL` and
  failed only at the `return` (`e08r`, `e09r`); the corrected `e08s`, `e09s` were not run. Their wrong twins are refused
  (`e08`, `e08b`, `e09`, `e09b`).
- Routes not probed: a `static` local, a C++ reference to the pointer or to the owner, a global by name in a callee, an
  array of structures with a carried site (`r13` not run), two sites with ghosts on one block beyond `t01`
  (`permission @ L21`), a `switch` in the body, a `goto` within the loop.
- Item 4 and item 5 (Part 1 and Audit P) are not this audit's.

## Housekeeping

- I stopped two of my own runners with `S/tools/stopours.sh --match auditor-O/run2.sh` to reorder the queue; the lane
  runs they had started ended in the container by their own limit (no outcome line: counted above as not measured or
  re-run). No process of mine is left here; none on the lane either (checked 06:52 UTC).
- D/ (probes, logs, fetched Viper, about 80 files of Viper) can be deleted at cleanup; the programs named above are the
  ones worth keeping for tests (D/p, D/p3).
