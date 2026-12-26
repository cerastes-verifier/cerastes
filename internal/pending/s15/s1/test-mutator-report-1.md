# test-mutator, report 1 (S15 session 1): drafts of Parts L and C, table T-L

**Outcome.** The drafts stand under `S/test-mutator/{L,C}/` (nothing in `tests/`, `doc/` or `scripts/`): Part L 18 positives, 47 negatives,
1 doc example with its twin; Part C 12 positives, 31 negatives, 2 doc examples; `S/table-t-l.md`. They follow the filed record 0078.
The header check passes on a mirrored tree (112 of 112) [R]; every `native-ok` draft compiles with clang-21 and g++-16 [R].
No build with Part L was used: what base can show was probed on a copy of the Step 0 binary; the rest is **not run**. No counsel call.

## 1. Decisions needed (orchestrator)

1. **Two pins flip at Part L that no list names** [I, from record item 2 and the base's texts [R]]:
   `fnptr_cell_reject_const_param_address.c` (L19 a `const` function-pointer PARAMETER, L23 a local) and
   `fnptr_cell_reject_pointer_to_const_cell.c` (L23 a local). Both refusals are "a `const` function pointer whose address is taken"
   (encode.cpp 42432 and 48165) [R]; item 2 freezes such a local and parameter copy. The plan's §2 row G1 also names "a parameter whose
   address is taken", against item 2's "the copy of a `const` parameter". Owner question (T-F), or item 2 narrows to keep them refused.
2. **Record item 9 is wrong about `not_invalidating`** [R]: a `not_invalidating` parameter that points to `const` is accepted today on
   purpose (encode.cpp 7798-7801, question 203); only `owning`, `must_init`, `ref_to_uninit` are refused. I dropped that pin
   (probe: `void f(const int *p CERASTES_NOT_INVALIDATING) { (void)p; }` is not rejected; it reports `lifetime`).
3. **`(char *)"abc"` in C** [R]: the literal is `char[]` there, the cast drops no `const`, and it is refused today as "a cast of a
   literal" (record 0075 item 10). Item 3 lifts casts that differ by `const`. I wrote the literal positive and twin for C++ only. Does C lift too?
4. **C23 `constexpr` is not parsed** by the pinned front end, stock `cpfe` too ("identifier "constexpr" is undefined") [R]: the
   `constexpr` drafts are C++ only; record item 1's "C and C++" for `constexpr` has no C program.
5. **A `const` array or structure without an initializer cannot be a positive**: clang warns (`-Wdefault-const-init-var-unsafe`), so no
   `native-ok`, which `tests/memory/` requires [R]. `negative/const_obj_local_uninit.c` covers it: an `error check` on one path while the
   other paths pass every exit (verifies-but-for-that on the analog [R]).

## 2. Holes base shows that Part L must close [R] (base verifies them today)

`const_obj_reject_goto_array{,_uninit}.c`, `const_obj_reject_switch_between_uninit.c`, `const_obj_reject_switch_first_array.c`.
(The structure forms are refused today for being `const` structures.)

## 3. Base probe of the drafts [R]

- Positives: verified on base where base accepts the form, else verified on a variant with `const` removed (structures, function
  pointer, case value; Part C: conversions are the identity there). Variants that base cannot express: `const_conv_readonly_cast.c`,
  `const_conv_literal_cast.cpp`, the string-literal and `static const` callers of `const_conv_find_string.c`, `read_static` of
  `const_conv_fnptr_table.c`: **not run**.
- Twins that do not need Part C: `lifetime`, `check`, `postcondition`, `uninitialized` at the headers' lines, both modes.
- Part L pins: own-initializer (3), struct result, owning member, array-of-structures member, rows member, matrix, union, literal's
  array member: rejected on base at the headers' lines.
- Part C `error permission` twins: **not run** (rejected on base).

## 4. Pre-registrations to watch at the first build

- `const_conv_free_frozen.c`: `permission` (item 13: "at `free`"). Today `free` of a local is `invalid-free` by the token row
  (`heap_free_local.c`); if that row is met first the category differs, or both show.
- Label-behind pins: the line is the `case` label's (where today's skip rule reports). `const_obj_reject_switch_first_init.c` has only
  today's "statement before the first case label" at the declaration; a second error at the label would be a correction.
- `const_conv_write_*`, `const_conv_*_write_*`, `const_conv_owns_*`, `const_conv_owning_frozen.c`: `permission` at the write or call line.

## 5. Corrections made after a first run (all on drafts)

- Line or category: union pin has two errors (the union's declaration too); `restrict` below the pointee is `unsupported_type` at the
  parameter, not at the cast; label-behind pins moved to the label (filed record); `free` of a frozen local from `invalid-free` to
  `permission` (record item 13); doc twin line fixed by marker.
- Programs: a local table element in a check is folded by C (read through a variable index); calls beside a parameter read in one
  list are `unsequenced_calls` in C (split); `(void)s` of a structure and, in C++, `(void)p.x` are refused; a bodiless `peek` needs a
  contract; a callee that takes `live` must give it back; an owned string keeps its terminator; an `owning` parameter owns the cell, not
  the block (it writes, the local and result are freed); no atom stands over a cast; glibc's `strchr` is `_Generic` in C23 (`(strchr)`);
  C23 has no `constexpr`; unused variables under `native-ok`.
- Switch rule: the five "last section" pins became positives (record item 2, "A `switch` body").

## 6. `viper_mutate.py` (not edited)

It has no `ro_*` class (those are in `lint_mutate.py`) [R]. `exhale-dropped` already drops every `exhale` of a method that holds a mutated
row, a freeze's too; `amount-raised` edits check rows only. After Commit 1, classes of their own, identified by the freeze's exact
shape: `freeze-dropped` (one local's exhales), `freeze-doubled`, `freeze-moved` (before the preceding store; none for a declaration
without initializer), `share-changed` (an exit's `write / 2` to `write / 4` and `write`). Only Part C's write twins kill `freeze-dropped`
(a keep or wrong-value twin still fails at its line without the freeze) [I].

## 7. Not done

T-F, the move into `tests/`, the flips, the console text of `const_find_error.c` (needs the Part C build). `run_tests.py`: not run.
No process of mine is left running; S14's `test-mutator-c` runs seen in `ps` are not mine.
