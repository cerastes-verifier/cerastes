# Audit C (Opus): Part C, structure copies take the least share (M4.5e1f session 1)

Audited: `refs/tmp/e1f-s1-p1` = c44dc1a846 against `refs/tmp/e1f-s1-d2` (`src/vir/lower.cpp`, `src/viper/selftest_cases108.inc`), record 0081 items 1, 3, 5, T-C, binaries `frozen/p1` and `frozen/d2`. 2026-12-26, 22:23 to 23:08 New York. Paths are under `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f/build/m4.5e1f/s1/`; my programs, outputs and emitted Viper are in `auditor-c/` (`<file>.<binary>.<std>.out|.vpr`). Line numbers are p1's `src/vir/lower.cpp`.

## Verdict

**No unsoundness found; nothing BLOCKING.** No wrong program of mine verifies with p1. Every false check, wrong postcondition, lost share, given-away slot and element without a value behind or at a copy is reported, or the run ends without a verdict (exit 3), never "verified". One SHOULD-FIX: the time rule (question 1917) as built does not keep copies inside the plan's section 5. Wrong programs of ordinary shapes that d2 answers with the right error in 6 to 35 s take 3 to 6 times longer on p1, or get no verdict at all: three shapes gave none in 150 to 200 s.

## BLOCKING

None.

## SHOULD-FIX

**C1. `many_read_atoms` (13189) is too narrow for copies: wrong programs beside ONE more structure or cell of the field are over the time rule** (new <= 1.5 x base + 10 s; "still over: a shape keeps the first slot"). Fail closed (exit 3 or late), but the user loses an error line that d2 prints. The condition counts read ranges and read cells of `requires`, two of a kind; owned atoms and the mix "one range and one cell" do not count. In all rows the kept slot is `a[0]`, so d2's first-slot `rd` is right and d2 reaches the false check. `struct B { int a[4]; int n; }`, `struct A { int a[4]; }`, all through `cerastes verify`, one run at a time, load 5 to 20 from others:

| program | `requires` and body | d2 | p1 | limit |
|---|---|---|---|---|
| `auditor-c/u/z1.c` | `reads(*s) && owns(*e)`; keep; `t = *s`; false check on `t.a[3] == e->a[2]` | 12.0 s, 18.8 s | 36.3 s, 58.5 s | 28 s |
| `auditor-c/u/u2_one.c` | `reads(*s) && owns(*d) && owns(*e)`; keep; `*d = *s`; false check | 24.5 s, 23.9 s | none in 80 s; 116.6 s | 46 s |
| `auditor-c/u/u3_local.c` | `reads(*s) && owns(*e)`; keep; `t = *s; *e = t`; false check | 17.0 s, 36.4 s | none in 80 s, **none in 200 s** | 35 s |
| `auditor-c/t/t3.c` | `reads(*x) && reads(*s)`, `x` an `int`, `struct A`; keep; `t = *s`; false check | 6.6 s, 6.0 s (`check`, and today's false `permission`) | **none in 150 s, none in 200 s** | 19 s |
| `auditor-c/t/t6.c` | `reads(*x) && owns(*d) && owns(*s)`; keep; `*d = *s`; false check | 18.6 s | 107.5 s (one run) | 38 s |
| `auditor-c/t/t11.c` | `reads(*s) && owns(*d) && owns(*e)`; two copies; false check | 34.6 s, 45.9 s | none in 150 s (one run) | 62 s |

Inside the rule: one structure alone with one, two or three copies (`z2` 9.6 / 16.5 s, `t7` 16.1 / 26.3 s), element to element of an owned range (`t10` 5.1 / 5.6 s), beside an owned range of `int` (`t9` 9.3 / 13.4 s), and the verified twin of t11 (`u1_ok` 6.6 / 12.9 s). So the correct programs are inside the rule and the wrong ones are not, as in Audit A's S1.
- The two texts of a pair differ only by the two statements and `rd`'s binding (diffed for `u2_one`, `t3`, `c02_dd`).
- The record's T-S sentence "One read range beside one read cell (6.3 s against 8.7 s) ... is not concerned" holds for calls and is false for copies (`t3`). The text prepared for item 5 (`orch/c3-docs.py`) says copies share the calls' time rule; that is what the numbers above speak against.
- No committed or planned test sees it: the 16 new tests' vacuity twins hold one structure each, and the pin is the two-`reads` form.
- Options, for the orchestrator: (a) a condition of its own for copies: the first slot where `requires` holds any second atom of the field, read or owned, beside the source. That gives up correct programs such as a copy beside an owned output structure after a keep of a slot that is not the first (`struct_array_copy_after_keep_pointer.c`, `least_copy_other_kept` would flip back), so measure which of the 16 tests it undoes first; (b) the owner's word to accept "Silicon did not finish" on such wrong programs; the Memory page then says so. I do not recommend (a) or (b) over the other: (a) is what section 5 says to the letter.

## NOTES

1. **Written once, over a bound slot.** `array_copy_stmt` (8371) has one caller (24881). `src_name` is a fresh temporary assigned once (8387 to 8388); the statements and `rd`'s binding follow with nothing between (8401 to 8415), so `rd` is read in the state the statements saw. A script over the emitted Viper of my 39 kept p1 files (254 statements, 4 of them a call's): each of the 250 copy statements stands directly after its two `var` lines, and directly before the next field's group or the binding `t := (lm < lm') ? lm : lm'`; the count of guard, bound and witness is one literal; receiver, field and slot agree in bound and witness and with the `copy_arr_<t>` call; no number occurs twice in a method.
2. **`N` is the member's true length:** `at.count` of the member's own type, which `s.addr` and `s.expr` must share (8373 to 8380). Seen with 1, 2, 3, 4, 5 and 100000 (`auditor-c/w/f03_one.c`); a flexible array member is refused (`f04_flex.c`). The printer refuses a literal below 1.
3. **A wrong `rd` only refuses.** `copy_arr_<t>` takes `acc(.., rd)` of the source and gives back the same `rd`, the old values and the set flags; it needs `none < rd <= write`. Nothing it ensures grows with a smaller `rd`: the caller learns the destination's values (from `write` on the destination, whose rows are unchanged) and what it knew. Programs: a share kept before the copy cannot be given back after it, nor the slot written, given away or freed (`c02_dd.c`, `f06_later.c`, `y7.c`); a slot given away whole makes the least `none`, reported at the copy (`c03_none.c`, `f03_one.c`); an element without a value is `uninitialized` (`c03_none.c`).
4. **The shared helpers changed nothing for calls.** `least_statement` and `many_read_atoms` are the old lambdas' bodies moved (same receiver, trigger, bounds, count, counter; the condition negated once). Beside the self-test I compared the emitted Viper of 38 C tests, d2 against p1: the `range_least_*` positives and vacuity twins, `range_call_reads*after*`, and four copy tests without a keeping call: 38 byte-identical, 34 of them with statements. That is enough together with the self-test; the whole corpus (`proof.sh`) is Commit 3's.
5. **`may_be_read_only_place` and `in_walk` are about completeness only:** each only chooses between the statement and today's first slot, both sound. A `const` structure of static storage is refused by the front end (`x3.cpp`, c++20). I could not build a copy in a kept walk either: atoms beside an instance are refused (`f10_walk.c`).
6. **Which text prints after a use after free:** a copy of a freed structure whose only member is the array says "copies `s->a`, whose elements the function may not hold (a callee may have kept them)" (`y7.c` L10). The row and its text are older than Part C (read; d2 not run on it).
7. **My slip:** one of my commands globbed the session's shared `tasks/` directory for my output, so it read other agents' transcripts and its own growing output until the harness killed it at 5 GB (about 22:59). The harness removed that file (checked: nothing of mine over 50 MB is left in `/tmp`). Nothing was written to or stopped outside my own files and processes.

