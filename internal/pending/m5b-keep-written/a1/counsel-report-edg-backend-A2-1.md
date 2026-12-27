# Counsel to edg-backend-A2, call 1: names for the field (commit 2)

**4 questions answered, none sent back.** Take your names with one change (`cno_empty_initializer`). By reading and grep only, `F/src` at 9a224d16f2; nothing was run. The names have no soundness content; point 3 has a trap that does.

## 1. The field: advice, `a_constant_origin` / `cno_*` / `origin:2`, but value 2 is `cno_empty_initializer`
- **Collisions:** none for the type, `cno_`, or `origin` as a member. `origin` occurs only in comments and as a macro parameter (`il_file.h` 70, 76, 83), and `il_display` prints no field of that name.
- **Why not `cno_value_initialized`:** it reads as "set this in `make_value_initialized_constant`" (`il.c` 10558), which M2 forbids (`folding.c` 12546 is a computed read). It also does not describe a left-out member or `main`'s `return`. `empty_initializer` is already EDG's term (`expr.c` 438). Not `cno_implicit_zero` either: EDG says that of an enumerator without `=` (`cp_gen_be.c` 12149), and that one must hold 0.
- **Form:** `il_def.h` writes `enum a_constant_origin : a_byte { ... };`, not `typedef enum` (4561, 3632). Put it beside `a_character_kind`, `cno_unknown` first (it is the default 0). A `cno_last` need not fit in the two bits (comment at 4583). Cast as the neighbour does: `il_alloc.c` 937, `enum_cast` at `il.c` 6449.
- **Comments to write at the enumerators:** 1 also holds for `__FILE__` and its kin, and on an aggregate means the written braced list. 3 is never on the enumerator's definition. 0 says nothing about the source.
- **Display:** `origin:` with the full enumerator name (`cno_literal`), as `kind:` does with `ck_`; tests can grep it. Not printed when 0 (M7).
- *Not taken:* `written_form` is wrong for value 2, where nothing was written; `voucher` is the record's word.

## 2. The macro: advice, `EDG_CONSTANT_ORIGIN`
- M7 leaves the name to you. No collision. It matches the type, as `EDG_PREPROCESSING_EVENTS` matches its own.
- Define it as `1`, not empty: cerastes tests with `#if !EDG_...` (`src/backend/register_attributes.cpp` 35 to 76). Use the series' comment, "The macro ... lets a program test for this" (`macro.h` 117, `attribute.h` 400).

## 3. The operand's member: advice, one member `a_source_range written_range;`
- **Collisions:** none; `*_range` is EDG's habit (`expr_range`, `initializer_range`). Two members gain nothing.
- **Trap: do not compare with `cmp_source_positions` (`basics.h` 1003) or `compare_source_positions` (`il.c` 3419).** Both read only `seq` and `column`. Inside one macro invocation these are equal for every token, so `#define F (1 ? 2 : 3)` would pass the net. Compare all four coordinates of `start` and of `end`, in one helper that the three sinks, the parenthesis scanner and `cast_operand_full` share.
- **"None" is `start.seq == 0`,** never `orig_seq == 0`: `orig_seq` is 0 for text of a predefined or `-D` macro (`basics.h` 912).
- **Configurations:** `a_source_range` always exists, but `null_source_range` and `an_operand::end_position` do not (`il_def.h` 1876, `exprutil.h` 468), and `orig_seq` needs `FULLY_RESOLVED_MACRO_POSITIONS`. Null the two halves with `null_source_position`. Where either macro is off, let the helper answer FALSE: values 1 and 3 are then cleared at the sinks, which is M9 read literally and fails closed. cerastes requires both (`src/backend/edg_il.h` 41, 46).
- Place it after `end_position`, before `variant`; null it in `clear_operand`; keep it out of `restore_operand_details` and its `_incl_ref` and `_for_cast` forms.

## 4. Other places: advice
- **In this commit:** `ext_intf.rst` (M7), with one sentence on the configurations of point 3, and the `src/pending_changes/` entry, which names the macro as the series' others do (`gh-first-declaration.txt` 28).
- **Worth one sentence:** `il.rst` 1223, where the constant's `expr` is described: "a constant never has both `expr` and an `origin` other than `cno_unknown`" (M4), with a reference to `ext_intf.rst`. The record does not ask for it.
- **Not:** `cmd_line.c`'s configuration dump (none of the series' macros is there), nor a use of the macro inside `src/`.
- **Half B, not you:** cerastes' `#error` guard.

## Checked
Record 0084 M1 to M9, C1, Tables O and C; counsel report 2; the lines cited. Grep of the whole fork tree for each proposed name; `cno_` matches only inside `svcnot_` in `builtin_defs.h`.

## Needs
Nothing. Tell test-mutator-A the final names, `cno_empty_initializer` included, before it writes recordings. Ask it for one test of the trap in point 3, in the run without M5's clears: `#define F (1 ? 2 : 3)` as a template argument, `S<F>`. No expression is recorded there (Table O), so M4 cannot hide the result. I expect no `origin` with four coordinates, and `cno_literal` with the two-coordinate macros.
