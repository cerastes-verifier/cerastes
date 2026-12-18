# go-c1 (orchestrator, 2026-12-17 22:32Z): Part C1 as built, settling the two designs

Read record 0075 item 10's new paragraph **"Amended before C1's code"** (a) to (f) (`internal/decisions/0075-chars-and-strings.md`)
and `internal/questions.md` 635 to 640: they win over both designs where they differ. The designs:
`build/m4.6/s5/part-c-encoder.md` (edg-backend-c) and `build/m4.6/s5/part-c-vir.md` (il-analyst-c).

**Edits under `src/` wait for the line `SRC OPEN` at the end of this file** (written when the fix of questions 633/634 is
frozen, `build/m4.6/s5/frozen/fix/`; that agent is changing `encode.cpp`'s `reject_line_directives_pass`,
`system_read.cpp`, `src/driver/verify_main.cpp`, `verify_config.{h,cpp}`, `selftest.cpp`: do not touch those parts). Until then:
read, probe, write code in a scratch copy if you like.

## 1. The interface: part-c-vir.md's, everywhere the designs differ
- **`vir::Literal`** as part-c-vir.md 1.1: `bytes` as EDG holds them (0 .. 255, an embedded zero kept, **no terminator**), element
  `char`, `loc` the first value site; the signed cell value computed **only** by `literal_cell` in the VIR. The encoder checks
  EDG's `value[length - 1] == 0` (else internal error) and hands `value[0 .. length - 1)`.
- **`LiteralAddr`** is typed `Ptr(char)` (not an array type): a subscript, `&"abc"[c]` and `"abc" + c` are `ElemAddr` over it with
  the pointer's existing rows (part-c-vir.md 1.1: the bound row is provable exactly for `0 <= i < size`). The encoder's
  `element_base` gains a literal branch that builds this, with a message name `"abc"` for texts; it does not pretend the literal is
  a named array.
- **String arguments:** `StrRoot::LiteralConst` (the argument is exactly `LiteralAddr` or `ElemAddr(LiteralAddr, Const c)`, `0 <= c <=
  size - 1`; the lowering reads `c` from the argument and computes the constant ghost) and **`StrRoot::LiteralBlock`** (item 6
  (iv): a pointer local the encoder ties to a literal through Part B's mechanism, stepped or not; the lowering uses case (iii)'s
  form with `end = offset_of(LIT_k()) + size`, `str_fz_schar`). **No `StrArg::offset`.** The encoder's R8 refusal of a stepped
  literal-rooted local is dropped: the record lists (iv) for read-only blocks.
- **Holders**: computed in the VIR (`literal_holders`, part-c-vir.md 1.4); the encoder writes no atom and no edge. The share is the
  fixed `write / (L + 1)` group; the entry holds all; a `noreturn` holder gets no `ensures` group.
- **Stores**: "writes to a string literal" where the store's address root is the `LiteralAddr`; elsewhere the existing text with
  part-c-vir.md 2.8's suffix.
- **No size limit** (record (f)).

## 2. The encoder's decisions (part-c-encoder.md section 0), as settled
- **D1** one block per occurrence. **First thing, before any other code:** `--il_display` probes that two equal literals are two
  string nodes: two `"abc"` in one function, in two functions, one macro used twice, in a loop body, C and C++ (and a folded
  constant beside its original: one block). If any two occurrences share a node, key the block by node **and** site (the
  referencing expression) and report it. `lit_equal_addr_eq.c` and `_ne.c` are the first tests run on the joined build.
- **D2 (owner, 637) with the verified-file test required, for every literal, macro or not:** one shared predicate
  (`literal_is_program_text`) used at C1's value sites **and** Part A's array initializers in place of the macro refusal in
  `initializer_is_written_literals`: tests 1 to 4 of part-c-encoder.md 1.3 **plus** "the original range's file is a file the
  program verifies: not a system file, not a library file, not one of vlibc's sources, not `<cerastes.h>`" (the advisor's
  `seq_in_verified_file(orig_seq) && !seq_in_library_file(orig_seq)` and the vlibc-source and header tests the macro channel uses).
  Pins: a literal from a system header's macro, from a library header's macro (if one exists; else say), from a vlibc source's
  macro under the self-test option (if reachable; else say), `__FILE__`/`__DATE__`/`__TIME__`/`__VERSION__`, a `-D` macro, `STR(x)`,
  concatenation across macros.
- **D3** `return "abc"` built. **D4** a literal for a pointer parameter with no atom built. A parameter with a **single-cell atom**
  (`cerastes_reads(*p)`, `cerastes_owns(*p)`) is refused (R6, M8; question 640) with a pin.
- **D5** C++'s folded `strlen("literal")` refused, M8. **D6** a literal in an annotation refused, M8. **D8** as designed. **D9** `\u`
  decoded. **638:** a conditional's arm, a file-scope or `static` pointer initializer, a member or array-of-pointers initializer, a cast:
  refused, M8, each pinned; `char_reject_global_string_pointer.c` keeps tag and line, its text names M8.
- **A recursive holder that passes its own literal as a string argument** (`f` names `"abc"` and calls `f("abc")` or `my_strlen` from
  inside a recursion): a test; the expected outcome is a `permission` false alarm (fixed share): measure it and say.

## 3. Pins whose verdict or text may change (any other existing pin's tag, line or text changing is a STOP)
Retired with C1 (deleted in the working tree by the test-mutator when C1's freeze exists): `tests/memory/negative/str_reject_arg_literal.c`,
`str_reject_arg_literal_offset.c` (635), `tests/vlibc/negative/string_reject_string_literal_argument.c` (636), `tests/memory/negative/
char_reject_macro_user.c` (637), `reject_string_literal_pointer.c` (F3). Text only (tag and line kept): the F1-left sites
(`encode.cpp` ~851, ~1266, ~15587, ~17404, ~20228, ~24138: each now names its home, never "M4.6" or "Part C" for a form C1 does not
build), `char_reject_global_string_pointer.c`, the `char_reject_macro_*.c` pins of predefined macros (Part A's shared predicate). C2's
`const` array pins (F3's other half) do not change in C1.

## 4. Order
(1) il-analyst-c2: `vir.h`/`vir.cpp` declarations and `Builder` first (tell the orchestrator when the encoder can compile against them),
then `check.cpp`, `lower.cpp`, `prelude.cpp`, `src/viper/selftest_cases68.inc` (the orchestrator keeps its `git add -N`). (2)
edg-backend-c2: the D1 probes, then identification, sites, refusals, table, through the regeneration hook. (3) lint-owner-c: item 18's
rules against part-c-vir.md section 4 and the first emitted files. (4) One joined build, frozen as `build/m4.6/s5/frozen/c1/` by the
edg-backend; the test-mutator's runs on it; the proofs of the plan's §3 list. (5) Audit C and CL on the snapshot.

## 5. Source open (22:33Z)
The fix of questions 634 and 633 is frozen (`build/m4.6/s5/frozen/fix/`, src tree `b7227b0d`, snapshot `refs/tmp/m4.6-s5-fix`) and
its patches are applied in the worktree. Do not edit its parts (`reject_line_directives_pass`, `system_read.cpp`,
`verify_main.cpp`'s include loop, `verify_config.{h,cpp}`'s `platform_include_options`, `selftest.cpp`'s new cases): an audit fix
there goes through the orchestrator. Builds through `flock`, as always.

SRC OPEN
