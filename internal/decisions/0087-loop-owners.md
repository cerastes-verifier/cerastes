# 0087 — Loop owners (S21)

- **Status:** accepted (2026-12-29, S21 session 1), written before code (invariant 6), after the session's two measured
  tables (below) and the advisor's read (`internal/pending/s21/advisor-report-1.md`: no rule text lets a wrong program
  verify; eleven findings, all entered here).
  Owner decisions, from the planning of M4.8 and before it (`internal/questions.md`):
  - **1706 (d):** all four loop repairs are built; F3, F4 and F5 are this record's, F1 is record 0085's.
  - **2205** (planner, for review): E9 is built only if its table shows the wrong program reported in time and the
    prefix-only twin still verifying; otherwise it is M8's.
  - **2300 to 2303** (this session, for the owner's review; each fails closed): item 4 asks for an `owning` member;
    item 3 is not the plan's text; E9 is not built; item 1 also counts a root local.
  - **2207** (planner, for review): a loop after a callee kept a share says `permission` in the place of exit 3; right
    programs of that shape in `main` stay refused (1925 (a) stands).
- **Built so far** (S21 session 1): item 5 whole (E21, E4 and the joined rows; commits `6ae35522f3`, `f7648efa4f`, their
  lint `6c2ac6d9fa`, `288adb303d`). **Not built:** items 1 and 2 (F3), item 3 (F4), item 4 (F5). F3 and F4 were built and
  audited several times: no wrong program verified, and each time right programs that verified before were refused (the
  plan's §2 stop). Their code, tests and reports are in `internal/pending/s21/f3/`, `f4/` and `part3/`; the texts of items 1
  to 4 below are the ones from before the code; the patches of documents there hold what the audits made of them, and
  `part3/record-0087-with-2307.md` item 4 with the limit of question 2307. The
  owner's 2308 allows F3 to refuse a right loop that uses the inner member only in code that never runs; his 2310 (a) allows one more
  version of F4, which may lose a right loop in which no iteration gets past the store of the unwritten block.
- **Milestone:** M4, row S21 (plan `.claude/plans/m4-8-c-parity-close-out.md`, §5).
- **Amends:** 0056 item 2 (what a fill flag starts with), item 6 ("The places test is broader than the rule") and item
  8 (the pin that cannot write its invariant) and item 7 (the order of the pre-reads); 0054 item 3 (what a loop's flag
  snapshot starts with) and item 6 (loops over an owning address-taken local); 0055 item 7 (the flag heuristic for a
  structure copy); 0075 item 9 (the group's rows at a loop).

## Context

**Four pinned false alarms** (right programs, refused today; the pins are in `tests/memory/negative/`, the first in
`tests/long/memory/negative/`):

| Entry | Pin (`owning_field_loop_…_false_alarm.c`) | Cause |
|---|---|---|
| F3 | `chain_cell_write` | `site_pointer_written` counts a write by name to **any** address-taken local, here an `int z` |
| F3 | `chain_null_owner` | where the loop may write a site's pointer, the site's cells are places of nothing: the deeper site `a.b->x` has no framed pointer |
| F4 | `struct_copy_int` | `stores_type` looks at the type of the stored value and not at the address, so a copy into a named structure counts as "the loop initializes its heap objects" |
| F5 | `owner_replaced_alias` | the written invariant that the loop needs is refused for an address-taken owner (`src/vir/check.cpp`, the root of an invariant's atom) |

**Three internal errors** (exit 3, "cerastes bug"):

| Entry | Program | Cause |
|---|---|---|
| E4 | a pointer local into a string literal, read in a loop of a program with a heap call | the literal's share is demanded twice: by its group and by the pointer's heap place |
| E21 | any loop that touches memory, after a callee kept a share of a `const` array, a `const` object or a literal | the group's invariant demands the full share as an `internal` row |
| E9 | a loop that fills a `must_init` range while its invariant applies a function over the part not yet filled | the failed flag clause is assumed, and Silicon goes on until the time limit |

## Decision

1. **A write by name counts only for the pointers it can change** (F3, first half; amends 0056 item 6; **not built yet**).
   - The loop **may write a site's pointer** when it stores through a pointer, or passes to a callee that owns it, a
     cell of the type of a pointer loaded on the site's path (`LoopWrites::fields`, as today); or writes by name an
     address-taken variable whose type, or a leaf or element type of it, is the type of such a pointer; or writes a
     global on the path (as today). **Every** pointer loaded on the path counts, not only the last one: with the site
     `v->b`, a loop that sets `v = NULL` moves the site too.
   - The variable's leaves count because a whole structure or an array can be written by name (`s = t;`, `a[i] = p;`).
   - A root local whose address is not taken counts when the loop assigns it (question 2303). Today's test misses it,
     and `v = NULL` under a site `v->b` is a false `invalid-free`; it now has live places (item 2).
   - The second reader of the test, the base ghost of an array part of the block (`apg_moves`, record 0064 item 15),
     keeps the broad test: it is not this record's subject.
2. **Where the pointer may be written, the block's cells are places under the site's live guard** (F3, second half; **not built yet**).
   - The cells are places for the sites after it, for the loop's invariants and for its measure. A place frames a read:
     it stands under the site's guard on the **current** state, and the site's carrier holds the permission.
   - They have no entry ghosts (`epb_`, `eob_`) and **no value clause** (`vsb_`): the block at the end of an iteration
     need not be the block of the entry, so an entry value says nothing about it.
   - **The live guard is a pair of ghosts that the loop carries,** a pointer and a Bool for each such site. They are
     assigned from the site's current pointer and guard at the entry, and again after the site's rows at the back edge;
     the places name them. The invariant has two conjuncts, `lob == (guard && p != null)` and `lob ==> p == lpb`. Both
     are ordinary conjuncts: Silicon proves them at the entry and at the end of the body. A ghost that disagreed with
     the state would fail there, as an internal check; it is never assumed. Written over the live expression instead,
     the guards nest, and a chain of three sites has 2.3 times the Viper (T-O).
   - **The ways out of the body.** `continue` lands inside the body, before the step and every back-edge row, so it
     passes the site's rows and the assignment. `break`, `goto` out of the loop, `return`, and the exit of a `do` loop
     or of a loop that is tested at the top of its body leave with the ghosts of the head. After the loop only case
     splits read them; after **every** such exit the splits stand under the permission of the cells they read, not
     only in a loop with a `break`.
   - **The order.** A pointer that a later site reads from such a cell is read after this site's rows, at the entry and
     at the back edge, as record 0056 items 6 and 7 order the pre-reads: a failing program fails at a mapped row first.
     This holds for **every** later site that reads through a site with places, a user's site too, not only for a
     closure. What decides is that the site has places, not that it has entry ghosts.
3. **What a fill flag starts with** (F4; amends 0055 item 7's heuristic and 0054 item 3; **not built: the text below refuses
   right programs that verify today**, `internal/pending/s21/f4/README.md`).
   - Today a site's fill flag starts true when the loop stores **any** value of the pointee's type. Now such a store
     counts alone only if its address goes **through a pointer value**. A store whose address is a chain of members and
     elements over a named object is never a store into the site's heap block: a named object is not allocated by
     `malloc`.
   - A store by name still counts in a loop that also calls a function that can give the site's block a value
     (question 2301): one that gives a block of the site's pointer type whose cells have values (`t = make(); s = t;`),
     or one that owns a cell of the pointee's type through a pointer parameter (`s.data = malloc(..); fill(s.data);`).
     Without the second a program that verifies today would be `uninitialized` at its next read (measured).
   - The other reasons of record 0056 items 2 and 4 are unchanged. "Starts with" is the snapshot's value where the site
     is null or not held at the entry; elsewhere it is the cell's own flag. A flag that starts false today never starts
     true: the change only asks less of a loop, and what it can lose is the proof of a later read.
   - **Not taken:** the plan's wider text, "or calls a function that gives a block of that type". Measured, it turns a
     flag from false to true: a loop that takes a block from `make()`, frees it, stores a `malloc`ed one and never reads
     it verifies today and would be refused; and `calloc` is such a function, which changes three programs that must
     not change.
4. **A written block site on an address-taken owner's field** (F5; amends 0054 item 6 and 0056 item 8; **not built yet**).
   - `owns_block(v->data)` in a loop invariant is admitted where `v` is an `owning` pointer local of the function (not
     the copy of a parameter) whose address is taken, and `data` is an `owning` member of `v`'s own pointee. The checker
     matches that one shape, `Deref(MemberAddr(Local v))`, and not a number of loads, which a nested member would pass
     too. `(*v).data` is the same tree and is admitted with it.
   - Refused as before, each with its diagnostic: a member that is not `owning` (question 2300), a local that is not
     `owning`, an `owning` parameter, a nested member (`v->a.data`), a longer path (`v->next->data`), `owns_block(v)`
     itself. The spelling through an alias (`(*pv)->data`) stays a `permission` error: the loop does not hold it.
   - `v` keeps the synthetic site of record 0054 item 6 beside the user's. It resolves **before** the user's sites, so
     that `v`'s cells are places (item 2) when the user's site reads `v->data` from them. The order changes only in a
     loop with a user's site of this shape, which is refused today.
   - The user's site takes the place of `v`'s automatic closure, for every owning member of the pointee, as it does for
     an owner whose address is not taken.
   - `v`'s site gets no fill flag when a user's site is written through it, as a plain owner's carrier has none: the
     loop may replace a `calloc`ed block by a `malloc`ed one.
   - The pair rows keep one block from being owned by both sites, and the `forperm` row of the back edge reports a
     block dropped through `*pv = ..`.
5. **The group's share at a loop** (E4 and E21; amends 0075 item 9).
   - **Once** (E4; the owner's 2304 allowed the new text of four old self-test cases). The snapshot of a heap place (record 0047 item 10) is its permission less the share of every carried group that the cell lies in,
     as a parameter's place already has it. Each term stands under the test that the cell is one of that group's, so a
     cell of a `malloc`ed block keeps its whole amount. Cells of locals and of globals are apart from every group and
     keep their text. The two limits that record 0075 item 9 lists (a place through a loaded pointer of a parameter,
     or through a global pointer) stand; and a loop that writes through a local that may hold a parameter or point into
     a `const` array still ends as exit 3 in a program with a heap call, beside its `permission` error (Audit I, h57).
   - **As the user's error** (E21). In a loop that carries the groups, in a function where a callee **may have kept a
     share**, the rows that the group's invariant needs are asserted before the loop, at the `while`, and at the end of
     its body, at the closing brace; category `permission`, with a text that names the loop and the keep. For a `const`
     object they are the group's rows and its liveness row; for a literal its two permission rows and its liveness row.
     The liveness row is the invariant's own permission, `acc(lvloc(B).lv, share)`, and not the comparison of amounts
     that a call and a `return` use: after a failed comparison Silicon goes on, and in a function with two groups the
     invariant then fails too, as an internal check (Audit I). The invariant itself is unchanged and stays the backstop.
   - **The joined rows** (Audit I's re-read). Each of these rows is asserted alone, and the invariant asks for all groups
     together: where two literals may be one object, the rows can hold and the invariant fail, as an internal check. So
     for each field that two or more rows of the run ask for, a literal's among them, one more row of category
     `permission` asserts all of them together, after the groups' rows, at both places. Its text names the objects and
     says "together"; it claims no aliasing. The first form, each group's row with all earlier ones, was right too, but
     its cost grew with the square of the number of groups (twelve literals: 1.5 to 2.2 times the time); one row a field is
     within the noise. A program can get two or three `permission` lines for one loop, where its paths fail at different
     rows. At a `return` nothing is joined: after a kept `live` share, two equal literals are exit 3 there (Audit I, e55).
   - **"May have kept a share"** is a test of its own; the count of keeping calls that record 0081 uses is not
     touched. It holds for a call, in the body, in a ghost statement, an invariant or a measure or through a function
     pointer, of a function whose `requires` has a `reads`, `reads_range` or `live` atom without an unguarded partner
     in the `ensures`, or an `owns` atom that comes back as a read. An `owns` or a block that does not come back is no
     keep: the holder has half a share and no token, so the call's own row fails first. A predicate cannot take a
     share: one over a `const` object is refused where it is declared (record 0069).
   - What stays refused although right: a loop in `main` after such a call (2207; the Memory page says so).
6. **E9 is not built** (question 2302). Answer 2205 builds the ending row if its table shows the wrong program reported
   in time and the prefix-only twin verifying. The table has two shapes that time out (T-G). One is reported with the
   row, after 166 s of the 300 in C23, and its own twin was not run; the other is not reported in 600 s, because Silicon
   goes on past the failed row into the loop's later invariants. So the entry is not cured by the row. Both programs
   stay a time-out (exit 3), never a wrong `verified`, and go to M8 with the edit that was measured. Five other shapes
   are reported today; one of them gets a test pair.

## Why it is sound

- Items 1 and 2 choose which reads are framed. A place does not give a permission: the site's carrier holds it, as a
  conjunct that Silicon proves at the entry and at every back edge. A site whose guard is wrongly off reads null, is not
  carried, and its token fails the leak row. A test in item 1 that is too narrow gives a cell a value clause that some
  iteration breaks: that clause has a mapped row, so the program is refused.
- Item 3 chooses the first value of a ghost that guards a checked invariant (`known && wef ==> flag`). A true value asks
  more of the loop, a false one gives less after it. Neither lets a read of a cell without a value pass.
- Item 4 admits a clause that is asserted at the entry and at the back edge like every written site. What it must not
  do is own one block twice or lose one: the pair rows and the leak row are the ones of record 0054 item 4, unchanged.
- Item 5 adds assertions and subtracts a share that the group already holds: the sum over the block is what the function
  held before. The joined rows are assertions too: they can only report earlier what the invariant would refuse.
- No row of a `free`, of the leak check or of a pair is removed or weakened by this record. What gets weaker, and what
  stays behind it: under items 3 and 4 a flag's back-edge row asks for less, together with the invariant that it checks
  in advance, and a read still needs its own flag; under item 5 the row of a heap place asks for its amount less the
  share that the group's own invariant still demands.

## Tables

- **T-G** (E4 and E21 on a prototype of item 5; E9 by hand-edited Viper; seconds in C23):

  | Program | Base | With the rule |
  |---|---|---|
  | E4: a pointer into a literal, read in a loop; the same into a `const` array | exit 3 | verified |
  | E4: a literal and a `malloc`ed cell in one loop, the cell written | exit 3 | verified |
  | E4: a write through the pointer into the literal, or into the `const` array | exit 3 | `permission` (into the array, with exit 3 beside it, where the pointer may hold a parameter: h57) |
  | E21: a loop after a keep, over the array, over another array, over the literal, with the keep in the body, after a keep of a `const int`, in a function that is not `main` | exit 3 | `permission` |
  | the same loops without the keep, or with the keep after the loop | verified where run (four programs) | verified |
  | E9, a quantifier over the filled part and an application over the whole range | none in 600 | `uninitialized`'s row fails; 166 in all |
  | E9, the application over the filled part, and under two guards over the whole range | none in 600 | none in 600 |

  Over all 19,893 regenerated files, 12 tests differ in both modes: one by E4
  (`main_args_loop_literal_free_heap.c`), eleven by E21 (rows added, none changed). All 24 runs keep their outcomes.
- **T-O** (F3, F4, F5; a prototype of the lowering on the base, one run each on a shared machine; seconds in C23):

  | Program | Base | With the rule |
  |---|---|---|
  | `chain_cell_write` pin (item 1) | 10 errors | verified, 45 |
  | `chain_null_owner` pin (item 2) | 4 errors | verified, 23 |
  | `v = NULL` under a site `v->b` (items 1, 2) | `invalid-free` | verified, 27 |
  | `struct_copy_int` pin (item 3) | `uninitialized` | verified, 17 |
  | `s = make();` replaced by a `malloc`ed block, never read | verified | verified, 18 (the wide text: `uninitialized`) |
  | `owner_replaced_alias` with the written invariant (item 4) | refused | verified, 82 |
  | the same, `v->data` set before the loop | refused | verified, 123 |
  | `owner_replaced_alias` pin, no invariant | 5 errors | the same 5 |
  | a chain of three sites, every guard live, over the expression | – | 438 KB of Viper |
  | the same with the ghosts (the base: 190 KB) | – | 190 KB of Viper |

  The wrong twins all fail at a mapped row, none as an internal error: a block freed twice, freed and read, leaked
  across the back edge or through `*pv = ..`, a stale value read through a live place. They ran in C23 only.
  Over 1,735 regenerated files (973 sources that name an `owning` place in a loop) only the three pins of F3 and F4
  differ. That was before the second half of 2301's route, which keeps more flags at today's value; the build repeats
  it.

## The lint

- Item 2: exactly the assignment of `lob_`/`lpb_` at the entry, the one after the site's back-edge rows, and the two
  conjuncts, after the precedent of `abp_` (record 0064 item 15); an assignment anywhere else, one of the two missing,
  or a place over a ghost without its conjuncts is a finding.
- Item 5: the group's whole run before a `while` and at the end of its body (`ro_body`, `lint_literals`), at both
  places or at neither; the subtracted snapshot of a heap place, and the plain one refused where the function carries
  a group; one joined row a field, at both places or at neither, over exactly the rows of the run.
- `wea_snapshots`: a flag that starts false.

## Not built

- F2 and F6 to F12 of the triage keep their pins (`internal/notes/m8.md`).
- A closure for a borrowed structure in a loop without a written invariant (0056 item 8, last bullet).
- A closure across a middle owner that the loop replaces by a **non-null** pointer (0055 item 7): the right program
  stays refused, as today.
- A read after a loop of a block that `s = make();` gave: `uninitialized`, as today.

## Tests and documentation

- **Item 1:** a verifying program for each route of "may write": a store through a pointer, a variable of the pointer's
  type by name, a structure or an array with such a leaf by name, the root local, a pointer of the path that is not the
  last; `owning_field_loop_chain_cell_write` with a double free, a read after the free and a leak.
- **Item 2:** `owning_field_loop_chain_null_owner` and its kin (a stale value read through a live place, a leaf freed
  twice, a leaf leaked), and a right program with a leak or double-free twin for each of `continue`, `break`,
  `return`, `goto` and a `do` loop.
- **Item 3:** `owning_field_loop_struct_copy_int` with a read of the block; a block filled by a callee; a block given by
  one; a pair for 2301's route, in which the loop also stores a `malloc`ed block and fails at the back edge.
- **Item 4:** the written invariant with a double free, a leak of the field, a leak through `*pv = ..` and a stale
  read; the user's site held **across** a back edge; `v` freed before the loop, a mapped row; each refusal with its
  text. The programs take 82 to 141 s: the long tier, with a short twin beside it.
- **Item 5:** the `heldgroup_loop_*`, `const_arr_loop_*` and `const_stat_scalar_loop_*` tests; a right program that
  has a literal's three rows.
- **Item 6:** a pair for one shape that is reported today.
- Every wrong twin runs in C23 and in C++20.
- The three pins of F3 and F4 move to verified tests if their programs verify in every mode they list (the plan's
  flips). F5's pin keeps its `expect:` lines, since it has no invariant.
- **Pinned as right programs that stay refused** (`internal/notes/m8.md`): a middle owner replaced by a non-null
  pointer; a read after `s = make();` (a pin that waits with F4, not committed).
- `doc/modules/ROOT/pages/memory.adoc`: what a loop keeps of an owner, and the loop after a keep.
