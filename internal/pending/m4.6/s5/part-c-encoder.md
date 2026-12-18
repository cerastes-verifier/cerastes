# Part C, the encoder's side (edg-backend-c): record 0075 items 8 to 11 (C1 in detail, C2 as constraints)

Status: design, written before any code (no edit under `src/`, `include/`, `scripts/`, `tests/`; nothing built). Every claim is
[R] (read in code or output I produced this session, with file:line of the tree at `1c9b5526` and the probe) or [I]
(inferred). The il-analyst's `part-c-vir.md` did not exist when this was written (its state file says: a `LiteralAddr` Expr
kind, `Program::literals`, holders computed in the VIR, `StrRoot::LiteralConst/LiteralBlock`, per-occurrence versus
per-content flagged): section 8 lists what I need of it. Probes: `build/m4.6/s5/edg-backend-c/` (`run.sh <file> c23|c++20`
= a copy of `build/cerastes` with `--cerastes_verify_selftest=silicon_timeout`, no Silicon; `ilcompact.py` over
`scripts/cerastes-fe.sh --il_display`; the programs `pr/*.c`, `b*.c`).

## 0. Outcome, and the decisions this design needs

C1 is buildable on the encoder's existing mechanisms: a literal is **read at a site that the encoder registers** (an IL node set,
the idiom of `enum_conv_ok_`, `byte_call_ok`), identified **positively** (type, kind, text), turned into a `LiteralAddr` VIR node of
a **block** of the unit's table, and everything unregistered keeps today's refusal with a text that now names its home. About
700 to 800 lines in `encode.cpp`; no new `Diag` tag; no change to EDG. D1 and D2 change what the il-analyst builds.

