# IL evidence for S15 Parts A and Z (il-analyst-i, briefing 1; 2026-12-27 14:07Z to 14:22Z)

Paths: `A = build/s15/s3/il-analyst-i` (probes `A/probes/`, outputs `A/out/`). Front end: copies of `build/cerastes-fe` and `build/cerastes` built 2026-12-26 19:57 (before `main` moved to `fceea164a0`; EDG pin `9a224d16f2` unchanged; `git diff 1d95a36f9e fceea164a0` does not touch the functions cited; line numbers are `fceea164a0`'s).
Tools: `A/fe.sh` (the stock script over my binary), `A/gdbt.sh` (gdb: each variable's type structure and `f_get_type_qualifiers`), `A/gdbe.sh` (gdb: statement expressions, constants with their kept original), `A/sexp.py` (one line per expression; `FOLDED[value <= original]` = a constant that keeps `expr`), `A/wlit.py` (gdb: calls `Encoder::literal_is_program_text`). "Verify" = `cerastes verify --cerastes_verify_selftest=silicon_timeout` (no Silicon; "Silicon did not finish" = accepted up to Viper).
`[R]` = output of this session; `[I]` = inferred.

## Surprises (read first)
1. **C: a `const` row parameter cannot take a non-`const` matrix.** `a1(M)` with `int a1(const int m[][3])`, `int M[2][3]` is `error #167-D` in verify (`probes/C/w2.c`); EDG C23 itself only warns (`out/C_c23.walk`, L12-L15: `M` and `int (*p)[3]`, all four spellings), and `verify_main.cpp:657` raises 167 (record 0032 item 3). gcc-16 (c17, c23) and clang-21 are silent. C++ accepts it (no diagnostic). What passes in C today: a `const` matrix, a `const int (*)[3]`, or a written `(const int (*)[3])M` [R: `probes/C/w3.c`: the only error is the third argument, which casts to `int (*)[3]`]. C11/C17 are refused outright by `cerastes-fe` ("C before C23 is not supported").
2. **`const A3 a` (typedef of a non-`const` array, `const` on the declarator) is ALREADY accepted**, local and static, C and C++, also `const U u` with `using U = int[3]` and `constexpr A3 a` [R: verify `probes/gate/a.c`, `la.c`, `la.cpp`, `lb.cpp`; `a.vpr` holds it at `write / 2`]. EDG dissolves the typeref (`out/T_a.c.txt:6` `a: arr[3] of {const int}`). Refused today are only forms where a typeref survives: `CRow r` (typedef/using already `const`), `typeof(a)`, `decltype(a)`.
3. **A matrix says "not `const`" to both predicates** (`const int M[2][3]`, `const Row R[2]`, `typeof(M)`, `decltype(M)`, locals): `f_get_type_qualifiers(v->type,TRUE)` and `(elem,TRUE)` are both empty; except `constexpr`, which says `const` by `is_constexpr`. The test that sees every array depth: `f_get_type_qualifiers(v->type, FALSE) & TQ_CONST` (its second argument is `top_level`; `types.c:4507-4542` then loops through typerefs AND arrays, stops at pointers and classes) [R: every `q(v,FALSE)` below; negatives `const int *pc[2]`, `typedef const int *CIP; CIP pcv[2]` and `const int (*pa)[3]` give nothing, `out/T_neg.c.txt`].
4. **C folds more than gcc allows.** `case M[1][2]`, `B[0]`, `En[0]`, `s.rows[1][0]` and `enum { K = M[1][2] }` are accepted by EDG C (value folded, original kept) and rejected by gcc-16 ("case label does not reduce to an integer constant"; clang-21 accepts). `case B[0]` on `const int B[2]` already reaches Silicon today (`probes/B/cs2.c`). A pointer element `Q[0]` folds to `&g` in plain C code, and `Q[0] == &g` to `1`.
5. **The subobject path of a row address is not one entry per dimension.** `&M[1][2]`: offset 20 bytes always, path `[+1,+2]` in expressions, `[+3]` in C initializers (`out/B_d_c.sum:83`), `[+5]` under `constexpr`; `M[1]` is `[+1]` or `[+3]` (`constexpr`). Use the byte offset or the kept original, never the path's shape.
6. **The written-literal test says `sizeof MSG` yes and `sizeof(MSG)` no** for the program's `#define MSG "abc"` (`probes/D/m.c`: `true` origpos in the `#define`, `false` origpos at the use). A value site `p = MSG` is accepted today. So item 8 with that test alone refuses `sizeof(MSG)` (fail closed).
7. **A local array bound `char a[sizeof("abc")]` is accepted today:** its `bound_constant->expr` is `sizeof(char[4])`, a TYPE operand, the literal is gone (`probes/D/b1.c`, `b1.cpp`). The same accepts `char a[sizeof(__FILE__)]` (`u4.c`: `sizeof(char[101])`, a fact of how the path is written; older than S15). Typedef, member and file-scope bounds keep the literal operand and are refused (`b2.c`, `b3.c`).
8. **`__PRETTY_FUNCTION__` has another size in EDG than in g++** (C++ `U f_pretty()`: EDG 25, g++ 14). Its operand is a variable `<anon>`, not a literal; refused today, also as a local bound (`u3.cpp`). It must stay out of item 8.

## A. Declarations
`q1` = `q(v,TRUE)`, `qe` = `q(elem,TRUE)`, `qA` = `q(v,FALSE)`. `obj` = `is_const_object` (`encode.cpp:19974`: q1 or `constexpr`). `arr` = `is_const_array_object` (19979: skipped type is an array and (q1|qe or `constexpr`)); `const_array_gate` (1014) computes the same `is_const`. Lines: `out/T_a.c.txt` / `T_a.cpp.txt` (C and C++ give the same types).

| form | `v->type` (skeleton) | qe | qA | obj / arr today | verify today |
|---|---|---|---|---|---|
| `const struct P T[4]` (C:2) | arr of {const -> struct P} | const | const | no / **yes** | refused: array of structures |
| `const int M[2][3]` (C:3) | arr of {arr of {const int}} | - | const | no / **no** | refused by the row recursion |
| `const Row R[2]` (C:4; `Row = int[3]`) | same as M (typedef gone) | - | const | no / **no** | same |
| `CRow r` (C:5; `CRow = const int[3]`), `using URow` (Cpp:9) | typeref(name) -> arr of {const int} | const | const | no / yes | refused: through a typedef |
| `const A3 a`, `const PRow pr` (C:6, Cpp:10) | arr of {const int} (no typeref) | const | const | no / yes | **accepted** |
| `typeof(a)`, `decltype(a)` (C:7, Cpp:11) | typeref() -> arr of {const int} | const | const | no / yes | refused: through a typedef (`probes/gate/ta.c`, `da.cpp`) |
| `typeof(M)`, `decltype(M)` (C:8, Cpp:12) | typeref() -> arr of arr | - | const | no / **no** | row recursion (`probes/gate/tm.c`) |
| `static const struct P Z[3];` (C:9) | arr of {const struct P}, `initk_none`, `sc_static` | const | const | no / yes | refused: structures |
| `int *const Q[2] = {&g, 0}` (C:10) | arr of {const -> ptr to int} | const | const | no / yes | refused: pointers |
| `const IP q[2]` (C:11) | arr of {const -> typeref(IP) -> ptr} | const | const | no / yes | refused: pointers |
| `const bool B[2]`, `const enum E En[2]` (C:12,13) | arr of {const -> bool / E} | const | const | no / yes | refused: bool/enum |
| `const struct S s` (C:14) | typeref(const) -> struct S | - | const | **yes** / no | structure path (member types are not `const`) |
| `constexpr int CM[2][3]` (Cpp:5), local `cm` (Cpp:38) | arr of arr of {const int}, `is_constexpr` | - | const | yes / **yes** | refused: "an array of arrays, a matrix" (`probes/gate/cm.cpp`) |
| `constexpr` 1-D / struct array (Cpp:3) | element `const`; `declared_type` LACKS it | const | const | yes / yes | by element kind |

- C++: a namespace-scope `const` array is `sc_static`; `extern const int ex[3];` is `sc_extern`, `initk_none`. No initializer: C++ error `const variable "Z" requires an initializer` (structures, rows and `int` alike); C allows `const int zz[3];` (external) and `static const`.
- Initializer constants (`out/a.c.txt` via `dump.py`): `ck_aggregate` nested per dimension/member; a pointer element is `ck_address abk_variable` with `expr` (`&g`) or `ck_integer 0` with a cast `expr`; an enum element keeps an `expr` (cast of the enumerator).
- **Automatic locals** (table T-I; `out/a.c.f.txt`, `T_a.c.txt:19-34`): every one with an initializer is `initk_dynamic`, constant or not, `constexpr` too: one `stmk_decl` then one `stmk_init` per declarator, with ONE dynamic init (`dik_constant` when all constant: `lr`, `lq`, `lq2`, `one`, `lt3 = {0}`, `lm2 = {0}`; else `dik_nonconstant_aggregate`: `lt`, `lm`, `lcr`, `lb`, `le`, `ls`, `zf`, `cp1`, `lt2 = {one, {n}}`). No initializer: `stmk_decl` only, `initk_none` (`ni`, `nt`). Static locals: `initk_none` (C) or `initk_function_local` (`sm`, C++ `sl = {}`).

## B. What the front end folds
"code" = assignment, comparison, `if` condition in a function body; "linit" = automatic initializer; "const ctx" = `case`, enumerator (file-scope/static initializer in C). Every folded constant keeps its original (`expr`). `out/B_c.sum`, `B_cpp_const.sum`, `B_cpp_constexpr.sum`, `B_f.sum`.

Element values:

| shape | C code | C linit | C case/enum/static init | C++ `const` code, linit | C++ `constexpr` code | `constexpr` linit, case | contracts |
|---|---|---|---|---|---|---|---|
| `T[1].x`, `s.arr[1].x` | no | no (only the decay) | error | no | **folded** (`B_cpp_constexpr.sum:8,110`) | folded | folded only `constexpr` (:17,119) |
| `M[1][2]`, `B[0]`, `En[0]`, `s.rows[1][0]` | no | **folded** (`B_c.sum:32`) | **accepted, folded** (gcc: error) | no (case/enum: error) | no (:25) | folded | no |
| `s.w[1]`, `s.b[0]`, `s.e[0]` (member arrays of a `const` struct, C) | no | **folded** (`B_f.sum`) | `case s.w[1]`: error | not probed | not probed | not probed | not probed |
| `Q[0]`, `s.p[0]` (pointer element) | **folded to `&g`** (`B_c.sum:59,61`) | folded | not probed | no (`B_cpp_const.sum:59`) | **folded** | folded | no (`B_c.sum:68`) |
| `*Q[0]` | never (the address under it may be) | | error | error | error as case | error as case | no |

`s.x` (scalar member) was not folded in C code (`B_f.sum` `mem`, `cmpx`). A file-scope `int gi = M[1][2];` is `initk_dynamic` in C++ `const`, `initk_static` with `expr` under `constexpr` (`out/gbl_cpp.gdb`, `gbl_cx.gdb`). Array bounds `[(int)(X)]` in a function are accepted in every mode (a VLA where X is no constant).

**Decays and addresses** (`T`, `M`, `M[1]`, `&M[1]`, `&M[1][2]`, `&T[1]`, `&T[1].x`, `s.rows`, `s.rows[1]`, `s.arr`, `&s.arr[1].x`, `B`, `Q`, `En`): in code (argument, assignment, comparison) and in initializers, C, C++ `const` and `constexpr`: **always** `ck_address abk_variable` of the whole object, byte offset + subobject path, original kept (`out/B_d_const.c.gdb`, `B_g_*`). Offsets: `M[1]` 12, `&T[1]` 8 `[+1]`, `&T[1].x` 8 `[+1,.x]`, `s.rows[1]` 12 `[.rows,+1]`, `s.arr` 24 `[.arr]`, `&s.arr[1].x` 32 `[.arr,+1,.x]`.
**In contracts (`requires`, `check`): never folded**; the written nodes stand (`out/B_e_*.gdb`).

For the encoder: one value reader per element (the leaf's own, never the constant's, `kept_constant` first); one address reader that accepts the constant with its kept original, and the unfolded tree in contracts.

## C. The `const` row parameter
| parameter | type in the IL (`probes/C/p.c`, `gdbt.sh`) |
|---|---|
| `const int m[][3]`, `const int (*m)[3]`, `const Row *m` | ptr to arr[3] of {const int} (no typeref) |
| `CRow *m`, `const Row` typedef'd `CRow2 m[]` | ptr to typeref(name) -> arr[3] of {const int} |

`qA` of the parameter itself is empty (the pointer is not `const`; `FALSE` stops at pointers): read the pointee.

| argument to a `const` row parameter | call's argument node, C and C++ (`out/C.gdb`, `Cd.gdb`, `C.il`) |
|---|---|
| `K` (declared `const int[2][3]`) | constant `&K`, original `array_to_pointer(K)`, **no cast** |
| `M` (not `const`) | constant `&M`, original `eok_cast` (compiler generated) over `array_to_pointer(M)` |
| `int (*p)[3]` | `eok_cast` (compiler generated) over `var p` |
| `const int (*cp)[3]` | `var cp` |

Diagnostics: non-`const` to `const`: C `#167` (an error in verify), C++ none. `const` to `int (*)[3]`: C `#167` (error in verify), C++ error, gcc/clang warn. Initializer `const int (*q)[3] = M;`: C EDG warns (`L17`), verify says `error #144-D` (`probes/gate/iq.c`), C++ silent, gcc/clang silent.

## D. `sizeof` of a string
The operand is an `enk_constant` of a `ck_string`: `length` = BYTES with the terminator (`L"abc"` 16), `value` = the bytes, `character_kind`, `literal_kind`, `func_name_tok`. The `sizeof` is itself a folded constant (`expr` = `enk_sizeof`). The written-literal test is `Encoder::literal_is_program_text(node->expr_range.start, .end, constant)` (`encode.cpp:4761`, record 0075 item 10 (d)); results below called on the operand (`out/WL_d.c.txt`, `WL_d.cpp.txt`; probes `probes/D/d.c`, `d.cpp`). Values: EDG = gcc-16 = clang-21 = g++-16 = clang++-21 for every literal form (run program `A/cc/`).

| operand | value C / C++ | literal node directly? | written-literal test | verify today |
|---|---|---|---|---|
| `"abc"`, `("abc")`, no parentheses, `"ab" "c"` | 4 | yes | true | refused `unsupported_type` |
| `""`, `"a\0b"` | 1, 4 | yes | true | refused |
| `L`, `u`, `U` (`"abc"`) | 16, 8, 16 | yes | false | refused |
| `u8"abc"` | 4 | yes; **C: kind ordinary `char`**, C++: `char8_t` | false (by its text only) | refused |
| `R"(abc)"` (C++) | 4 | yes | false | refused |
| `__func__`, `__FUNCTION__`, `__PRETTY_FUNCTION__` | by name | **no** (variable `<anon>`) | n/a | refused |
| `__FILE__`, `__DATE__` | path, 12 | yes | false | refused |
| `sizeof(MSG)` / `sizeof MSG` | 4 | yes | **false / true** | refused |
| `sizeof(M2)`, `sizeof(FMSG("c"))`, `sizeof(STR(abc))` | 4 | yes | false | refused |
| `&"abc"` | 8 | no (`address_of`) | n/a | refused |
| `*"abc"`, `"abc"[0]`, `"abc" + 1` | 1, 1, 8 | no | n/a | **accepted** |
| `char[4]` | 4 | type operand | n/a | **accepted** |
| `(char[4]){"abc"}`, `(char[]){..}` (C) | 4 | no (`enk_temp_init`) | n/a | refused |

Positions: argument, comparison, `requires`, `ensures`, `check`, `case`, file-scope bound, `_Static_assert`: the literal operand is there; all refused today (`_Static_assert` by its own path: "an array type; decision 0024 item 6"). Local array bound: accepted today through a type operand (surprise 7). Item 8 therefore needs: the literal node DIRECTLY under `sizeof` (never "a literal somewhere under it"), then the test.

## Not done
Not probed: `volatile`/`_Atomic` elements beyond the qualifier walk; rows of structures; folding of C++ member arrays of a `const` structure; address folding of `__func__`.
