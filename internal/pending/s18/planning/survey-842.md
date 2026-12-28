# Survey of S18 Part H (question 842), Opus, read-only, on s14 at 813b96edfc

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

# S18 Part 1 survey (question 842 (b))

Everything is read from W (s14 at `813b96edfc`); I ran no program. E = `src/backend/encode.cpp`, MC = `src/backend/macro_channel.cpp`, IQ = `src/backend/il_query.cpp`.

**Main result:** the macro half can be built at the old pin. `MACRO_INVOCATION_TREE_IN_IL=1` is already set (`cmake/EdgFrontEnd.cmake:81`), and MC already reads the records. The fork's events would not help.

## 1. Today's rule

**Which contracts count** (E:11805-11810):
- any function type's contract
- any function without a verified body
- any function with a body whose linkage is not internal, `::main` apart

The file does not matter here. Position is judged per name:
- `written_in_primary` (E:10960) needs both `seq` and `orig_seq` in the primary file.
- `declared_in_primary` (E:10966) needs either one.

The walk runs last, and only if nothing else was reported (E:11650, 52365). Every refusal has the tag `unsupported_annotation`.

| Entity in a header's contract | (i) `static` in the header | (ii) in the `.c` above the include |
|---|---|---|
| variable | refused, `contract_variable` 11170 | refused |
| ordinary function | refused, `contract_function` 11246 | refused if internal linkage |
| pure/spec function | accepted, body entered | refused if its body is in the primary (11255), above or below the include |
| enumerator | accepted | refused, `contract_constant` 11315 |
| `const` scalar, element of a `const` integer array | accepted | refused (11191-11207), **unless its linkage is external** (early return, 11179) |
| macro | – | **not refused**, unless its expansion names a private entity |
| struct, union, enum type | accepted | **not refused** ("A class type is not entered", 11427) |
| typedef, `using`, contract type | accepted | **not refused**; `contract_type` steps through typerefs, and only `typeof`/`decltype` operands are read |
| template | instance judged as a function; class arguments not visited | the same (inferred) |
| default argument of a spec call | names in it are walked | refused, `contract_default_arguments` 11558 |
| array bound | names in it are walked | an enumerator is refused; a macro literal is not |

**Left for (b)** (record 0076 line 191 lists the same):
1. macros
2. types and tags
3. typedefs, `using`, contract types
4. namespace aliases and using-declarations
5. C++ constants with external linkage (`inline constexpr`, static data members)
6. indirect use: a header constant, enumerator or structure built from the `.c` file's constant

## 2. Macros

**What exists at the old pin:**
- **Positions.** `seq` is the top-level invocation, `orig_seq` is where the token's text was written (`basics.h:896-937`). So the literal from `#define N 3` has `seq` in the header and `orig_seq` in the `.c`.
- **Macro entries.** `a_macro` has `decl_position`, `is_undef` and `is_command_line_definition` (`il_def.h:17456`).
- **Invocation records.** There is one per expansion performed, erasing ones included, with the macro, its parent, `start` and `end` (`il_def.h:17505`). Readers: `root_of` (MC:768), `report_program_macros_in_protected_files` (MC:627), `report_config_macro_reads` (MC:1045).

**What does not help:**
- `two_readings.cpp` compares preprocessed tokens and has no macro origin.
- The fork's events cover only `__COUNTER__`, pragma operators and attributes (pin-move plan, V.4), not ordinary expansions.

**Options, cheapest first:**
- **A. A position test in `contract_expr`** (`seq` outside the primary, `orig_seq` inside). A few lines, but not fail-closed: it misses macros that expand to an operator or to nothing.
- **B. The invocation records (recommended).** Refuse a record when its macro's `#define` is in the primary and its root lies in a header contract.
  - Use roots, not parents: `m5b.md:335` says parents can omit a macro, while roots were right wherever checked.
  - For a `CERASTES_*` contract, the root record's `start`..`end` is the range. For a hand-written `[[cerastes::…]]`, the attribute group has an `end_position` (`attribute.c:4471`); probe this first.