## Programs (p1; every wrong function in them has at least one error at a wrong line; where the first error ends the path, a later one is not printed)

| files | forms |
|---|---|
| `w/c01_forms.c`, `x/x1.cpp`, `x/x2.cpp` | initializer, assignment, nested member, a member as the source; C++ `B t = *s`, `B t(*s)`, `B t{*s}`, `t = *s`, `*d = *s`, `auto` |
| `w/c02_dd.c`, `w/f01_alias.c` | `*d = *s` under `d != s`; `d == s` possible; a source that may be null (both modes for f01) |
| `w/c03_none.c`, `w/f03_one.c`, `x/y7.c` | slots given away, a destination that lost a share, no value, freed source, lengths 1 and 100000 |
| `w/c04_loop.c`, `x/y8.c`, `x/y4.c` | copies in `while`, `for`, `do`, nested loops with `continue` and `break`, a `for` init; a keep inside the loop (`permission` at the back edge) |
| `w/c05_ctl.c` | a keep on one path only, `switch`, a forward `goto` over the copy, a function that keeps through its own recursion |
| `w/c06_elem.c`, `x/y11.c` | `p[i]` of a range as source, `p[n]` (`out-of-bounds`), element to element, a local array of structures, an array member of structures beside a cell array |
| `w/f05_glob.c`, `w/f06_later.c`, `x/f08_pred.c` | global source and destination; lends, second keeps and second copies after a copy; a program with a predicate (`--exhaleMode=2`) |
| `w/d07a.c` to `d07d.c` | members of pointers, `char`, `_Bool`; a write through a copied pointer |
| `x/y5.c`, `x/y6.c` | by-value parameter and return (`y5`: no statement, cells are read one by one), a copy of a by-value parameter |

Refused by the front end, so nothing to test: a copy under `&&`, in a comma or as a value (`y1`, `y2`, `y9`, `y10`); by the encoder's text also in a `?:` arm and in a `for` step (read, `src/backend/encode.cpp` 44587 to 44600, not run).
No verdict: `w/c07_ptr.c` (90 s) and `w/f09_two.c` (100 s), four and three wrong functions in one file. c07's four functions were then run alone (`d07a` to `d07d`): each reported. `d07c` takes 69 s, but with the first slots kept d2 needs 73 s and p1 46 s, so that slowness is not the statement's. f09's three functions were not run alone, nor `t/t8.c` (four `int` arrays in one structure; d2 22.5 s) on p1: I stopped that run for time.

## Reproduced, and not checked

Reproduced: the implementer's "one caller"; the emitted form of T-C; that calls' text is unchanged (38 tests); that a wrong program beside a second atom is slow (its table's shapes I did not re-run; mine are others); that `frozen/p1/cerastes` is cp-wt's build and that cp-wt's `lower.cpp` and `emit.cpp` equal the snapshot's.
Not checked: the self-test's 5,568 cases and the 13 `least_copy_*` (read, not run); the smoke probes and T-C's witness check (not re-run; my false checks after each copy show live paths); the 16 new C tests and the lint of the copy form (others' work in progress); the function-pointer keep before a copy (`f07_fp.c`: my contract was refused); c++20 beyond x1, x2 and f01; the cause of C1's times; the times of a shape whose kept slot is not the first (there d2 stops at the false `permission`, so no fair pair exists).

Everything I started has ended.
