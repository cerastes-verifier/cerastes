# F4: what a fill flag starts with (record 0087 item 3)

**State.** Not committed. `f4-src-tests.patch` (the third build, with 20 tests, `list.txt`) applies on `288adb303d`; `f4-docs.patch` holds the record's and the page's text for it. All 20 tests gave their `expect:` lines in both modes, the self-test had 0 problems, and no program of the corpus but the pin `owning_field_loop_struct_copy_int_false_alarm.c` changed its Viper. No audit found a wrong program that verifies.

**Why it is not committed: right programs that verify today got a false `uninitialized`**, each time in shapes that no test of the corpus has.

| Build | The rule | Right programs refused | Read by |
|---|---|---|---|
| first (Part 2, then alone) | a store counts only through a pointer value | 12: a filled block moved in from another structure (`s = t;`, a swap); a store inside an expression (`s.n = *s.data = i;`) | `auditor-report-9-f4.md` |
| second | the flag starts false only where every block the loop can put into the site comes without a value, asked by pointer **type** | 10: the loop only frees the site and sets it to null while it allocates a scratch block of the same type elsewhere (a01, a03, a07, a12, a13, a15 to a17); it puts an unfilled block into the site and sets it back to null before the iteration ends (a09, a10) | `auditor-report-10-f4b.md` |

**The root.** The flag is one constant that is chosen before the loop from the loop's text: `true` asks each iteration that ends to leave a value in the block, `false` gives up the knowledge that a non-null block has one. The second build also refuses `programs/counsel3/k1_new_block_then_break.c` (verified on the base), whose member is never unwritten when an iteration ends: the unwritten block is stored right before a `break`. The same holds for `return` and `goto`.

**To build in session 2** (the owner's answer to question 2310 is (a), 2026-12-30; by reading, not built):
1. Start the flag false **only where the loop surely ends an iteration with an unwritten block in the member**: the store of a new block without a value stands in the loop's own list of statements, under no condition; nothing after it touches the member or can fill the block; no `break`, `continue`, `goto` or `return` follows it; and the conditions of the second build hold too. Everything unknown keeps today's value.
   There today's row at the end of an iteration fails whenever that point is reached, so what verifies today is lost only where no iteration gets past the store. The pin has this form. A store under an `if` keeps today's false alarm.
2. Must keep today's Viper: `programs/audit9/r*.c`, `programs/audit10/a*.c`, `programs/counsel3/`. Must-fail twins: w13 and w01 of audit 10.
3. One audit (Opus): which right programs does the base verify and the build refuse? If it finds one outside the sentence of 2310 (a), F4 goes to M8 and its pin stays.

**Session 2 built it (2026-12-30): the third version, and its one audit found a loss outside 2310 (a). F4 is M8's** (question 2311).
`f4d-src-tests.patch` (on `288adb303d`: code, self-test cases, 13 tests), `il-analyst-F4c-report-1.md`, `il-analyst-F4d-report-1.md` (the rule's text), `auditor-report-11-f4d.md` (the six `do` loops, the one-line repair, two text corrections), programs in `programs/{F4c,F4d,audit-f4d}`. A user's function that always returns null (`q01`) is why only the library's `malloc` counts.

**After F3 is in,** `f4-src-tests.patch` no longer applies as it stands: both create `src/viper/selftest_cases123.inc` and edit `lower.cpp`.
