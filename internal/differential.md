# Differential: cerastes against VeriFast and against CH2O (M4)

One of M4's acceptance items (`plan.md`): do cerastes and VeriFast agree on the programs that cerastes ported from VeriFast? Made in
M4.8 session 1 (2026-12-30) by running both tools; the runner and the raw tables are in `internal/pending/m4.8/` (`tools/vf_*.py`,
`s1/lane-v-tables.md`). M5's gate G2 adds the template tests (`tests/differential/verifast/`).

**Result.** 26 ports of 23 originals: **24 have the same verdict; two differ, each by a named class** (the overflow check; a duplicate
name that VeriFast itself rejects). Of the 87 must-fail twins 72 have a counterpart edit in the original: VeriFast fails 71 of them and
verifies one, where cerastes is the stricter side. No program was found that cerastes verifies and VeriFast refuses, but for `cell.c`
and `functions.c`, explained below.

**What was run.** VeriFast 0fb63506 (`generic2`), `bin/verifast` of 2026-10-07, on unmodified originals with the command of its own
`testsuite.mysh` (four originals have no line there: `-c`). cerastes at `6a648313a2`, each port and twin in C23 and C++20 (226 runs, every
one as its `expect:` lines say, the two modes alike). **Agreement** means the same verdict and, where both fail, the same line through
the port's line map.

**What the comparison cannot show.** VeriFast stops at its first error, so one error a program is compared. It has no error
categories. Its suite runs 13 of the originals with `-disable_overflow_check`; with the check on, 11 of the 24 ports that agree would
fail in VeriFast at an arithmetic operation (column "check on"): cerastes always checks overflow, and the port states the bound that
the original leaves out. So on those 11 the two tools agree about memory and values, and cerastes proves more.

## The 26 ports

