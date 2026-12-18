# test-mutator-c5 report 5 (past-the-end constant offsets on frozen/c1c; the duplicate pin removed)

**Outcome.** (1) `tests/memory/negative/defarg_reject_byte_range.cpp` deleted (`rm`; `lit_reject_defarg_byte_range.cpp` is the one that stays). The three `reject_has_include*.c` pins and their two headers are untouched. (2) **No form verifies, in either mode: nothing blocks Commit 5.** Every constant offset past a literal's end, at every site asked, is refused by an `out-of-bounds` error at the line where the pointer is formed (the bound row is killable: the pointer past the end by two cells is not the one-past-the-end pointer the row allows), and a read through it is also a `permission` error. Seven owed must-fail pins written, all pass in both modes (`run_tests.py -j 2` in run-c1c2: **14 passed, 0 failed**) [R].

## The probe (frozen/c1c, run-c1c2's binary, c23 and c++20: identical in both modes) [R]
| form | result |
|---|---|
| (a) `const char *p = "abc" + 5;` then `char c = *p;` | fails: `out-of-bounds` at the initializer (+ EDG warning #170 `pointer_outside_base_object` there), `permission` at the read |
| (a') the same with no read | fails: `out-of-bounds` at the initializer (+ #170) |
| (b) `char c = *("abc" + 5);` | fails: `out-of-bounds` and `permission` at the line (+ #170) |
| (c) `const char *f(void) { return "abc" + 5; }`, caller reads `*f()` | fails: `out-of-bounds` at the return (+ #170); at the read `null-dereference` and `permission` |
| (c') the same, the caller only keeps the pointer | fails: `out-of-bounds` at the return (+ #170); `lifetime` at the caller's `f()` |
| (d) `const char *p = "abc"; p = p + 5;` then `*p` | fails: `out-of-bounds` at the assignment; `permission` at the read (no #170: not a constant expression of the literal) |
| (d') the same with no read | fails: `out-of-bounds` at the assignment |
(In an earlier probe form `(void)p;` without a read printed EDG's #550 "set but never used" in C++ only; the pins compare `p == 0` instead.)

## Owed pins (for Commit 5 or 6): `tests/memory/negative/lit_offset_past_end_*.c`, written by hand (script `build/m4.6/s5/test-mutator-c5/past.py` + `mkpast.py` only produced the headers; edit the files if you change one)
| file | expect rows (both modes) | twin |
|---|---|---|
| `lit_offset_past_end_local_read.c` | out-of-bounds @ L11, frontend-warning pointer_outside_base_object @ L11, permission @ L12 | `lit_ptr_local_offset.c` |
| `lit_offset_past_end_local_noread.c` | out-of-bounds @ L10, frontend-warning pointer_outside_base_object @ L10 | `lit_ptr_local_offset.c` |
| `lit_offset_past_end_deref.c` | out-of-bounds, permission, frontend-warning pointer_outside_base_object, all @ L11 | `lit_subscript_const.c` |
| `lit_offset_past_end_return_read.c` | out-of-bounds + warning @ L12 (the return), null-dereference + permission @ L17 (the read) | `lit_returned_unread.c` |
| `lit_offset_past_end_return_unread.c` | out-of-bounds + warning @ L11 (the return), lifetime @ L16 (the call's use) | `lit_returned_unread.c` |
| `lit_offset_past_end_assign_read.c` | out-of-bounds @ L11, permission @ L12 | `lit_ptr_local_assign.c` |
| `lit_offset_past_end_assign_noread.c` | out-of-bounds @ L10 | `lit_ptr_local_assign.c` |
Header text: each says what it pins; the expect rows are from the probe above (written before the run; the only edit after the first probe was the `lifetime` row of `return_unread`, which I had first put at the `return p == 0` line and the probe puts at the call `const char *p = f();`: question 160, a row corrected before any `run_tests.py` run, reason in the file's own pre-registration line is the probe itself). Note for test-mutator-c4: these are the past-the-end cases its report 3 §2 left open; the `"abc"[4]` and string-argument sites it names are existing pins (`lit_ptr_local_init_past.c`, `lit_strlen_arg_offset_past.c`).

## The C2 lane
Finished (`done 5060` s): see report 6.