- **D1 (soundness; decided by the orchestrator's message: neither `p == q` nor `p != q` provable for equal literals).** I choose
  **one block per literal occurrence** (key = the IL node of the literal, section 2). Why not a per-content block: it makes
  `const char *p = "abc", *q = "abc"; CERASTES_CHECK(p == q)` verify, a wrong claim for MSVC and `-fno-merge-constants` (C23
  6.4.5p7: unspecified whether equal literals are distinct). Why per occurrence is the faithful model: each evaluated literal
  is one object whatever the compiler later merges; the model gives it an unknown address and offset, so equality with any other
  occurrence, and with `"bc"` shifted, is unknown (S61 (b)'s `"abc"` beside `"bc"` result, generalized). What changes:
  - **`L` counts occurrences identified** (not distinct contents); a literal in a loop body is one occurrence (one block); an
    occurrence encoded twice (a folded constant's original and the constant) is one node, one block; a macro used twice is two; a
    template's instantiations are two (cloned nodes); a default argument's literal is one per call site (the call's copy, 3).
  - **Shares:** each cell and the liveness of every block is handed `write / (L + 1)` by `program_start` (the il-analyst's rule
    unchanged, with the larger `L`); `L + 1 > 1` always, so no cell is ever held at write, whichever blocks overlap in memory.
  - **Value rows** are one per byte per occurrence: ten occurrences of the same 13-byte literal are 130 rows, not 13. S61 (b)
    measured 256 bytes in 17 s for one block; the cost is linear in bytes over all occurrences. Equal contents may repeat
    their rows; nothing needs a shared fact. [I: a program with hundreds of literals is a performance case, as a long
    literal is; no limit is built, as the record says.]
  - **Holders** scale with blocks named: a function holds one implicit atom per block it names or reaches (section 3); `main`
    holds all `L`. A repeated `strlen("Hello")` ten times in one function is ten blocks, ten atoms in that function.
  - **Nothing needs per-content sharing**: not soundness, not completeness (the contents are known through either block), and not
    the record's other text. Item 8's "each distinct byte content is one literal block" and S61's table need the one-line
    amendment ("each occurrence of a literal read as a value"); the orchestrator writes it.
  The test-mutator's `lit_equal_addr_eq.c` / `_ne.c` (both must fail) and `lit_overlap_*` then hold by construction.
- **D2 (completeness; the owner).** A literal produced by a **user** macro (`#define MSG "abc"`, `strlen(MSG)`, `IDENT("x")`) *can*
  be identified positively now: Commit M's macro positions (`FULLY_RESOLVED_MACRO_POSITIONS`, `MACRO_INVOCATION_TREE_IN_IL`) give
  every IL node `orig_seq`/`orig_column` (where the token was really written) and `macro_context`; `__FILE__`, `__DATE__`, `-D`
  and every predefined macro have `orig_seq == 0` (1.3; probes `a1.c`, `b2.c`). I propose accepting exactly: the text at the
  node's original range is one or more quoted ordinary literals whose decoded bytes equal EDG's bytes. This lifts "a macro's
  literal is refused" **at value sites**; Part A's array initializers keep today's rule (session-2 listed deviation; the same
  test could lift it later). If the owner declines: the same code with `macro_context == 0` added to test 2 of 1.3, R2's
  text, and `lit_reject_macro_user_arg.c` stays. If accepted, that new uncommitted test flips; `char_reject_macro_user.c` does not.
- **D3.** `return "abc"` (the record's sentence "a literal ... returned by a callee is not readable there: `permission`"
  presupposes it; the test-mutator pinned `lit_returned_unread.c` / `lit_returned_read.c`): not in item 10's list.
  Recommendation: build it as a site (one registration at the `return`; the callee names the block and holds its atom; the
  caller, which does not know `p == LIT_k`, fails `permission` on a read). Without your word I refuse it (R1) and those two tests
  change verdict.
- **D4.** A literal as the argument for a pointer parameter that holds **no** atom (`g("abc")`): not in item 10. I refuse it (R6, M8);
  accepting is one more registration (the callee learns nothing; nothing can be unsound). Your choice; recommendation: accept
  if you prefer completeness (D3's reasoning is the same).
- **D5.** In C++ the front end folds `strlen("literal")` (only `strlen`: probes `s21`, `v01` to `v05`): refused today as "a call of
  strlen that the compiler evaluated at compile time" (:23886) and stays refused with a tailored text (R10), home M8; a user's own
  `my_strlen("abc")` and `strcmp`, `memcmp`, `strcpy`, `memcpy` are not folded and work. Tests of `strlen(literal)` through the
  vlibc declaration run in C only. (I would not accept the folded value: "encode what was written".)
- **D6.** A literal **in an annotation** (`lit_annotation_subscript.c`: `ensures r == "abc"[1]`) is refused (R1a, M8): item 10 lists
  code places only. Say if you want a constant-index fold (the byte is a constant); the test then keeps its verdict.
- **D7 (owner; answered for two of three).** The owner's answer in your message retires `str_reject_arg_literal.c` and
  `str_reject_arg_literal_offset.c` with C1. A **third** existing pin names Part C and is in no list:
  `tests/vlibc/negative/string_reject_string_literal_argument.c` (`memcpy(d, "abc", 4)`, tag `string`). C1 builds it (A3), so it
  retires too (with a positive twin) unless you say otherwise: ask the owner the same question.
- **D8.** A direct truth test or null comparison of a literal (`if ("lit")`, `"abc" == NULL`, `!"abc"`, `x && "msg"`) is refused with the existing tag
  `array_address_null_test`, as for an array (the compilers warn: -Waddress, -Wpointer-bool-conversion); a direct comparison with a
  literal (`p == "abc"`) is refused (R7, -Waddress). Item 10's "compared with a null constant" is read as: **a pointer local that
  holds a literal** compared with null (`lit_null_compare.c`).
- **D9 (small).** Universal character names in the text of a literal (`"\u00e9"`) are decoded to UTF-8 by my text check; raw
  non-ASCII bytes are taken as written. "Refuse" turns it off (the literal is then R2).
- **D10 (your message, points 2 and 3), answered.** (2) `&"abc"[n]` **and** `"abc" + n` are both item 6 (i)'s and item 10's "pointer
  into a literal at a constant offset". Probes `b5.c`, `b1.c`, `b4.cpp`: with a constant `n` EDG folds each, in C and C++, to the
  same constant, `ck_address`, `abk_constant`, `address.offset = n`, whose `expr` is (cast over) `eok_address_of(eok_subscript(literal, n))` or
  `eok_padd(literal, n)`; with a variable index neither folds (`eok_address_of(eok_subscript(decay, i))`). `string_node_of` descends through
  both (section 1.1), the offset is read from the **written tree** (the integer constant `n`) and cross-checked against `address.offset`
  (a mismatch is an internal error: fail closed), and both reach `string_shape` as `ElemAddr(LiteralAddr, Const n)`. A variable `n` is a
  pointer value at a registered site (a range argument, a pointer local) and R8/C5 as a string argument (no constant ghost).
  Today `strlen(&"abc"[1])` is refused alike (`b5.c` line 4). (3) **Confirmed: the facts suffice**, given the il-analyst's emitted
  `LIT == loc(block_of(LIT), offset_of(LIT))` as a hypothesis in `program_start`'s `ensures` and each holder's `requires`: the prelude has
  `axiom loc_nonnull { forall b: Block, i: Int :: { loc(b, i) } loc(b, i) != null }` [R: `src/viper/prelude.cpp:218`], so `LIT != null`
  and `loc(block_of(LIT), offset_of(LIT) + c) != null` follow; a function that names the block has the fact in its `requires`.
  `lit_null_compare.c` needs nothing more in VIR, provided the fact is also in a *holder reached by a call* (it is a pure
  `requires` row of every holder).

Answers the briefing asked for outright: `strlen(MSG)` with a user `#define MSG "abc"` is **refused today** with tag `string` ("a string literal
passed as a string ... Part C": `a1.c`), is **accepted under D2** and refused with R2 under the fallback; the macro records *can* identify it.
`__FILE__`, `__DATE__`, a predefined macro, `-D`: R2 always. `__func__`: not a `ck_string` at all (`ck_address` of a variable): M8 as today.
An `unsigned char` view of a literal: impossible (1.4).

## 1. Value sites and the identification

### 1.1 What the IL gives (probes `b1`, `b2`, `b4`, `b5`, `a1`; `il-inventory.md` about 3946, 4723, 6372)

| shape | where | structure |
|---|---|---|
| **LV1** folded address | C: an initializer, an assignment's right side, a call's argument, a `?:` arm, an operand of `+`, a subscript's base; C++: an initializer, an argument, `"abc" + 1` | `enk_constant` whose `a_constant` is `ck_address`, `abk_constant`, `address.variant.constant` the `ck_string`, `address.offset` the constant offset; the constant's `expr` keeps the written tree: generated `eok_cast` over `eok_array_to_pointer` over the string node; `eok_padd(LV1-or-LV2, int)` for `"abc" + n`; `eok_cast(eok_address_of(eok_subscript(base, n)))` for `&"abc"[n]` |
| **LV2** unfolded decay | C `return`; C++ `?:` arms, `return`, `if` conditions, `&"abc"[i]` | `eok_array_to_pointer` (generated) over `enk_constant` of type `char [N]` / `const char [N]` holding the `ck_string` |
| **LV3** subscripted | everywhere | `eok_subscript` whose pointer operand is LV1 (C) or LV2 (C++). In C a constant-index read in an initializer is **folded** (`ck_integer (char)98` with `expr` = the subscript: `b1` line 4); `constant_value` re-encodes the *original* (:14160-14190), so the subscript is met as written |
| **LV4** dereference | `*("abc" + 1)` | `eok_indirect` over an LV1 constant with `address.offset` 1 (`b1` line 5) |
| **LV5** address of an element | `&"abc"[n]` | folded to LV1 with offset `n` when `n` is constant (`b5`, both languages); else `eok_address_of(eok_subscript(LV1/LV2, i))` |

The **canonical node of one occurrence is the innermost `enk_constant` whose constant is `ck_string`**, reached from any shape by
descending `a_constant::expr` and operands through generated `eok_cast`, `eok_array_to_pointer`, `eok_padd`, `eok_address_of`,
`eok_subscript` (the pointer operand) and `enk_constant` of `ck_address`: `string_node_of(an_expr_node_ptr)` and
`string_node_of(a_constant_ptr)`. Its `expr_range` is exactly the literal's tokens in the written case (`"hello"`, 7 columns; adjacent
literals `"ab" "cd"` one range from first quote to last; a split literal a multi-line range: `b2`). A tab is one column (`b3`), as
`column_offset` counts.

### 1.2 Site registration (positive identification by construction)

`literal_sites_`: a `std::set<an_expr_node_ptr>` of canonical string nodes. A site calls `allow_literal(n)` with the node the IL
has there (peeled by `peel_value` and generated conversions only; **an explicit cast is never peeled**). The readers (`constant()`, the
`eok_array_to_pointer` case of `operation()` at :27896, `element_base`, `indirect_read`) call `literal_pointer(n, &lp)`, which
descends to the canonical node and returns a `LiteralPointer{string node, block, offset}` **only if the node is in the set and every
test of 1.3 and 1.4 passes**; otherwise the existing refusal runs (R-texts of section 5). A literal at an unregistered place cannot
reach the VIR. `allow_literal` does nothing unless `literal_context_ok()`.

| id | site | where | accepted when | else |
|---|---|---|---|---|
| A1 | the argument for a **string parameter** (`strlen("abc")`, `my_strlen("abc" + 1)`, `&"abc"[1]`) | `call()` argument loop, replacing the refusal at :24133-24142 | the parameter holds a string atom (`vir::string_atom_of`) | -- |
| A2 | the argument for a **range parameter** (`reads_range` or `owns_range` on that formal, by `vir::contract_atoms`): the literal's extent | same loop | the formal has a range atom; an `owns` atom is accepted and fails `permission` at the call (the program holds only `write / (L+1)`; `lit_owns_range_arg.c`) | R6 |
| A3 | the **byte-range** routine's `void *` argument (`memcpy(d, "abc", 4)`, `memcmp`, item 12) | `byte_argument` (:20215-20260): the check at :20223 becomes: peel the folded constant's own generated conversion to `const void *` (`expr_node_from_constant(c)`), take its operand (the `char *` decay), register it | the operand's pointee is plain `char` (`byte_char_pointer`) | R4 |
| B1 | the **initializer** of a pointer local to a character type (`const char *p = "abc"`, C++ `auto p = "abc"`) | `initializer()` (:33527), before `expr(init_expr)` / `constant_initializer(init_constant)` (a local's constant initializer arrives as an `a_constant`: register `string_node_of(c)`) | `v` is an automatic local of type `char *` / `const char *` (`edg_pointer_to_character`), not `owning`, `ref_to_uninit`, `compound_literal` | R1 |
| B2 | the **assigned value** of such a local or parameter copy (`p = "yz"`, `if (!p) p = "default"`) | the assignment reader ([I]: not located; one call before the right operand is read) | the left operand, peeled, is `enk_variable` of a local/parameter pointer to a character type | R1 |
| C1 | the **base of a subscript** (`"abc"[i]`, `i["abc"]`, `&"abc"[i]`) | `element_base` (:2462-2475): the branch that refuses an `eok_array_to_pointer` of a non-array (:2463-2473) becomes: literal base -> `ElemBase{expr = LiteralAddr, named_array = true, named_local = true, name = "\"abc\""}`; the final `else` (LV1 base) registers first | code only | R1 |
| C2 | the operand of an **indirection or pointer addition** (`*"abc"`, `*("abc" + i)`, `"abc" + i` as a value) | `indirect_read` (:26509) and `pointer_offset` (:2966), both through `element_base` | code only | R1 |
| D3 | `return "abc";` (if D3 is yes) | the `return` reader | the function returns a pointer to a character type | R1 |

`literal_context_ok()` is false (nothing registers; R1a/R1b/R1c) in: a contract, a loop clause, a `check`, ghost code
(`cx_.contract || cx_.loop_clause || cx_.annotation`); the function of a quantifier (`cx_.forall`); a `pure` function, a predicate or a
lemma body (`cx_.pure_body || cx_.pure_fn != nullptr`, `routine_is_spec_only`, `cx_.fn->lemma`); a block-scope static assertion's condition
(`static_assertion_condition`, :14828: add `cx_.in_static_assertion`, [I]); and `cx_.const_depth > cx_.addr_const` **except** inside the
original tree `constant_value` re-reads for an LV3 fold (the subscript is read as written, as the comment at :2511 says for `0 && a[3]`).

Not sites (refused as today, R-texts): a conditional's arms, an argument for a pointer parameter with no atom (D4), a comparison operand, a
struct member or array-of-pointers initializer, a global or `static` pointer initializer. Never reaching the walk: operands of
`sizeof`/`typeof`/`decltype`/`noexcept`/`_Generic`'s controlling expression (`s17`), `assert`'s expansion (`s19`, matched whole), a
`static_assert` message (a field), an attribute argument (`aak_constant`). Because none registers, **a program whose only literals are
there builds no block**: `program_start` and every function are unchanged, byte for byte (proof: the regeneration compare of the
existing suite with `scripts/vprdiff.py` against `build/m4.6/s5/base`).

### 1.3 The written-literal test at every accepted site (Audit A's B1)

`literal_is_program_text(string_node, bytes)` (new, beside `initializer_is_written_literals`, :3681; same `physical_place`, `file_lines`,
`column_offset`). On the canonical node `n`:

1. `c->kind == ck_string`, `literal_kind == SCLK_ORDINARY_STRING_LITERAL`, `character_kind == chk_char`, `!func_name_tok`, `!embed_expansion`
   (il_def.h:5105-5125): excludes wide, UTF-16/32, `u8`, raw, `#embed` and `__PRETTY_FUNCTION__`-like constants. Else R3.
2. `n->expr_range.start` and `.end` have `orig_seq != 0` and `orig_column != 0`; `physical_place` on both `orig_seq` gives **one file and
   a line range in order**, the file readable. A predefined macro fails here (`__FILE__`: `start.orig_seq` 0, `macro_context` 17, `b2`;
   `__DATE__`: `orig_seq 0`, `orig_column 3` = `SP_COL_PREDEFINED_MACRO`; `-D`: `SP_COL_CMD_LINE`), as does a range that starts in one
   macro definition and ends elsewhere (`CAT(MSG, "z")`: start `orig 1:13`, end `orig 28:32`) and a node with no range.
3. The text from the original start to the original end (end inclusive, columns in characters) is exactly **one or more `"..."` literals,
   white space only between, no comment, no line splice, no `??`, no prefix, no identifier outside the quotes** (so `STR(zed)`'s range `zed`,
   `__builtin_FILE()`, `x ? "a" : "b"`, `"a" #x` fail).
4. **Decode and compare.** The text is decoded with the C rules for an ordinary literal (`\\ \' \" \? \a \b \f \n \r \t \v`, one to three
   octal digits, `\x` with any digits and value <= 255, `\u`/`\U` as UTF-8 (D9); anything else, `\e` included, fails) and concatenated; it
   must equal EDG's `value[0 .. length-1)` with `value[length-1] == 0` (EDG's `length` "includes the trailing null", il_def.h:5058; an
   embedded zero is a byte). A mismatch (`STR("x")`: range text `"x"` decodes to 1 byte, EDG holds 3) refuses. Any decoder error only
   refuses, never accepts: the bytes handed on are the spelling of program text at the place EDG says they were written.
5. No separate macro-chain test: a literal whose range text passes 2 to 4 is program text wherever it sits (a `#define` line, an argument, a
   header). [I: if you want a stricter positive rule, add `seq_in_verified_file(orig_seq) && !seq_in_library_file(orig_seq)` for
   `macro_context != 0` ranges.]

Fallback of D2 ("refuse macros"): add `macro_context == 0 && orig == (seq, column)` to test 2 (`written_outside_macros`, :35660, tests the same pair).

`strlen(MSG)`: today `string` "Part C" (C and C++, `a1.c`: `strlen("hello")`, `MSG`, `__FILE__`, `STR(zz)` alike). After C1 with D2: `"hello"` and `MSG` accepted, `__FILE__` and `STR(zz)` R2.

### 1.4 Type and qualifier test

The literal's pointer type (the folded constant's `c->type`, or the node's type after the generated conversions) is a pointer whose **pointee,
qualifiers ignored, is identical to `char`** (`f_identical_types(..., ITF_IGNORE_TOP_LEVEL_QUALIFIERS)`) and whose qualifiers are none or
`const` (`volatile`, `_Atomic` refuse). Probes `u01_uchar_init.c` (`const unsigned char *p = "abc"`) and `u03_schar_init.c` **reach the
encoder today** (EDG warns, the driver does not make it an error): the folded constant's type is `const unsigned char *` and **this test
is what refuses it** (R4). An explicit cast (`(const unsigned char *)"abc"`, `(const char *)"abc"`: a non-generated `eok_cast` in the
constant's `expr`) refuses (R5). The unfolded shapes pass through the existing cast rule (:23690-23740: identical ignoring qualifiers, qualifiers
only added). Hence the element is always plain `char` = `v_schar` (shared with `signed char`); **an `unsigned char` view of a literal does
not exist in C1**.

### 1.5 The probe table (today's verdict from the base binary; C1's outcome)

| site | today | C1 |
|---|---|---|
| `my_strlen("abc")` (string atom) | `string`, "Part C" (`s01`; C++ same) | A1 |
| `sum("abc", 4)` (`reads_range`) | generic "a constant that is not an integer or a bool" (`s02`) | A2 |
| `memcpy(d,"abc",4)`, `memcmp`, `strcpy`, `strcmp` | `string` at the call (`v01`-`v04`) | A3 / A1 |
| `const char *p = "abc"; p[1]` (both languages) | generic (`s03`, `v05`) | B1 and ordinary pointer reads |
| `char *p = "abc"` (C; C++ is a front-end error) | generic (`s04`) | B1; a write through `p` is `permission` |
| `p = "yz"` (local or parameter) | generic (`s05`) | B2 |
| `"abc"[1]`, `"abc"[i]`, `*("abc" + 1)`, `&"abc"[1]` | "an element of an array that is not a local ... (a string literal: M4.6 ...)" / "pointer arithmetic on an array ..." / generic (`s06`-`s08`, `b5`) | C1/C2 (A1 for `&"abc"[1]` as a string argument) |
| `"abc" == 0`, `if ("lit")`, `p == "abc"` | generic (`s09`, `s27`) | D8: `array_address_null_test`; R7 |
| `c ? "a" : "bc"` | C generic; C++ :189's text (`s10`) | refused R1 (pinned by `lit_reject_return_conditional.c`) |
| `(long)"abc"`, `(int)(long)"abc"` | "not an integer or a bool" (`s11`; `reject_string_constant.c`) | **unchanged text and line** (a `ck_address` of integer type: no pointer, 1.4) |
| `return "abc"` | :189's text (`s12`) | D3 |
| `const char *g = "abc"` (file scope), `static const char *p = "abc"` | :15587 "(M4.6) or ... (S15)" (`s13`, `s25`) | refused, text split, home M8 |
| `struct S x = {"abc"}`; `const char *a[2] = {"a","bc"}` | generic (`s14`, `s24`) | R1 (a string in memory: M8, owner 2026-12-14) |
| `g("abc")`, `g(const char *p)` no atom | generic (`t05`) | D4: R6 |
| `printf("hi\n")` | variadic + `call_without_contract` (`s16`) | unchanged |
| `sizeof("abc")`, `_Static_assert(.., "msg")`, `assert(x > 0)` | `unsupported_type` (`s17`); the other two verify (`s18`, `s19`) | unchanged |
| `__func__` as a value | "the array "?", which is not an array local of this function" (`s22`) | R9 (home added) |
| `__FILE__`; `L"abc"`, `u"x"`, `u8"x"`, `R"(x)"` | generic (`s23`, `s26`) | R2; R3 |
| `h("abc")`, `h` a `pure` function | `spec_call_in_code` (`s28`) | unchanged |
| `requires(p == "abc")` | "a conversion in a contract that adds ..." / :189 (`s29`) | R1a |

### 1.6 The cases the briefing names

| case | outcome |
|---|---|
| `strlen(MSG)` | D2; 1.3 |
| `__FILE__`, `__BASE_FILE__`, `__FILE_NAME__`, `__DATE__`, `__TIME__`, `__TIMESTAMP__`, `__VERSION__`, `-D` | `orig_seq == 0` (or a range that is not quoted text): R2 [R: `__FILE__`, `__DATE__` in `b2`; the others [I]: a probe of each at the go point] |
| adjacent `"ab" "cd"` | one `ck_string` ("abcd", `b2`), one range, text test accepts blank-separated literals; one block of 5 bytes |
| embedded zero `"x\n\0y"` | EDG's bytes `78 0a 00 79 00` (`b2`); one block of 5; value rows per byte; as a string argument the ghost is the first zero (2 for `"ab\0cd"`), from the bytes |
| escapes, `"\xff\x80"` | decoded by 1.3 (4); a byte >= 128 enters as `b - 256` (as Part A, :3846), `v_schar` |
| `u8`, `L`, `u`, `U`; C++ `R"(..)"`; C23 `u8` | R3 |
| a literal split with a line splice | the text test refuses (a splice inside the quotes) |
| `"tri??/n"` | refused by the `??` rule |

## 2. The block table

Per occurrence (D1). `LitBlock { size_t id; std::vector<int> cells; SrcLoc where; }` held by `prog_` (the il-analyst's `Program::literals`, section 8).
`lit_blocks_`: `std::map<an_expr_node_ptr, LitBlock*>` keyed by the canonical string node (looked up, **never iterated**), created at first
identification **after the site, type and text tests pass** (a refused literal makes no block). `L` = `prog_.literals().size()`.

**Numbering = order of first identification** (`id` = creation index). Deterministic [R]: `Encoder::run` encodes `to_verify_` in the order of
`ents.routines` (:42677, a vector fixed by the IL collection), the walk inside a body follows the tree; no id depends on a pointer-keyed
iteration. If you prefer an order independent of encoding order: assign ids after all bodies by sorting on the first use's `(seq, column)`.

Content: the **signed byte values** (`b`, or `b - 256` for `b >= 128`: plain `char`'s cell value, S61 (b)), the terminator included, an embedded
zero a byte; `cells.size() == length` of the `ck_string`, `cells.back() == 0` checked (else an internal error). Element field `v_schar`/`d_schar`.
The VIR gets, per occurrence, `Builder::literal_addr(const LitBlock&, loc)`: an expression of **array type `char[N]`, `N = cells.size()`**, the
analogue of `GlobalAddr(g)` of an array global, so `element_base` treats it as a named array: `ElemAddr(LiteralAddr, ix)` carries the existing
bound row against `N` (a variable index outside `0 .. N-1` fails `out-of-bounds`; the literal's extent is `N`, not the unknown block's length),
and the decay is `ElemAddr(LiteralAddr, 0)`. A constant, no memory read, no liveness row (static storage).

## 3. The holders (item 9)

**The VIR computes them; the encoder only makes the nodes.** A function names a block when its VIR tree holds a `LiteralAddr` (a body is the
only place: 1.2). The closure "every function that reaches a holder through call edges" is record 0041 item 12's reverse reachability, as
`add_static_local_atoms` (:17510) does it over `edges_` (caller to callee, recorded at :24039 and :32149 for every call whose callee has a
verified body, a recursive lemma's included), with a `seen` set per owner (recursion and cycles end), `Program::entry` skipped, no `ensures`
atom for a `noreturn` function. **I recommend the il-analyst computes the same closure over the VIR's own `Call` nodes** (their state file
says that is their design): the VIR cannot miss an edge, and the encoder keeps no second copy. If the encoder must do it: extract
`reverse_reach(seeds)` from `add_static_local_atoms` (a behaviour-neutral refactor, proof `scripts/object_identity.py --before <rev>`), add blocks
as a second owner kind and `Builder::literal_atom(block, n, l, implicit)` beside `global_atom`.

Why a missed edge is `permission` and never a proof [R/I]: the callee's implicit atom is in its `requires`; the caller exhales it at the call and holds
it only if it is a holder. A caller the closure missed holds no atom, so the exhale fails at the call. The byte rows travel only inside that atom
and `program_start`'s `ensures`; no pure fact about a block reaches a caller that did not exhale it (the facts are hypotheses the caller
discharges: 0041 item 4), never axioms.

Cases: **recursion, cycle, mutual recursion**: sets. **A function never called** holds its atom in its own `requires`. **`main`**: `Program::entry`
(the global-namespace parameterless `main`, :42737-42743) holds every block from `program_start`; C++'s `ns::main` is ordinary; `main(argc, argv)` is
Part M. **A unit without `main`**: every holder assumes its atom in `requires` (`lit_no_main.c`); sound, the assumed facts (a readable immutable
object with those bytes) are true in every execution; as for a `static` local. **A call through a macro**: expanded before the IL, an ordinary
`eok_call`. **A call in a `pure` body, a predicate or a lemma**: such bodies call only pure functions (`spec_call_in_code` otherwise), a lemma may
call a lemma (`edges_` at :32149) and names no literal (R1b); the sites do not register there. **The address of a function taken, a call through a
pointer**: refused ("the address of a function (M4.7)", :15580; "a call that does not name a function", :23872), so no unseen edge exists [R].
**A caller in another unit**: not modelled. **Default arguments**: the literal of `void f(const char *s = "abc")` is encoded at the call in the
**caller** (`generated_default_arg`, :24151), so the caller names a block of its own; the text test reads the declaration's range
[I: probe a default argument at the go point]. **C++ templates**: each instantiation has cloned nodes and its own blocks.

## 4. Item 6 (i), a read range, a pointer local

### 4.1 `string_shape` (:20694): the explicit flag

`StrRoot` gains `Literal`. In `string_shape(a, pointee)`, before the existing array branches, one new branch: the argument (peeled of `ReportAt`) is
`ElemAddr(LiteralAddr(b), Const c, Add|Subscript)` (`c` = 0 for the plain decay; both `"abc" + c` and `&"abc"[c]` build this form: D10 (2)),
`element_ok` (the callee's pointee is the same VIR character type, which excludes an `unsigned char` parameter), `c` in `0 .. N` (past the
terminator is C5). It hands `StrArg { param, kind = Literal, root = the LiteralAddr node, offset = c }`. **The root carries `c` because a pointer
local tied to a literal (4.3) no longer shows its offset in the bound argument**; the lowering must **assert** `t == literal at c` before using the
constant ghost (section 8, N3), so a mis-identified root only makes a correct program fail (Part B's section 0 guarantee, kept).

The existing branches (`AddrOf(var)` with `var->type.is_array()`, `GlobalAddr(g)` of an array) test the node *kind*, so a `LiteralAddr` (a third kind)
never reaches them. **C2 must add its own `ReadOnlyArray` branch before the `GlobalAddr` one, keyed on `Global::readonly`**, never on "const" (7).

### 4.2 A1, A2, A3

- **A1.** `allow_literal(peel(ops[i]))` for a parameter with a string atom; the existing `expr(ops[i])` builds `LiteralAddr` through the hooks;
  `string_arguments` (:20830) finds the `Literal` root. A literal failing identification is refused at the argument's line with tag `string`
  (R2 to R5 texts). The ghost is record 0075 item 6 (i)'s "constant length from there": `Z(c) - c`, `Z(c)` the first byte 0 at or after `c` in
  the block (`"ab\0cd"` at 0: 2), computed by the lowering from the bytes it holds; the encoder hands `c`. An **owned** string atom
  (`cerastes_owns_string`) with a literal is accepted and fails `permission` (needs `write`).
- **A2.** The argument is the literal pointer; nothing is handed to the VIR (a range parameter has no `StrArg`). "The literal's extent" is exactly
  what the holder's atom covers (cells `0 .. N-1`): `reads_range("abc", 4)` verifies; `reads_range("abc", 5)` fails `permission` at the call on
  the cell past the terminator (`lit_reads_range_arg_past.c`).
- **A3.** `byte_argument` peels the folded `const void *` constant's own generated conversion (`b4`: `ck_address type const void *`, `expr` = generated
  `eok_cast` over `eok_array_to_pointer`) with `expr_node_from_constant(c)` and continues as for an unfolded cast: the operand is a pointer to plain
  `char` (`byte_char_pointer`), qualifiers only added; the operand is registered and read by the `eok_array_to_pointer` hook (LV2).

### 4.3 A pointer local initialized from a literal (item 6 (iv))

`initializer()` ties a pointer local to a root when `string_shape(x)` is `ok` (:33572): a local `const char *p = "abc" + 1;` or `= &"abc"[1];` gets
`cx_.str_roots[p] = {Literal, root, offset 1}`; `settle_string_params` already refuses a use after the body if `p` is assigned other than by statement
steps (`note_local_write`, :20181). **A `Literal` root is valid only at its constant offset**, so a literal-rooted local that is *stepped*
(`p++`, `p += i`, `p = p + k`) loses it: in `settle_string_params` a use whose local is in `str_written` (not only `str_nonstep`) with root kind
`Literal` is the C5 text with `: the pointer "p" is tied to a string literal at one offset and is stepped or assigned (M8, record 0075 item 6)`
(R8). Walking copies of *arrays* keep today's rule; a walking literal pointer passed as a string needs `str_fz` over the literal block, not built in C1.
Reads through a stepped literal pointer (`while (*p) p++;`) are ordinary pointer reads, accepted.

## 5. Refusals and pins

### 5.1 The texts

Every refusal is `reject(Diag::<tag>, pos, text)` at the **literal's line** (its own token, or the macro use); one cause per line. `string` for the
arguments of string/range parameters; `unsupported_expression` elsewhere (the tag the base binary and the pins use). No new `Diag`.

| id | form | tag | text (C1) | home |
|---|---|---|---|---|
| R1 | a literal at a place that is not a site | `unsupported_expression` | `a string literal as a value here (a string literal is read-only static storage: it may stand as the argument for a string or range parameter, as the value of a pointer local, or be subscripted or dereferenced; a conditional's arm, a structure member, an array of pointers, a plain pointer argument, a comparison operand or any other place: M8, record 0075 item 10)` | M8 |
| R1a | in an annotation | same | `a string literal in a contract or an annotation (a literal is read in code only: M8, record 0075 items 9 and 10)` | M8 |
| R1b | in a `pure` function, a predicate or a lemma | same | `a string literal in a "pure" function, a predicate or a lemma (record 0075 item 9: M8)` | M8 |
| R1c | in a static assertion's condition | same | `a string literal in a static assertion's condition (the front end evaluates it: M8, record 0075 item 10)` | M8 |
| R2 | not program text: predefined macro, `-D`, stringizing, a paste, a range that is not quoted text | the site's tag | `a string literal that is not written out in the program's own text (a predefined macro such as __FILE__, __DATE__ or __TIME__, a macro defined on the command line, a "#" stringizing or a paste: its bytes may be facts of the translation environment: M8, record 0075 item 8)` | M8 |
| R3 | wide, UTF-16/32, `u8`, raw | the site's tag | `a wide, UTF-8 (u8), UTF-16, UTF-32 or raw string literal (M8, record 0075 item 2)` | M8 |
| R4 | converted to a pointer to another type | the site's tag | `a string literal converted to a pointer to something other than "char" or "const char" ("unsigned char *", "signed char *": -Wpointer-sign; M8, record 0075 item 10)` | M8 |
| R5 | a written conversion around a literal | the site's tag | `a string literal under a written conversion (a cast of a literal: M8, record 0075 item 10)` | M8 |
| R6 | a literal for a pointer parameter with no atom | `unsupported_expression` | `a string literal as the argument for a pointer parameter that holds no string or range atom (the callee knows nothing about it: M8, record 0075 item 10)` | M8 (D4) |
| R7 | a direct comparison with a literal | `unsupported_expression` | `a comparison with a string literal compares addresses (unspecified: -Waddress, -Wstring-compare): compare with "strcmp" (M8, record 0075 item 10)` | M8 |
| R7' | a truth test or null comparison of a literal | `array_address_null_test` | the tag's text with `of the string literal "..."` | -- (D8) |
| R8 | a literal-rooted pointer local stepped or assigned, then passed as a string | `string` | C5's text with the reason in 4.3 | M8 |
| R9 | `__func__` read as a value | `unsupported_expression` | the existing text plus `(M8, record 0075 item 8)` | M8 (was none) |
| R10 | the C++ fold of `strlen(literal)` | `unsupported_expression` | `a call of "strlen" on a string literal that the C++ front end evaluated at compile time (write the call on a pointer variable, or use C: M8, record 0075 item 10)` | M8 (D5) |

### 5.2 The F1-left sites: outcome of each

| site | text today | outcome |
|---|---|---|
| :189 (`eok_array_to_pointer` reaching `describe_operation`) | "...(a string literal: M4.6; a row ...)" | **C1**: a registered decay is read by the new hook at :27913; what still reaches :189 is an unregistered literal or a row: "(a string literal at a place item 10 does not list: M8, record 0075 item 10; a row ...)" |
| :851 `array_vtype` | "... `const` array ...: M4.6; any other: S15" | **C2** |
| :1266 `global_array_vtype` | same | **C2** |
| :1838 (contract element) | "(a string literal: M4.6; ...)" | **C1**: R1a |
| :2471-2472 (`element_base`) | "(a string literal: M4.6, ...)" | **C1**: built for a registered base; unregistered: R1b/R1c/R1 |
| :15587 `address_target` | "the address of a string literal (M4.6) or of a constant (S15)" | **stays refused** (item 10: a pointer local only); `char_reject_global_string_pointer.c` keeps `unsupported_expression @ L8`. Split by `ad.kind`: `abk_constant` -> "the address of a string literal as the initial value of a global or `static` pointer (a pointer to a literal in `program_start`: M8, record 0075 item 10)"; `abk_temporary` keeps "(S15)" (no known program reaches it) |
| :17404 `static const` local | "(... `const` array ...: M4.6; ... S15 ...)" | **C2** (a `static const char *p = "..."` meets :15587 first, `s25`) |
| :20228 `byte_argument` | "... Part C of M4.6" | **C1**: A3 |
| :24138 string argument | "... Part C of M4.6" | **C1**: A1 |

### 5.3 Pins that keep their lines and verdicts

`reject_string_constant.c` (`(int)(long)"abc"`), `reject_sizeof_string.c`, `char_reject_global_string_pointer.c` (tag and line; text split above),
`char_reject_compound_literal_string.c`, `char_reject_func_value.c`, `char_reject_macro_*` (Part A), `own_payload_reject_string.c`. [R: I ran
every rejected test of the tree that holds a quote (48 files, `rej_with_lit.txt`): the only messages that name a literal are those of 5.4 and these.]

### 5.4 Pins that change with C1

`reject_string_literal_pointer.c` (F3, pre-approved): `const char *s = "abc"; return s == 0;` becomes a verified program (B1; needs the non-null fact:
D10 (3), confirmed). `str_reject_arg_literal.c`, `str_reject_arg_literal_offset.c`: **retire with C1** (the owner's answer relayed in your
message). `tests/vlibc/negative/string_reject_string_literal_argument.c`: D7, same treatment pending the owner (a STOP until you say).
`char_reject_global_string_pointer.c`: only message and `Pins:` change.

## 6. Order of evaluation and side conditions

A literal is a constant of the unit: no effect, no memory read; `f("abc", i++)` concerns the other operands, and a string/range argument still makes the
call a range-atom call (`contract_has_atom(*f, true)`, :24198), so 0060 item 10's rows apply unchanged. `spell_range_arguments` prints the argument: the
encoder sets `LiteralAddr`'s `c_text` to the literal in C notation (escaped, cut past 24 bytes: `"abc"[i]` in a failure message).
`strict_init_arguments`/`strict_owner_arguments` see an `ElemAddr(LiteralAddr, ..)` and refuse it as any non-`&x` argument. B1 excludes `owning`,
`ref_to_uninit` and compound-literal locals.

## 7. C2: the constraints C1 must leave room for

C2 builds (record 0075 item 11) a read-only `GB_` block for a global or `static` local `const` array (a braced constant list or a string literal), read
through the same implicit atom at `write / 2` (a literal's is `write / (L + 1)`); a local `const` array is ordinary. C1 must not close:

1. **The atom, the closure and the table take a block *kind*** (literal, `GB_` constant array) and the share denominator as data (`L + 1` or `2`):
   the il-analyst's `Program::literals` should be one read-only family with a `kind`, or two lists and one closure. The encoder's only difference is
   the *names* set: C2's sites are the uses of the array's name (`K[i]`, decay, not `sizeof(K)`) in code and in annotations: for a named global the
   contract machinery already reads `g[i]` (:1830), and a read-only global in a contract needs the callee's implicit atom in its `requires`.
2. **Value rows from the initializer**, for any integer element type: `cells` holds a decimal text per element (as `ArrElem::text`, :3570), the field is
   the element's, the zero fill after a braced list (0063 item 4) is part of the cells, a string initializer reuses `string_array_elems` (:3800).
3. **The three gates** (`array_vtype` :811-851 local; `global_array_vtype` :1252-1266; `static const` local :17396) split by what the type is: a `const`
   array of integer/char elements with an initializer and a constant bound -> C2; an array of structures, pointers, rows, a `const` array member or
   compound literal -> S15 with its own text; **a `const` row parameter (`const int m[][N]`, ruling 352) keeps an S15 text of its own**
   ("a `const` row parameter: S15, ruling 352"), not the array text. C1 changes only their `M4.6` wording where it is Part C's and leaves the three sites to C2.
4. **`string_shape`**: a `const` global array passed as a string or range is a `ReadOnlyArray` root keyed on `Global::readonly` (a field C2 adds),
   tested before the writable `GlobalAddr` branch (4.1).
5. **`program_start`** order: literal blocks first, then globals in declaration order (0041 item 4); the lint pins it. `main` holds both.
6. A read of `K[i]` of a `const` array in a loop invariant or contract is the same read as code's (the atom's rows are `==` rows over cells): not foreclosed.
7. **Decay to a pointer to `const`**: the generated `T *` to `const T *` is accepted by the existing cast rule (:23690-23735); `K` of `const char K[] = "abc"`
   as a string argument uses the `ReadOnlyArray` root with the array's end and `str_fz` over the read share.

## 8. What I need of `part-c-vir.md`, N1 to N8

- **N1** `Program::add_literal(cells, where) -> LitBlock&` (ids in creation order) and `Builder::literal_addr(const LitBlock&, loc)`: an `Expr` of array type
  `char[N]` (section 2), no memory read; `ElemAddr` over it with the existing bound row against `N`; `c_text` settable; both it and `GlobalAddr`-of-array are
  "named arrays" for `element_base`.
- **N2** The fact `LiteralAddr(b) == loc(block_of(..), offset_of(..))` as a hypothesis in `program_start`'s `ensures` and each holder's `requires`; with
  `loc_nonnull` (prelude.cpp:218) it gives non-null (D10 (3)).
- **N3** `StrRoot::Literal` and `StrArg::offset`; the lowering **asserts** the bound argument equals the literal's address at that offset, then uses the
  constant ghost `Z(offset) - offset` from the bytes.
- **N4** Holders computed in the VIR (section 3), or `Builder::literal_atom` plus an extracted closure; a `noreturn` holder gets no `ensures` atom; the entry gets none.
- **N5** `check.cpp` backstops: a `LiteralAddr` in a `pure` function, predicate, lemma, contract or annotation; a `StrArg` with kind `Literal` whose root is not a
  `LiteralAddr` or whose offset is outside `0 .. N`.
- **N6** A unit with no literal prints today's Viper byte for byte; a unit with literals prints `program_start` whether or not it has `main` (the il-analyst decides).
- **N7** A store through a literal pointer is `permission` (no share at write); "writes to a string literal" is an addition to that permission text when the unit
  holds literal blocks (the encoder cannot see through a pointer).
- **N8** A literal for an owned string atom or an `owns_range` atom needs nothing: the exhale at the call fails.

## 9. Size and order of the build

All in `src/backend/encode.cpp` (`include/cerastes.h`, the driver and `diagnostics.def` untouched; `src/vir`/`src/viper` first for the types):

| piece | lines |
|---|---|
| `literal_is_program_text` + decoder + `string_node_of` (beside :3681) | ~170 |
| `literal_pointer`, `allow_literal`, `literal_context_ok`, `LiteralPointer` | ~110 |
| `lit_blocks_`, `literal_value` (build the node, `c_text`) | ~80 |
| hooks: `constant()`, array-to-pointer, `element_base`, `indirect_read`, `pointer_offset` | ~90 |
| sites: `call()` arguments, `byte_argument`, `initializer()`, assignment, `return` (D3) | ~110 |
| `string_shape` Literal branch, `string_arguments`, `settle_string_params` | ~70 |
| refusal texts (R1 to R10, the F1-left sites, :189, :1838, :2471) | ~60 |
| `cx_.in_static_assertion` flag | ~10 |
| D3, D4, D5, D8 as decided | ~40 |

About 700 to 800 lines. **Before the lowering is in** (the il-analyst's types and Builder declarations are needed to compile; no Silicon): every refusal
(R1 to R10, the F1-left texts, D5, D8), the identification (1.3, 1.4) probed through a temporary hook `--cerastes_verify_selftest=literal_report` that I would
add and remove (prints block key, bytes, offset per identified literal), the numbering and its determinism, and the regeneration compare (programs with only
non-value literals keep their Viper). Needing the lowering: every accepted program's Viper and verdicts (`lit_*` verifies, the `permission` writes,
`lit_overlap_*`, `lit_equal_addr_*`). Order after the go file: (1) il-analyst's `vir.h`/`Builder` and `check.cpp`; (2) my identification, sites,
refusals, table (hook probes); (3) `lower.cpp` + lint; (4) Silicon over `tests/memory/lit_*`; (5) Audit C.

## 10. Deviations from the plan's section 1

D1 (a soundness change to the record's item 8), D2 (a lifted refusal; owner), D3 (`return`), D4 (a plain pointer argument), D5 (C++ `strlen`), D6 (annotations),
D7 (a pin the plan's F3 omits), D8 (null tests of a literal), D9 (UCN), D10 (`&"abc"[n]`, answered). Not built, refused and pinned, home as in 5.1: a literal in a
conditional, a structure, an array of pointers, a global or `static` pointer, a comparison; a walking pointer tied to a literal passed as a string; `unsigned char`
views; every wide and UTF literal; `__func__`; `sizeof("abc")` and `(long)"abc"` (their pins keep their lines).