| Port (`tests/memory/verifast/`) | Original (line of `testsuite.mysh`) | Command | VeriFast | check on | cerastes | Twins: same line / same statement / differ / no counterpart | |
|---|---|---|---|---|---|---|---|
| `account.c` | `tutorial_solutions/account.c (439)` | `verifast -c -disable_overflow_check` | verified (9) | verified (9) | verified (both) | 1 / 0 / 0 / 0 | agree |
| `address_of_local.c` | `examples/address_of_local.c (94)` | `verifast -c -disable_overflow_check -allow_should_fail` | verified (70); its 3 `should_fail` lines fail as marked (158, 174, 185) | fails at 5: Potential arithmetic underflow | lifetime@130, lifetime@137, lifetime@146 (both) | 0 / 0 / 0 / 0 | agree, same three failing lines |
| `byref.c` | `tutorial_solutions/byref.c (455)` | `verifast -c -disable_overflow_check` | verified (58) | verified (58) | verified (both) | 2 / 2 / 0 / 0 | agree |
| `call_in_struct_init.c` | `tests/call_in_struct_init.c (510)` | `verifast -c` | verified (3) | - | verified (both) | 1 / 0 / 0 / 0 | agree |
| `carrays.c` | `examples/carrays.c (274)` | `verifast -c -allow_should_fail` | verified (11) | - | verified (both) | 2 / 0 / 0 / 0 | agree |
| `cell.c` | `examples/cell.c (no line)` | `verifast -c` | fails at 37: Potential arithmetic underflow | without: verified (28) | verified (both) | 2 / 5 / 0 / 0 | **overflow check** |
| `deposit.c` | `tutorial_solutions/deposit.c (440)` | `verifast -c -disable_overflow_check` | verified (13) | fails at 35: Potential arithmetic underflow | verified (both) | 1 / 0 / 0 / 0 | agree |
| `functions.c` | `examples/functions/functions.c (no line)` | `verifast -c` | fails at 17: Duplicate datatype name. | - | verified (both) | 0 / 2 / 0 / 0 | **duplicate name** |
| `global_points_to_syntax.c` | `examples/global_points_to_syntax.c (185)` | `verifast -disable_overflow_check` | verified (17) | fails at 19: Potential arithmetic underflow | verified (both) | 1 / 1 / 0 / 1 | agree |
| `globals.c` | `examples/globals.c (184)` | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 2 / 0 / 0 | agree |
| `globals_heap.c` | `examples/globals.c (184)` | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 0 / 0 / 0 | agree |
| `globals_struct.c` | `examples/globals.c (184)` | `verifast -disable_overflow_check` | verified (17) | fails at 17: Potential arithmetic overflow | verified (both) | 1 / 0 / 0 / 0 | agree |
| `issue310.c` | `tests/issue310.c (no line)` | `verifast -c` | verified (4) | - | verified (both) | 0 / 1 / 0 / 0 | agree |
| `malloc_block.c` | `tutorial_solutions/malloc_block.c (no line)` | `verifast -c` | verified (3) | - | verified (both) | 2 / 0 / 0 / 0 | agree |
| `memcmp.c` | `tutorial_solutions/memcmp.c (476)` | `verifast -c` | verified (14) | - | verified (both) | 1 / 1 / 1 / 2 | agree |
| `memcpy.c` | `tutorial_solutions/memcpy.c (475)` | `verifast -c` | verified (20) | - | verified (both) | 3 / 1 / 3 / 0 | agree |
| `popn.c` | `tutorial_solutions/popn.c (446)` | `verifast -c -disable_overflow_check` | verified (56) | fails at 55: Potential arithmetic underflow | verified (both) | 1 / 2 / 0 / 0 | agree |
| `push_all.c` | `tutorial_solutions/push_all.c (451)` | `verifast -c -disable_overflow_check` | verified (87) | fails at 98: Potential arithmetic overflow | verified (both) | 0 / 2 / 0 / 2 | agree |
| `reverse.c` | `tutorial_solutions/reverse.c (452)` | `verifast -c -disable_overflow_check` | verified (54) | verified (54) | verified (both) | 2 / 1 / 2 / 1 | agree |
| `stack.c` | `tutorial_solutions/stack.c (443)` | `verifast -c -disable_overflow_check` | verified (31) | verified (31) | verified (both) | 2 / 3 / 1 / 1 | agree |
| `strlen.c` | `tutorial_solutions/strlen.c (477)` | `verifast -c -disable_overflow_check` | verified (8) | fails at 6: Potential arithmetic overflow | verified (both) | 3 / 2 / 0 / 2 | agree |
| `struct_assignment.c` | `examples/struct_assignment.c (265)` | `verifast -c` | verified (67) | - | verified (both) | 0 / 1 / 0 / 0 | agree |
| `sum.c` | `tutorial_solutions/sum.c (445)` | `verifast -c -disable_overflow_check` | verified (52) | fails at 55: Potential arithmetic underflow | verified (both) | 5 / 2 / 0 / 2 | agree |
| `sum_full.c` | `tutorial_solutions/sum_full.c (449)` | `verifast -c -disable_overflow_check` | verified (44) | fails at 73: Potential arithmetic underflow | verified (both) | 0 / 3 / 0 / 3 | agree |
| `swap.c` | `examples/swap.c (267)` | `verifast` | verified (13) | - | verified (both) | 0 / 1 / 0 / 1 | agree |
| `swap_main.c` | `examples/swap.c (267)` | `verifast` | verified (13) | - | verified (both) | 1 / 0 / 0 / 0 | agree |

- **Overflow check** (`cell.c`): VeriFast fails at line 37, "Potential arithmetic underflow", and verifies with
  `-disable_overflow_check`; the port bounds the values in its `requires`.
- **Duplicate name** (`functions.c`): VeriFast refuses the unmodified file at line 17, "Duplicate datatype name", because a ghost
  name of the file is now in its own prelude. A copy with five ghost names changed verifies, without the overflow check.

## The must-fail twins

A twin is a port with one mistake. The same mistake was made in the original where the line map has a counterpart.

| | Twins |
|---|---|
| VeriFast fails with its message at the counterpart line | 33 |
| VeriFast fails while it executes the counterpart line, and its message points at the contract clause that this line consumes | 32 |
| VeriFast fails elsewhere, or verifies (below) | 7 |
| The original has nothing to edit (a bound, a measure, a helper or a caller that only the port has) | 15 |
| **Together** | **87** |

By the message's line alone the figure is 33 of 72; the 32 are counted apart because the two tools name the same failure from its two ends.

