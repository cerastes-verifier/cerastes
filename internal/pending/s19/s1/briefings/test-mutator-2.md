# test-mutator-2, briefing 2 (the tests of Parts A and B)

Read `$S/briefings/common.md`; **record 0086** (`$W/internal/decisions/0086-repairs-at-calls.md`: items 1 to 9, "Tests"); `$W/tests/README.md` (the grammar); `$S/test-mutator-report-1.md` (table T-0, your predecessor's)
and `$S/test-mutator-state.md`. Role `test-mutator-2`, state `$S/test-mutator-2-state.md`, report `$S/test-mutator-2-report-1.md`. You own `tests/` (new files only), the doc examples and later the mutation lane.
**Drafts stay in `$S/tests-a/` and `$S/tests-b/`** until I say that the build is the one they are judged on: no `run_tests.py` before that. On the lane at most 3 jobs; the implementers go first.

1. **Part A** (`$S/tests-a/` holds six pairs): read them against the filed record, then add, each as a program that must verify and a twin with ONE wrong thing and its exact `expect:` line:
   - a parameter's range that may be empty lent beside a local's address, and a local array's range lent before a parameter's cell (`$S/t-a/p2/z_range_k_own.c`, `w_localrange_cell_own.c`, with the twins `z_wrong_*`, `w_wrong_*` there: item 3);
   - a pointer got on one of two paths, `g = get(); if (c) g = get(); give(g);` (`$S/t-a/p/loop_reassign.c`: item 4), with two twins: one result given twice; a borrowed pointer given away;
   - ten calls over one list rooted at a PARAMETER (`push(n, i)` in a function that holds the list: items 1 and 3 meet there and nothing measured it), beside the ten over a local;
   - a copy of a result (`c = g; give(c);`), and two atoms over one object of a parameter (`owns(p->a) && owns(p->b)`, lent whole);
   - a write after a callee kept a part of what was lent, for a named amount and for a capped one.
   Limits come from measured times on Part A's build. A program over 120 s alone is made smaller, or goes to `tests/long/` with a short twin in the default tier.
2. **Part B** (`$S/tests-b/`): plan §3, "Part B", test-mutator's sentence, and record items 6 to 9:
   - E7 (i): the pair (`g(a, 3)` and an argument that is an expression, `g(a + 1, 2)`);
   - item 7: the refusal for each argument (local array, pointer parameter, global array, pointer local), in a `check` and once in a `do … while (0)` invariant, with the tag and line; for each the way out, verifying; the same form in a loop invariant, verifying;
   - item 8: for each position (right of `||` and an arm of `?:`, in an invariant and in a `check`; the left of `||` in a contract, a `check` and an invariant; the `do … while (0)` invariant) a positive, the search loop `found || cerastes_forall(..)` among them, and twins: a false clause under the guard; a guard that does not hold; a quantifier that reads outside its range;
     an unframed read on the LEFT of `||` where the right side holds; the right side's own row failing where the left holds; a guard that reads memory (a pair); the forms that stay refused after the flips (`forall || forall`, `forall || atom`, `!forall || g`, a `?:` condition), where no existing pin holds them;
   - item 8's refusal in a `pure` function's `requires` (right of `||`, left, an arm);
   - item 9: a dangling pointer in the invariant of a `do … while (0)` (`lifetime`), and its right twin.
   The six flips of the plan: say for each whether its program would verify in every mode it lists once the position is open (then it moves to `tests/memory/` with a twin), or not (then it is deleted, and which of your tests holds the form). Change none of them yet.
3. Every test in C23 and C++20 where the form exists in both. Names flat, short, after the neighbours in `tests/memory/`. The header comment names record 0086 and the item in one line.
4. When the lane is idle: fetch what is left of table T-0 (`tm-t0-cost20`, `tm-t0-e2m`, `tm-t0-ctl`; the commands are in report 1) and complete its rows in `$S/test-mutator-2-report-1.md`; say of `l1.c` (C13; exit 1 in C++20 after 164 s) which error it is and whether the program is right.
Hand back when the drafts of both parts stand and pass the front end, with a table: file, what it pins, expected outcome, whether the base gives that outcome now.