- **C. A text scan** (`pp_identifiers` over the header against the primary's macro names). It is needed only for `#ifdef N` around a contract, which leaves no record. `#if N` does leave one.

**Choices for the plan:**
- **`#if`/`#ifdef` around a contract.** The owner's "common way of configuring a header" suggests refusing it; B alone does not catch `#ifdef`.
- **`-DN=3`.** The `.c` file does not define it. The page lists it as a separate gap; B can include it at no cost.
- **Indirect use.** B limited to contract ranges misses `static const int CAP = N;` in the header. Either add the ranges of the entities reached, or refuse any expansion of a primary macro in a header that carries contracts (wider than his words).

## 3. Subtle points

- **Header macro whose text uses the `.c` file's things.** An entity is already judged correctly, since both its positions are in the header. A macro inside a macro is not seen today; B catches it through the root. If a system header's macro does this, `program_macro_in_system_file` already refuses it.
- **Conditional include.** Neither today's code nor B touches it.
- **A contract written in the `.c` on a header's function.** Covered: every declaration's attributes are walked (11762-11775). It may name the `.c` file's own `static` (the gap stated on the page) but not the header's (test `static_header_named_here.c`).
- **A header macro that writes the whole contract into the `.c`** (`static_header_macro.c`). The root is in the primary, but the nested record's `start` is in the header. The plan must say which decides; 841 counts either position outside as outside.

## 4. Corpus

- There are 88 headers under `tests`, and 54 carry contracts. The doc examples have none of their own; two include `tests/scalar/headers/sysroute_free.h`.
- **I expect 0 `verified` or `error` tests to flip.** Method: word match of the names each direct includer defines above the include against the header's text. Nested includes were not followed.
- Every hit is already a `rejected` test in `tests/memory/negative/`:
  - `static_header_named_by_macro.c` (the only macro)
  - `static_header_array_bound.c`, `_constant_above.c`, `_constant_above_const.c`, `_element_above.c`, `_owning_count.c`
  - `static_header_spec_constant.c`, `_declared_above.c`, `_sizeof_type.c`, `_default_argument.cpp`
- `static_header_named_by_macro.c` expects L7, the `#define`. Run the macro check after the 841 walk so its line stays.
- **vlibc** has only include guards and `#ifdef __cplusplus`. Its contracts are not exempt from 841. A program macro expanded in its text is already refused (`program_macro_in_system_file`), except in `#if` lines. So (b) refuses no feature macro there.

## 5. Functions to edit, and overlaps

| S18 edits | S15 | Pin move |
|---|---|---|
| E `contract_variable` (constants before the linkage return) | **session 2, probably** | no |
| E `contract_type`, `contract_expr`, `contract_constant`, `reject_private_names`, `walk_contract_attribute` | not named | no |
| MC: a new reporter beside `report_config_macro_reads` | no | **same file** (edg-backend-V) |
| E:52855-52880, last gates (one call) | no | **near**: the pragma filter just above (edg-backend-G) |
| IQ `collect_entry` (243-260): secondary declarations of types, today routines and variables only | not named | not named |
| `verifying.adoc` 1713-1719 | not checked | page edits, section not checked |

- **"The private-name exemption"** is not defined in S15's plan. I infer it is the `named_` branch of `contract_variable` (E:11191-11209), because record 0078 item 4 says 841 covers a header's `static const` "once it has an address". That is inside the functions above.
- **`mention_use`** (E:22359) belongs to question 834's scan, not 841's.
- S15's uncommitted `encode.cpp` changes touch nothing between 10900 and 11830.

## 6. Slips met (from reading, not run)

**a. A type of the `.c` file.** This is legal C, so no language rule excuses it:
```c
// h.h
int size(void) CERASTES_ENSURES(r, r == (int)sizeof(struct s));
// a.c, above the include      // b.c
struct s { char c[4]; };       struct s { char c[8]; };
```
**b. A typedef:** `typedef unsigned char T;` against `typedef int T;`, with `r == (T)n` in the header.

**c. An external C++ constant** (breaks the one-definition rule; in the record):
```cpp
inline constexpr int limit = 1;   // 2 in b.cpp
#include "h.h"                    // ensures r == limit
```
`struct cfg { static constexpr int n = 1; };` with `r == cfg::n` passes the same way. An enumerator in its place is refused.

**d. Indirect use:** the header has `enum { CAP = N };` and its contract names `CAP`; each `.c` has its own `enum { N = … };`. `CAP` is declared in the header, so nothing is refused.

**e. `#undef`** (not in the record): a header has both `enum { N = 1 };` and `#define N 2`, and one `.c` writes `#undef N` before including the header with the contract. No macro of the `.c` is expanded, so B misses it. The `is_undef` entries show it.

**Risk for the type rule:** the opaque-type pattern (`struct s;` in the header, defined in the `.c` after the include) must stay accepted. Compare the definition's place with the contract's, or count only uses that need the complete type. I did not establish which `decl_position` EDG gives a structure completed later; it needs an IL probe.

One of my commands contained a stray `cd /dev/null`; it cannot succeed (not a directory), and I used absolute paths throughout.