| Twin | cerastes | Original line | VeriFast at / executing | Why |
|---|---|---|---|---|
| memcmp_invariant_no_result | postcondition@43 - yes (c23, c++20) | 22 | 8 / 13 | loop contract (VeriFast's requires/ensures) against loop invariant: cerastes fails the function's postcondition, VeriFast the loop's `ensures` |
| memcpy1_body_wrong_value | invariant-preserved@33 - yes (c23, c++20) | 23 | 24 / 22 | loop contract against invariant: as memcpy_body_wrong_value (24 against 23) |
| memcpy_body_wrong_value | invariant-preserved@18 - yes (c23, c++20) | 6 | 7 / 5 | loop contract against invariant: same loop, VeriFast fails its `ensures` (7), cerastes invariant-preserved at the invariant (counterpart: `requires`, 6) |
| memcpy_test_null_zero_count | permission@47 - yes (c23, c++20) | +47 | verified | VERDICT DIFFERS: VeriFast verifies `memcpy(0, 0, 0)`; cerastes's range atoms need a non-null pointer into a live block (the port's header, item 3) |
| reverse_dispose_nonempty | check@121 - yes (c23, c++20) | 153 | 155 / 155 | the port's own `check(head == NULL)` before its `abort` stands for VeriFast's leak report at the end of the function |
| reverse_push_wrong_value | postcondition@70 - yes (c23, c++20) | 66 | 35 / 64 | predicate value parameter (question 548): VeriFast fails the `close nodes(n, ints_cons(value, values))`, cerastes, whose predicate has no value, the postcondition |
| stack_dispose_nonempty | check@95 - yes (c23, c++20) | 67 | 69 / 69 | as reverse_dispose_nonempty |

Four classes, none a wrong verification by cerastes: **a stricter rule** (a copy of zero bytes from and to a null pointer: cerastes's range
atoms ask for a pointer into a live block for every count; the port's header, item 3); **a loop contract against a loop invariant** (three: VeriFast's loops there have a `requires` and an `ensures`, so the mistake
shows at another line); **the port's own check** (two: `check(head == NULL)` before the end stands for VeriFast's leak report at the end);
**a predicate with a value parameter** (one; cerastes's has none: question 548).

## CH2O's example programs

Krebbers's thesis (2015) gives a formal semantics of C11 and says of small programs whether they are defined. 25 programs of chapter 2
and section 6.3, written in C23 and run on the same cerastes. **None that CH2O calls undefined verifies.** "Gap" is a defined program
that cerastes refuses (fail closed). Record 0088 changed `c19`, which was run again with it.

| Program (page of the thesis) | CH2O | cerastes at `6a648313a2` | |
|---|---|---|---|
| c01 dangling after scope (25) | undefined | lifetime | agree (goto restated: backward goto is refused) |
| c02 byte-wise copy (26) | defined | rejected (cast to `unsigned char *`) | gap: character-type access (M8) |
| c03 padding (27) | unspecified | rejected | same gap |
| c04 `f(&x,&x)` (28) | defined | permission at the call | gap: aliased arguments (1707) |
| c05 union effective type (28) | undefined | rejected (union) | agree |
| c06 punning pointer (30) | undefined | rejected | agree |
| c07 free, malloc, `p == q` (30, 102) | undefined | lifetime | agree |
| c08 `p < a + 4` loop (31, 102) | defined | verified | agree (counter for the measure: `p - q` in `decreases` is M8) |
| c09 `&x + 1 == &y` (31, 101) | undefined | pointer-comparison | agree |
| c10 the same through a call (32) | undefined | pointer-comparison | agree |
| c11 `(x=3)+(x=4)` (32) | undefined | rejected (unsequenced) | agree |
| c12 `(x=3)?(x=4):(x=5)` (33) | defined | verified | agree |
| c13 `assign(&x,3)+assign(&x,4)` (33) | defined, 3 or 4 | unsequenced | gap: two calls that may write one object (0039) |
| c14 indeterminate uchar `+ 0` (34) | undefined | uninitialized | agree |
| c15 pointer to integer (35) | undefined | rejected | agree |
| c16 `s1.a == s2.b` (101) | defined | verified | agree |
| c17 `s1.a == s1.b + 3` (101) | defined | pointer-comparison | gap: one past across members' blocks (0037 item 12, 0028 item 16); Part P does not change `==` |
| c18 `s1.a == s2.b + 3` (101) | undefined | pointer-comparison | agree |
| c19 `s1.a <= s1.b` (101) | defined | pointer-comparison; **verified, result 1, since record 0088** | agree since record 0088 (`tests/memory/ch2o_member_le_same.c`) |
| c20 `s1.a <= s2.a` (101) | undefined | pointer-comparison | agree; Part P must keep it |
| c21 `s.a - s.b` (102) | undefined | pointer-comparison | agree; keep (restated with pointer locals: the folded form is refused) |
| c22 `(s.a+3) - s.a` (102) | defined | verified | agree (same restatement) |
| c23 `a + 15` of `int[10]` (103) | undefined | out-of-bounds | agree |
| c24 `(short*)(void*)&x` (103) | undefined | rejected | agree |
| c25 misaligned `int*` (103) | undefined | rejected | agree |
