# edg-backend-b report 2 (S11 session 1): Part B's Silicon set here, encoding.md, the receiver count

W = the s11 worktree, S = W/build/s11/s1. Times UTC (2026-12-22). [R] = output of my commands or files read; [I] = inferred.
Binaries: frozen/a1 and frozen/b1 (b1's and src/'s hashes rechecked after the phase 1 runs and before step 2). One
Silicon run at a time, each after 6 GB available (advisor report 2 q5: a listed deviation from plan section 0's "more than 40
runs go to the box").

## Step 1: the six pinned false alarms on b1 [R] (`S/b1/silicon/false-alarms.txt`; `S/tools/b_set.py`)

**All six keep their exact error lists (category, line, count), 11 of 11 runs, none verifies. No STOP.**

| list line | test (under tests/) | mode | s | errors (= `expect:`) |
|---|---|---|---|---|
| 1 | long/memory/negative/owning_global_leaf_replace_member_false_alarm.c | c23, c++20 | 214, 120 | invalid-free@45 x3, uninitialized@45, lifetime@51, permission@57 x4, leak@58, permission@58 x2, uninitialized@58 x2 |
| 2 | long/.../owning_global_leaf_replace_struct_false_alarm.c | c23, c++20 | 221, 276 | invalid-free@47 x3, uninitialized@47, lifetime@53, invalid-free@54, leak@60, permission@62 x4, leak@63, permission@63 x2, uninitialized@63 x2 |
| 19 | memory/negative/heap_loop_replace_false_alarm.c | c23, c++20 | 13, 13 | invalid-free@36, leak@39, permission@39 x4, invalid-free@41 x2, leak@43 |
| 20 | memory/negative/heap_loop_swap_false_alarm.c | c23, c++20 | 11, 13 | lifetime@33, lifetime@34, invalid-free@38, invalid-free@39 x2, leak@41 |
| 33 | memory/negative/struct_array_loop_owner_member_reassign_false_alarm.c | c23, c++20 | 50, 50 | invalid-free@36 x2, leak@39, permission@39, permission@40, leak@41 |
| 48 | vlibc/negative/vlibc_alloc_loop_replace_false_alarm.c | c23 | 26 | invalid-free@37 x3, leak@40, permission@40 x2, invalid-free@42 x2, leak@44 |

## Step 2: the other programs of the list on b1 [R] (`S/b1/silicon/rest.{txt,log}`)

85 of 85 runs: each outcome and exact error list is its `expect:` lines (22 other `negative/` first, then the 24 positives).
No STOP.

## Step 3: section 5's pairs, a1 then b1 back to back [R] (`S/b1/silicon/pairs.{txt,log}`; `S/tools/box_pair_times.py -j 1`)

**111 of 111 within the rule** (`new <= 1.5 x base + 10 s`, no retry needed), every outcome ok on both sides.

| group | items | sum a1 | sum b1 | largest b1 |
|---|---|---|---|---|
| short programs (program, mode) | 92 | 944 s | 944 s | 52.1 s |
| long tier | 4 | 647 s | 656 s | 192.4 s (half its `timeout:` is 660 s) |
| changed self-test cases | 15 | 164 s | 185 s | 58.5 s |

Largest ratio 1.99 (`heap_array_loop_struct_part_maybe_null.c` c++20, 9.1 -> 18.1 s, limit 23.6); largest increase +33.0 s
(`owning_global_leaf_replace_member_false_alarm.c` c++20, 113.4 -> 146.4 s, limit 180.1; its c23 pair went 158.0 -> 149.8).
Load 7 to 19 (other sessions).

**`s11a_beside_array_part`** (8 changed lines, the null test on `v_t__4`), four pairs in all: a1/b1 = 37.6/58.5,
32.8/39.6, 44.1/66.3, 75.4/74.9 s (the load rose to 21 for the last two). Minima 32.8/39.6 (1.21x, +6.8 s): inside the rule.
The time moves with the load on both sides; [I] b1 is somewhat slower, not beyond the rule. The three extra pairs
(`S/b1/silicon/beside-*.txt`) are beyond the rule's own retries, run because you asked me to look.

## Step 4a: `internal/encoding.md` [R]

A paragraph "**The null test on the other root** (S11; record 0065 item 19b)" after the loop-place paragraph (four sites,
premise, own-root case, what is unchanged, the receiver limit, evidence), and one clause in the loop-place paragraph's
guard sentence. Part A's text is `S/c1/encoding.md` (byte-identical to the working file before my edit): Commit 1 carries
that. Not read by anyone else.

## Step 4b: programs a null test at the RECEIVER disjointness would change [R] (`S/b1/receiver-count.txt`; `S/edg-backend-b/receiver_count.py`, no verifier)

Over `S/b1/vpr` (6,674 programs = source files, modes merged; 2,008 heap units (`field tok`); 1,800 with a loop):

| | heap units | units without a heap call | tests / docs / long tier |
|---|---|---|---|
| **changed by a uniform null test (all forms)**: 122 | 95 | 27 | 117 / 2 / 3 |
| of which the residual form (an outcome could change): **9** | 9 | 0 | 9 / 0 / 0 |
| text only: 113 | 86 | 27 | 108 / 2 / 3 |

**Rule.** A conjunct `(A != B)` of two references that is an `&&` operand in the antecedent of a loop's `invariant ... ==>`
line, not already null-tested, not a user comparison; A's and B's roots differ (through `member`, `loc` and temporaries);
B's root O (the other side: the lowering writes `this != other`) is compared with `null` somewhere in the method and is
not a global's own address. Residual form: A a plain reference, B a member of O (`x != loc(member(p, k), 0)`). Text only:
member against member (`member_inv` proves it when `p` is null), member against a plain reference (`loc_nonnull`), two
plain references (with `y` null it is `x != null`, which the guard holds). The last is inferred from the axioms, not run.
**Over-counts:** "compared with null" does not mean "can be null at the loop's entry". By reading their contracts, **7 of
the 9** residual-form programs require `cerastes_owns(*p)`, so their `p` is never null and the test would change text
only; the 2 left are this session's own pin and control (`heap_loop_null_root_receiver_{false_alarm,nonnull}.c`). So no
program of the corpus older than this session is shown to get a different verdict. **Under-counts:** a disjointness that
stands only outside invariant lines; a loaded value as a receiver whose parent is null (none found in that form). The set
includes 20 of this session's new tests. The "~200+" in the state log is not this count.

## Other

- Tree against my 00:58Z snapshot: `memory.adoc` and `tests/memory/heap_array_loop_struct_member_ptr.c` (line 4, a
  comment) differ: your edits. Steps 2 and 3 ran on the edited test. `src/` and both frozen binaries are unchanged.
- **The box is free now** (03:16Z, `box.sh status`): `m4.6-s10-check` is gone, load 1.4, 235 GB; no lane of ours. The
  no-cap window ends at 05:00Z.
- No process of mine is running. A direct Silicon run of this worktree seen at 03:16Z (`timeout -k 10 600 ...`) is not
  mine.
