# edg-backend-c3 report 2: the re-read's blocking 1 closed (frozen/c1c), `__has_include` refused (question 642)

Outcome: **done.** `build/m4.6/s5/frozen/c1c/` exists (README: sha256, tree ids src a009001e, include 3f01eb41, scripts 881f1cff; built in the side
worktree `build/m4.6/s5/c1c-wt`, detached at `refs/tmp/m4.6-s5-c1b`, own `build/cmake`, `flock build/m4.6/build.lock`; 0 warnings; `format.sh --check` 133 files conform).
Patch against the c1b snapshot: **`build/m4.6/s5/fix-c1c.patch`** (117 lines, `src/backend/{encode.cpp,annotation_checks.cpp,pp_scan.cpp,pp_scan.h}`).
[R: from commands I ran on the freeze.]

## Read this first: main already holds an earlier draft of this fix
`git apply --check` of `fix-c1c.patch` on the main worktree's `src/backend/encode.cpp` **fails** (4 of 5 hunks): the main file already contains my *first* draft
of the fix (someone applied it while I worked: `DefaultArgScope(Encoder&, bool, const a_source_position*)`, `default_arg_call_`, the refusal at the call with
tag `unsupported_expression`). I dropped that draft's two behaviours because they changed what the test-mutator's six `lit_reject_defarg_*` pins expect
(c1b's tag per site and the default's own position; the pins say `string @ L8`, `unsupported_expression @ L8`, ...: with the draft the rejections run reported 6 MISMATCHes).
**What main needs is `build/m4.6/s5/fix-c1c-delta.patch`** (78 lines: draft -> final, `encode.cpp` only): `git apply --check` on the main worktree: **applies**
(not applied: you coordinate with edg-backend-c4). `fix-c1c.patch` as a whole applies to a tree at the c1b snapshot; on main only the `encode.cpp` hunks fail (`patch --dry-run -p1`: `annotation_checks.cpp`, `pp_scan.cpp`, `pp_scan.h` check clean), so the delta plus those three files' hunks is the whole fix on main. Tell me if you want one patch against main instead.

## The fix (one place, as you asked, and why not the node set)
- **Why not "collect the string nodes of every default tree and refuse at registration":** it needs a walker over the whole tree, folded constants included
  (`literal_node_of` descends `c->expr` of an address constant; `mentions_variable` does not), and a node kind the walker misses is the same hole a third time. [I]
