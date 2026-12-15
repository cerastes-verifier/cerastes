# auditor report 5: Audit X2 round 3 (M4.5f3 session 6), the walk's second fix: no blocking finding; 1 should-fix (the two new refusal texts are reachable and unpinned; one over-refusal left), 4 notes

2026-12-15, 11:02 to 11:13 New York time (11 of the 15 minutes). Session worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`, `git diff 7e50d816 -- src`; binary
`build/m4.5f3/s6/frozen/x6/cerastes` by absolute path (`sha256sum`: 0d775862..., cerastes-fe 08a8471a..., as its SHA256
file and the report say; `cmp` equal to `build/cerastes`) [R]. Read-only: I wrote only under `build/m4.5f3/s6/audit-x2/`
(`p6/`, `out6/`, `vpr6/`, `t6/`, `w48c.il`, `w48.il`, `run6.sh`, `run6-all.log`) and this file. No process of mine is running [R: `pgrep`]. Advisor not called.
[R] = I ran it and read the output; [I] = inferred from reading. `p/` and `p6/` are under `build/m4.5f3/s6/audit-x2/`;
source lines are `src/backend/encode.cpp` of the session worktree.

## Verdict

**No wrong verification found; the fix does what it says and excuses nothing it should not.** On x6 [R]: my 65 attack
programs are all still refused or correct; 34 new ones aimed at the new paths are all refused; the nine programs that x5
refused wrongly now verify, and every wrong `check` put beside them fails at its line, with Viper identical to the C
spelling's where I wrote the twin (6 pairs). 126 of my 140 earlier probes print byte-identical output on x5 and x6; the 14
that differ are the intended ones. One should-fix, about tests and a statement of the report, and notes.

## Should fix

1. **Both new refusal texts are reachable and neither has a test.** The report could not reach them ("Not exercised: I
   could not build a program that reaches this text"). Both are printed by programs I ran [R]:
   - the first (`:36483`, a reference to the variable): `p/a05_ref_arg_lemma.cpp`, at line 9, the call `lem2(t)` of a
     lemma whose parameter is `const S&`: `error #cerastes-ghost: the parameter "t" is used here in a way this version
     does not read: its address is taken, or the use is not the object of a member of cerastes::seq<T> or the source of
     its copy constructor (...)`. The line is the use, as intended. (The file has a second rejection, `unsupported_type`
     at line 4, the other lemma's parameter; the sweep is a lemma's own.)
   - the second (`:36484`, a kind the walk does not read): `p6/w48c_addr_const_code.cpp`, at line 11, its only error:
     `S w = t; if (p == &garr[1]) { CERASTES_CHECK(w == t); }` with `int garr[3];` a global: `error #cerastes-ghost: an
     expression of a kind this version does not read in a lemma whose parameter "t" the front end flags as address-taken
     (...)`. **This is a program that only the walk refuses** (the one neither the implementer nor I had found), and it is
     a remaining over-refusal: the same lemma with an `int` in place of the class (`p6/w48d_...`) and in the C spelling
     (`p6/w48e_...`) is read (both reach verification and report `lifetime` and `pointer-comparison` for the unconstrained
     `p`), and the class form with the comparison in a `check` instead of an `if` is read too (`p6/w48_...`, `w48b_...`).
     Cause: in code the operand is a constant of kind `ck_address` (`--il_display`: `w48c.il:48551`, one such constant);
     in the `check` it stays an `eok_address_of` operation (`w48.il`: no `ck_address`) [R]. The walk's `enk_constant` case
     (`:30465`) refuses a constant that is not `ck_integer` [I: that this is the node it stops at].
   Invariants 2 and 3: a refusal and its text need a must-fail test. `a05` and `w48c` are the two pins. Whether `w48c`
   stays refused (rare, fail-closed, the text now true and at the line) or the walk takes an address constant as a leaf (it
   names an object of static storage, never a lemma's automatic variable [I]; a lemma local with a storage class is refused)
   is the orchestrator's choice; if it stays, record 0074 item 12 and the page should say so.

## Notes

2. Depth: the walk's bound of 1000 (`:30382`) never decides. The reader refuses an annotation expression deeper than 256
   first: `p6/w35b_depth_900.cpp` and `p6/w35_depth_1100.cpp`, `unsupported_annotation_expression` "an expression nested
   deeper than 256 levels" (`src/backend/expr_tree.cpp:341`) [R]. So (c) is closed for every depth the reader reads
   (`p/g6_depth.cpp`, 70 terms, verifies; `p6/v16_depth_value.cpp`: `== n + 70` verifies, `== n + 69` fails); the comment
   "the reader's own bound" is true of `first_pure_write`, and the bound a user meets is 256.
3. The test-mutator's pins for (a) and (b) exist and pass on x6 by direct run [R: `t6/`]:
   `tests/annotations/seq_class_lemma_field_and_cond.cpp` (verified), `negative/seq_class_lemma_field_and_cond_wrong.cpp`
   (`check` at L20), `negative/seq_class_reject_lemma_local_no_initializer.cpp` (`cerastes-ghost` at L13). The must-fail of
   the pair, `w.size() == 2`, fails whichever arm is read; if the arm chosen in a lemma is to be pinned, `p6/v07`, `v08`,
   `v09` are one-sided (`w == t`, `w == u`, the arms swapped) and each has a C twin with identical Viper.
4. `git diff 7e50d816 -- src` in the session worktree lists `src/backend/seq_class.cpp` and `.h` as deleted: they are
   untracked there. `git show 7e50d816:<file> | cmp`: both identical, and `include/cerastes.h` identical [R]. The diff of
   `encode.cpp` is the walk and the sweep's text and nothing else [R: read whole, 189 lines].
5. The frozen binary is newer than the source it should be built from (`encode.cpp` 10:49:17, `frozen/x6/cerastes`
   10:52:54) [R]: consistent with the diff, not a proof; I did not rebuild (read-only).

## The three checks

**(1) Nothing excused that is an address or a write** [R]. The 65 attack programs of report 4 on x6: 58 refused, 4 report
their wrong `check`, 3 verify (`a06`, `d44`, and `a13b`, which is item 1 (b) of report 4, now read). All 140 earlier
probes, x5 against x6 (`cmp` of `out/` and `out6/`): 126 identical; the 14 others are the nine named (`c3`, `c4`, `c6`,
`e1`, `b01`, `b03b`, `a13b`, `b02`, `g6` verify), `b05` and `b05b` (a field in a `check` and in an `if`: verify, rightly),
`b01n` (now reports its wrong `check`), `g10` (now `fold` at L23; the C spelling's error exactly: `p6/g10c_...`, 189 Viper
lines and 74 map rows identical) and `a05` (the new text). New attacks, `p6/n01` to `n34`, **34 of 34 refused**, the reader
first in each: `?:` arms that are `*&t` (init and object: n01, n02), a reference cast, a C cast, `const_cast`, a move
cast (n03, n04, n31, n29), an assignment (n05), a comma (n10), a `throw` (n18), `*q` of an `S*` parameter (n27); an
assignment TO a conditional as a statement, in an initializer, in an `if`, by `.operator=` in an initializer and as a
statement (n06 to n09, n30); a condition that takes an address, `&t != nullptr` and `(&t)->size()`, also nested in an
inner arm, and a lambda as condition (n11, n12, n20, n21); the address of a conditional in a pointer local, an `if`, a
`check`, through `->`, and bound to a reference local (n13 to n17); a destructor call on a conditional (n19); a real
address under a 70-term sum, in a `check` and in code (n22, n23: the depth no longer hides what lies below 64); a field
access beside `(&t)->size()` (n24), `q->*pm` (n25), a struct with a class member (n26), GNU `?:` (n28),
`cerastes::old(t)` in a body, a string and a floating constant (n32 to n34). **A field of a class variable does not
exist**: the class has member functions only (`include/cerastes.h:271` to `:306`) [R]. By reading [I]: `enk_field`
(`:30459`) is the second operand of a field operation, whose first operand is still walked; `lemma_walk_binding`
(`:30395`) counts only the target variable itself under compiler-generated adjustments, sends everything else, the
condition included, to the ordinary walk, and is called at the two binding places only.

**(2) The newly accepted programs read the right values** [R]; each line marked F is reported and its companions verify:
a field in the contract and in `check`s (`p6/v01`, `v02`: `w.size() == 1`, `p->x == 2`), a field read with no permission
(`v03`: `null-dereference` and `permission`), a wrong `ensures` over the field (`v04`), the class parameter only in
`check`s (`v05`), the list lemma (`v17`: `two.size() == 2` at L41; `e1` against `e1c`: 244 Viper lines and 112 map rows
identical), `?:` as a copy's source (`v06` verifies; `v07`, `v08`, `v09` fail one-sided; the four C twins have identical
Viper and maps), as the object of `size` (`v10`: its L9 `check` of `t.size() == 1` fails, rightly, since the arm of size 1
may be `u`, so the line I had marked, L11, is not reached; `v10b`: that line alone, reported) and of `[]` (`v11`: the index
row when the other arm may be empty; `v11b`), in a `check` and as the argument of `==` (`v12`, `v14`), nested (`v13`), as a lemma-call argument, both arm orders
(`v15`: the callee's precondition at L14 and L19, and the lemma `ok` verifies), the 70-term sum (`v16`). Beside them,
shapes the walk passes for the first time under my eyes: constant-initialized integer and pointer locals, empty
statements, `return;` (`p6/w42` to `w47`) and a `pure` function that returns the class (`w49`, whose wrong `check` is
line 12, not the 11 of its comment), each with its wrong `check` reported.

**(3) Read-only members only.** The walk's binding (1) is taken for `m != SeqMember::none && m != SeqMember::assign`
(`:30481`); an `operator=` call falls to the ordinary walk, where its object is a plain reference and fails [I]. In the
header every member but `operator=` is `const` and returns by value (`include/cerastes.h:284` to `:305`) [R]. The reader
still refuses every write before the sweep: `p/a09*` (8), `a22`, `d35` unchanged on x6, and n05 to n09, n30 [R]; the
walk's own answer for `operator=` cannot be observed separately for that reason.

## Claims reproduced, and not

- Reproduced [R]: the hashes; "verify now (x5 refused)" for the nine; `g10`'s error being the C spelling's; `g6b` still
  verifies; the three tests added since the snapshot that touch this fix, by direct run.
- Superseded, not false: "Not exercised: I could not build a program that reaches this text" and "No program only the
  walk refuses is known to me" (should-fix 1: `a05` reaches the first text, `w48c` the second and is refused by the walk
  alone).
- Not run: `proof.sh x6` and its tables (regen_vpr, vprdiff, self-test, rejections, rejtexts, format), the 114 class
  tests on x6 (the implementer's `tout-x6/`; I ran the 140 probes instead), the implementer's `q1` to `q7`.

Files: `build/m4.5f3/s6/audit-x2/`: `p6/` (80 new programs), `out6/` and `vpr6/` (x6: the 140 earlier probes and the new
ones), `t6/` (the three tests), `w48c.il`, `w48.il`, `run6.sh`.
