# 0087 — Loop owners (S21)

- **Status:** accepted (2026-12-29, S21 session 1), written before code (invariant 6), after the session's two measured
  tables (below) and the advisor's read (`internal/pending/s21/advisor-report-1.md`: no rule text lets a wrong program
  verify; eleven findings, all entered here).
  Owner decisions, from the planning of M4.8 and before it (`internal/questions.md`):
  - **1706 (d):** all four loop repairs were to be built; F3, F4 and F5 are this record's, F1 is record 0085's.
  - **2205** (planner, for review): E9 is built only if its table shows the wrong program reported in time and the
    prefix-only twin still verifying; otherwise it is M8's.
  - **2300, 2302, 2307** (session 1, for the owner's review; each fails closed): item 4 asks for an `owning` member and
    admits no second permission through `v`; E9 is not built.
  - **2308 and 2310 (a)** (the owner): what F3 and F4 might lose. The last audit of each found a loss outside that
    (session 2), so by the limits set with them both are M8's (**2312**, **2311**).
  - **2313** (session 2, for the owner's review; fails closed): F5 takes from F3 the places of its own owner, no more.
  - **2314 (a)** (the owner, 2026-12-30): the hole that F5's audit found, in `main` too, is closed here (item 7).
  - **2315 (a)** (the owner, 2026-12-30): a third read of item 7's repair, of its last change only.
  - **2207** (planner, for review): a loop after a callee kept a share says `permission` in the place of exit 3; right
    programs of that shape in `main` stay refused (1925 (a) stands).
- **Built:** item 5 whole (S21 session 1: E21, E4 and the joined rows; commits `6ae35522f3`, `f7648efa4f`, their lint
  `6c2ac6d9fa`, `288adb303d`); item 4 (F5) with item 2 as far as it needs it, and item 7 (session 2, one commit: F5
  without item 7 would let six more false claims through). **Not built,
  M8:** items 1 and 3 and the rest of item 2 (F3 and F4), each built several times in the two sessions: no audit found a
  wrong program that verifies, and each found right programs that verify today and that the build refused (the plan's §2
  stop). Their code, tests, texts and audited programs: `internal/pending/s21/f3/`, `f4/`.
- **Milestone:** M4, row S21 (plan `.claude/plans/m4-8-c-parity-close-out.md`, §5).
- **Amends:** 0056 item 6 ("The places test is broader than the rule"), item 7 (the order of the pre-reads) and item 8
  (the pin that cannot write its invariant), each only in a loop with a site of item 4; 0054 item 6 (loops over an
  owning address-taken local); 0075 item 9 (the group's rows at a loop). In every loop: 0040 item 5, 0045 item 12 and
  0054 item 4 (item 7: what a written atom itself reads).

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

1. **The test "may the loop write a site's pointer" stays as it is** (F3, first half; record 0056 item 6 stands; question
   2312: **M8**). A narrower test was built: a write by name counts only where the variable can hold a pointer of the
   site's path; every pointer of the path counts, and an assigned root local too. It takes nothing from the pin
   `chain_cell_write`, and the last audit found what it costs (`internal/pending/s21/f3/auditor-report-12-f3b.md`, B10):
   where today's test says "not written" and the new one "written", the block below loses the values that the loop kept.
   Twelve right programs that verify today got a false `leak` or `check`, the shortest a loop that ends with
   `w = v; v = NULL; break;`. It also gave a user's site entry ghosts where today has none, and an exit 3.
2. **Places under a live guard: only for the owner that a written site reads through** (from F3, second half; for item 4
   alone; the rest is **M8's**, question 2312). A place frames a read. It gives no permission: the site's carrier holds that.
   - In a loop with a user's block site on `v->data` (item 4), the cells of `*v` are places for that site, for the loop's
     invariants and for its measure. No other loop gets such a place, so every other loop keeps today's lowering. And no
     loop with such a site is accepted today, so no program that verifies today can be lost.
   - Where the loop may write `v` by today's test, the places stand under `v`'s guard on the **current** state. They have
     no entry ghosts (`epb_`, `eob_`) and **no value clause** (`vsb_`): the block at the end of an iteration need not be
     the block of the entry, so an entry value says nothing about it. Where it may not, `v`'s site has its entry ghosts as
     today.
   - **The live guard is a pair of ghosts that the loop carries,** a pointer and a Bool. They are assigned from the
     site's current pointer and guard at the entry, and again after the site's rows at the back edge; the places name
     them. The invariant has two conjuncts, `lob == (guard && p != null)` and `lob ==> p == lpb`. Both are ordinary
     conjuncts: Silicon proves them at the entry and at the end of the body. A ghost that disagreed with the state would
     fail there, as an internal check; it is never assumed.
   - **The ways out of the body.** `continue` lands inside the body, before the step and every back-edge row, so it
     passes the site's rows and the assignment. `break`, `goto` out of the loop, `return`, and the exit of a `do` loop
     or of a loop that is tested at the top of its body leave with the ghosts of the head. After the loop only case
     splits read them; in a loop with a site of item 4 they stand, after **every** such exit, under the permission of the
     cells they read, whichever ghosts `v` has.
   - **The order.** `v->data` is read after the rows of `v`'s own site, at the entry and at the back edge, as record 0056
     items 6 and 7 order the pre-reads: a failing program fails at a mapped row first. The user's site is known to wait by
     its **variable** (the owner that it reads through), not by comparing two lowered expressions.
   - *Why the rest is not built.* For the chain of owning members (`a.b->x`, the pins `chain_null_owner` and
     `chain_cell_write`) five builds in S21's two sessions chose, from the loop's text, which closures the loop takes in.
     Each audit found another class of right programs that verify today and that the build refused; no audit found a wrong
     program that verifies. The choice is a guess at what today's lowering would have proved. The direction for M8 is a
     construction that cannot lose (`internal/notes/m8.md`, "From S21").
3. **What a fill flag starts with stays as it is** (F4; record 0055 item 7's heuristic and 0054 item 3 stand; question
   2311: **M8**). A site's fill flag starts true when the loop stores **any** value of the pointee's type, so the pin
   `struct_copy_int` keeps its false `uninitialized`. The flag is one constant, chosen before the loop from the loop's
   text: `true` asks each iteration that ends to leave a value in the block, `false` gives up the knowledge that a
   non-null block has one. Three rules were built; no audit found a wrong program that verifies, and each found right
   programs that verify today and that the rule refused (`internal/pending/s21/f4/README.md`):
   - a store counts only through a pointer value: a filled block moved in from another structure was lost;
   - the flag starts false where every block of the pointer type that the loop gets comes without a value: a site that
     the loop only empties, or empties again before the iteration ends, was lost;
   - the flag starts false where the loop's own list of statements ends every iteration that gets that far with a new,
     unwritten block from `malloc` in this site. For `while` and `for` the argument holds, and a comparison over 420
     random loops found no loss but the one that the owner's 2310 (a) allows: today's row at the end of an iteration
     fails as soon as one iteration gets past the store. A `do` loop leaves **before** that row, and six right ones were
     lost. By 2310 (a) the item ends here. **The next version** is the third with "only `while` and `for`" (one
     condition in `ends_unfilled`; by reading, not built).
4. **A written block site on an address-taken owner's field** (F5; amends 0054 item 6 and 0056 item 8; question
   2313).
   - `owns_block(v->data)` in a loop invariant is admitted where `v` is an `owning` pointer local of the function (not
     the copy of a parameter) whose address is taken, and `data` is an `owning` member of `v`'s own pointee. The checker
     matches that one shape, `Deref(MemberAddr(Local v))`, and not a number of loads, which a nested member would pass
     too. `(*v).data` is the same tree and is admitted with it.
   - Refused as before, each with its diagnostic: a member that is not `owning` (question 2300), a local that is not
     `owning`, an `owning` parameter, a nested member (`v->a.data`), a longer path (`v->next->data`), `owns_block(v)`
     itself. The spelling through an alias (`(*pv)->data`) stays a `permission` error: the loop does not hold it.
   - The written block site stands alone: `owns(*v)` and `owns(v->data)` in an invariant stay refused for such a `v`
     (question 2307). The front end adds `owns_block(v->data)` to them by itself, so the checker looks for any other
     permission through `v` beside the site.
   - `v` keeps the synthetic site of record 0054 item 6 beside the user's. It resolves **before** the user's sites, so
     that `v`'s cells are places (item 2) when the user's site reads `v->data` from them. The order changes only in a
     loop with a user's site of this shape, which is refused today.
   - **A member whose pointee has an `owning` member of its own** (`struct leaf *data` with `leaf.x` `owning`) stays
     refused, with a text that says so: the front end adds an atom for `v->data->x` to the user's, and the checker cannot
     tell it from one that the user wrote.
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

7. **What a written atom reads must be there where it is read** (question 2314; **unsound before**, on the base
   `6a648313a2` too; since when is not known; amends 0040 item 5, 0045 item 12 and 0054 item 4).
   - A written atom of a loop invariant (`owns`, `reads`, `live`, `owns_block`) has a pointer and guards, and they may
     read memory: `a[0] == 0 || owns_block(q)`, `owns_block((*pv)->data)`. The lowering reads them over the places that it
     knows at that moment. A read of a cell that is none of them gave the default, `null` or 0; the atom was then off, or
     named nothing, and asked for nothing. The user's clause itself is lowered later, over all of the loop's places, so its
     own rows passed: a false claim about ownership was `verified`.
   - **Now such a read is the user's error,** category `permission`, at the clause, asserted at the loop's entry and at the
     end of an iteration. A default is never read in silence.
   - **The atom's reads see what the loop holds before it:** its places, and the ranges, arrays and heap arrays that it
     takes from the function as well (no range can be written in an invariant), so that `a[0] == 0 || owns_block(q)` over
     a range that the function holds means what it says. What a **later** written atom gives stays unseen: an atom must
     stand behind the one whose cells it reads, and `owns`, `reads` and `live` atoms are read before every block site,
     wherever they stand. A block site gives its cells to later atoms only where its structure has an `owning` member, as
     before.
   - **An owner's own site first.** Where a user's atom reads through an owner that the loop carries by itself (an
     address-taken local, a global, an owning leaf of a structure), by the owner's name or through a pointer that may hold
     its address (`(*pw)->peek`: every address-taken or global owner of that pointer type), the owner's own site moves in front of the first such
     block site, but only where the atom would otherwise get a row; its ghosts and splits, and those of every later
     user's site, then wait for the owner's rows, as in item 4 (every one: a later site may read the cells of one that
     waits; question 2315).
   - **Which loops get a row:** exactly those with a user's atom whose own read has, over what was known at that moment,
     another framing term than over all of the loop's places. The row says that this framing term holds, under the clauses
     before it and the atom's earlier guards. It speaks of the read, never of the atom's kind or amount. A loop
     without a user's atom that reads memory keeps its Viper; one with such an atom may get other text without a row (the
     read now sees a range, or an owner's site moved). In the corpus one test and its two wrong twins change
     (`written_atom_member*`, a row more each), and no test that verified had a dropped atom.
   - **What is lost** (fails closed; within the owner's answer to 2314): a right program whose claim is true, but reads a
     cell that a later written atom gives; and an `owns`, `reads` or `live` atom that reads a cell of an owner or of an
     `owns_block`, **also of one written before it**. It verified because the claim was not looked at. The way out is to
     write the other atom first, or `owns_block` in place of `owns`; for `live` there is one only where a plain local, whose
     address is not taken, holds the block (the loop takes it by itself: leave its `owns_block` out). To keep them, the clauses of these atoms would have to stand behind the
     block sites' (M8). Pinned, one with `live`.
   - The encoder's own atoms (closures, synthetic sites) keep their text: their order is record 0056 item 7's.
   - *Why it is sound:* the rows are assertions, and what the atom reads is either held or reported. Nothing is assumed, and
     no row is taken away. What a user can lose is a program whose claim was never checked.

## Why it is sound

- Item 2 chooses which reads are framed, in the loops of item 4 only. A place does not give a permission: the site's
  carrier holds it, as a conjunct that Silicon proves at the entry and at every back edge. A site whose guard is wrongly
  off reads null, is not carried, and its token fails the leak row, if the function holds the block. Where it does not, or
  another site carries it, no row would fail: that is what item 7 is for.
- Item 4 admits a clause that is asserted at the entry and at the back edge like every written site. What it must not
  do is own one block twice or lose one: the pair rows and the leak row are the ones of record 0054 item 4, unchanged.
- Item 5 adds assertions and subtracts a share that the group already holds: the sum over the block is what the function
  held before. The joined rows are assertions too: they can only report earlier what the invariant would refuse.
- No row of a `free`, of the leak check or of a pair is removed or weakened by this record. What gets weaker, and what
  stays behind it: under item 4 a flag's back-edge row asks for less, together with the invariant that it checks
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

- Items 2 and 4: exactly the assignment of `lob_`/`lpb_` at the entry, the one after the site's back-edge rows, and the two
  conjuncts, after the precedent of `abp_` (record 0064 item 15); an assignment anywhere else, one of the two missing,
  or a place over a ghost without its conjuncts is a finding.
- Item 5: the group's whole run before a `while` and at the end of its body (`ro_body`, `lint_literals`), at both
  places or at neither; the subtracted snapshot of a heap place, and the plain one refused where the function carries
  a group; one joined row a field, at both places or at neither, over exactly the rows of the run.
- Item 7: the row stands at the loop's entry and at the end of its body, alike, as an `assert` of category `permission`,
  with the text of its kind of atom. A row that is dropped or weakened alike at **both** places passes the lint, and no
  rule of the text finds the hole itself (the read's default is inlined, and right programs have it too): the must-fail
  tests are what finds both. A leak row may exempt a carried token by a name whose `offset_of(P) == 0` an invariant
  states, only where the same guard carries that token.

## Not built

- F3 and F4 (items 1 to 3): **M8**; the pins `chain_null_owner`, `chain_cell_write` and `struct_copy_int` stay.
- F2 and F6 to F12 of the triage keep their pins (`internal/notes/m8.md`).
- A closure for a borrowed structure in a loop without a written invariant (0056 item 8, last bullet).
- A closure across a middle owner that the loop replaces by a **non-null** pointer (0055 item 7): the right program
  stays refused, as today.
- A read after a loop of a block that `s = make();` gave: `uninitialized`, as today.
- An `owning` local whose address is taken and that the loop frees and sets to null by name, and a structure that the
  loop replaces by a call's result: no closure is carried (0055 item 7), so the free of its field is reported, as today.
- The values that a loop loses when it copies a structure by name (`c = d;` loses every member of a type that `c` has):
  record 0085's subject. The loop states them in its invariant (`a.b != NULL`).

## Tests and documentation

- **Items 1 and 2 without item 4:** none is committed; F3's 86 are in `internal/pending/s21/f3/f3b-src-tests.patch`.
- **Item 3:** none is committed; the third version's 13 are in `f4d-src-tests.patch`.
- **Item 4:** the written invariant with a double free, a leak of the field, a leak through `*pv = ..` and a stale
  read; the user's site held **across** a back edge; `v` freed before the loop, a mapped row; each refusal with its
  text; a `goto` and a `do` loop's exit after `free(v)`; two such owners; a structure with a plain member of `v`'s own type
  beside `data`; a second owning member that the invariant does not name (`owning_field_loop_taken*`). The nested loop
  and the second member are in the long tier, with a short twin beside each.
- **Item 7:** `loop_atom_read_*`: a claim behind a guard, or at a pointer, that reads a range, a global, a structure's
  leaf, an address-taken owner by name and through a pointer, another atom's block; true and false, in `while`, `do` and
  nested loops, false at the entry and only at the end of an iteration; the lost programs as `_false_alarm`, each with
  its way out where there is one.
- **Item 5:** the `heldgroup_loop_*`, `const_arr_loop_*` and `const_stat_scalar_loop_*` tests; a right program that
  has a literal's three rows.
- **Item 6:** a pair for one shape that is reported today.
- Every wrong twin runs in C23 and in C++20, but for the four `loop_atom_read_dangling_*.c`: C++ reports the loop at its
  first annotation, so they are C only, and two of them have a `.cpp` twin.
- The pins of F3, F4 and F5 keep their `expect:` lines.
- **Pinned as right programs that stay refused** (`internal/notes/m8.md`): a middle owner replaced by a non-null
  pointer.
- `doc/modules/ROOT/pages/memory.adoc`: what a loop keeps of an owner, and the loop after a keep.