- **What I did:** the flag `generated_default_arg` is read **once**, at the top of the call's argument handling (`from_default`, a `vector<bool>` filled before any
  operand is replaced), and a `DefaultArgScope` (depth counter) is held (1) by `expr()` itself for every node that has the flag, so *any* path that encodes a default's
  tree through `expr` refuses (the nested call of `= id("abc")`, `heap_call`, `application`, `predicate_use`, a struct argument ...), (2) around `call()`'s byte-range loop
  (`byte_argument`, which registers the literal and is the route that missed: it ran before the argument loop and replaced `ops[i]` by its inner operand, which has no flag),
  (3) around the main argument loop (as in c1b), now with `from_default[i]`, which also repairs the call-site report `report_at(a, ...)` that the byte route lost (re-read's should-fix 3).
- **Every `register_literal` caller** (one registration point; `register_literal` refuses at `default_arg_depth_ > 0`): `element_base`, `indirect_read`, `initializer`,
  `assignment_parts`, `return_statement`, `assign_target` (c1b), the call loop and `byte_argument`. All but the last two are reached only inside `expr()`'s recursion (scoped);
  the call loop and `byte_argument` are scoped explicitly. Reachable **before** a scope opens: none left. `register_ro_address` (C2, main's call loop) sits after the scope line,
  so it is inside it, but it registers an object, not a literal, and does not look at the depth [I, not probed].
- Tag and position are c1b's: the site's own tag (`string` for the byte-range `void *`, since `byte_argument` registers with `Diag::string`), at the default's position.

## `__has_include` and `__has_include_next` (question 642)
`pp_scan.cpp` reports them in `PpHazards::embeds` like `__has_embed`; `annotation_checks.cpp` refuses each written token of a program's own file at its line,
`unsupported_expression`, verify mode only: "`__has_include` (a condition on which files exist on the verifying machine, which a proof must not state: M8, record 0075 item 10 (h), question 642)".
System and library files are not scanned (own files only). A pasted form is not covered (listed; front-end hook later).
Probes (`build/m4.6/s5/edg-backend-c3/`): `h1.c` (`#if __has_include("x.bin")` and `#elif __has_include_next(...)`: two errors, lines 2 and 4), `h3.cpp` (the same in C++),
`h4.c` + `hdr_has.h` (in a quoted header: refused at `hdr_has.h` line 1), `h2.cpp` (`<stdlib.h>`, `<string>`: **verified**, system headers that use it stay accepted).

## Probes for the pins (sources in `build/m4.6/s5/edg-backend-c3/`; I wrote no test)
- `b1_memcmp1.cpp`: vlibc's `<string.h>` then `extern "C" int memcmp(const void *a, const void *b = "a", size_t n = 1);` called twice. **c1b: verified (one LIT_1); c1c: refused**
  at line 4 (the default), `cerastes-string`, the (g) text. `b1_memcmp_written.cpp` (an explicit `"a"` for the defaulted parameter) and `b1_memcmp_unused.cpp` (all arguments written) **verify** on both.
- `h1.c`, `h3.cpp`, `h4.c` (+ `hdr_has.h`): pins for `__has_include` / `__has_include_next` (the first has both); `h2.cpp`: the positive that system headers stay accepted.

## Proofs on frozen/c1c (-j 2; the tests are the main tree's current ones minus C2's `const_array_*` and four stale ones, copied into c1c-wt so the vlibc fixture path is under the binary's root)
- `cerastes --selftest`: 302 checks passed. VIR self-test: 4536 / 1228, 0 problems; the output tree is **identical to c1b's** (`diff -rq`: nothing) and to `base/selftest` for every old case (0 removed, 0 changed).
- `format.sh --check`: 133 files conform.
- **Regen** (1213 s, `edg-backend-c3/vpr-c1c`, expected 11610, written 11610, missing 0): vs `base/vpr`: **11350 in both, 11350 identical, 0 differences**; vs **my c1b regeneration (`edg-backend-c3/vpr`)**:
  **11602 in both, 11602 identical, 0 differences**; the 4 entries only in c1b's are `lit_equal3_consume_repeat(_wrong)` (deleted by the test-mutator since), the 8 only in c1c's are tests added since (`vprdiff-c1b-c1c.txt`).
  So no existing program changes; no program in the corpus has a default argument on a byte-range routine (the memcmp probe is mine).
- **rejections.py --base** (4411 runs, `rejections-c1c.txt`, no MISMATCH, no timeout): vs `base/rejections.txt`: **10 removed** (the five retired pins, both modes), **109 added**, **0 changed**;
  the six `lit_reject_defarg_*` pins match (`rejections-c1c.log`). **There is no pin yet for the byte-range default and for `__has_include`/`__has_include_next`** (the test-mutator writes them from the probes above).
- **rejtexts.py** (4411 runs, `rej-out-c1c`, after replacing the worktree's path prefix, which appears in the `program_file_read_as_system` texts): vs `base/rej-out`: 10 removed, 109 added, **22 changed = the same 11 tests x 2 modes as c1 and c1b (tag and line unchanged, text only)**;
  vs c1's `rej-out3`: 0 removed, **0 changed**, 21 added; vs c1b's `rej-out`: only the six default-argument pins' *source* changed (a `// <- here` marker the test-mutator added: the `error #` lines are identical).
- No existing test or doc example is refused by `__has_include`: the regen covers all of `tests/` and the doc examples (0 differences), `rejections.py` shows 0 changed.
- Check of the six tests the test-mutator rewrote after c1's regeneration (report 1): c1's binary on the **current** sources vs c1c: every difference is the cap, the group rows or their map rows (0 unexplained lines).

## Does record (g) need a word?
Yes, one sentence: (g) should say the refusal holds on **every route that encodes an argument**, "a byte-range routine's `void *` included" (the node is reached through `byte_argument`, which replaces the operand), and that it is keyed on the front end's flag read once per call. And (h) should name what is refused now: `#embed`, a written `__has_embed`, a written `__has_include` and `__has_include_next` (question 642), a pasted form being listed open (the re-read's blocking 2).
`internal/encoding.md` (mine): not yet updated for the `__has_include` and the byte-range route; I held it to avoid a second edit while the record's text is yours. Say so and I add both sentences to the "Amended after Audit C1" paragraph.

## State
Processes of mine: none running (`ps` checked). Left in place: `build/m4.6/s5/c1c-wt` (the side worktree; `git worktree remove` it when done), `edg-backend-c3/vpr` (lint-owner-c2 is reading it: not deleted). `frozen/c1b` is superseded by `frozen/c1c` for the byte-range case only.
