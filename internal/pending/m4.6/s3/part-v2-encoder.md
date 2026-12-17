# V2 encoder and driver design: vlibc's own sources verified (record 0075 item 15)

Author: edg-backend-v2, 2026-12-16. Marks: [R] read in code or output produced this session (file:line or command), [I] inferred, [B] to confirm when built.
Tree read: the m4.6 worktree as it was read (base `31ca9b27` + the uncommitted 597 lift + V1's shape (B) and `restrict`); the working tree keeps moving (V1b builds in it), so the line numbers of `encode.cpp` are approximate (`~`) and the function names are the reference.
No `src/` edit has been made. Probes: `build/m4.6/s3/edg-backend-v2/p/` (`run.sh` = the FROZEN `frozen/v1-vlibc/cerastes` through the regeneration hook, no Silicon;
`gen.py` = user-code analogues of vlibc's `src/string.c`; the clone's working tree is the `m4.6-v` branch with the vlibc-owner's loop annotations in progress).

## 0. Outcome in eight lines

1. **Path rule:** a *vlibc source file* is a file whose **physical canonical path** (`realpath` of the file EDG read, never a `#line` name) lies strictly under the canonical `<vlibc>/src`, where `<vlibc>` is
   the tree the build reads (`CERASTES_VLIBC_DIR`: the pinned `third_party/vlibc` or `CERASTES_VLIBC_SRC`'s), compiled in as a path like `CERASTES_TOOL_VLIBC_INCLUDE_DIR`; the unit must be C.
   Decided per **definition** (the position of its declarator and of its body), in `il_query` with the library-file pattern. One new compiled-in path, no new EDG argument.
2. **The exemption is exactly one clause of one rule:** `check_reserved_library`'s "define it" (encode.cpp ~29588-29608) does not fire for a definition that passes `vlibc_source_definition(r)` (the path rule, C, a `vlibc_` own name,
   external linkage, a body). Everything else about a reserved name stays: a contract or marker the source writes is refused as before; a standard name (`strlen`) is never exempt; a definition anywhere else is refused as before.
3. **What the definition is verified against** is the header's contract, by the same integrity checks that make a bodiless declaration trusted (tag on the line above, name, class, contract text intact), run on the definition
   too: `lib_trust(r)` gains a `defined` variant (has, ok, decl, reason set; the body is allowed) instead of returning early at `verified_body(r) != nullptr` for this one case. The header must supply at least one contract
   clause and the source none of its own (an identical repeat leaves no trace in the IL: probe `rep1.c`; a different one is EDG's #3607: probe `rep2.c`).
4. **`void *` parameters of a definition** are read as `Ptr(char)` by the V1 hook (`byte_vtype`, shape (B) recognized for a definition too), and in the body a byte parameter is read only in two places: the operand of **one conversion to a pointer to plain `char`**
   (the parameter's pointee qualifiers, `const` may be added), and a `return` operand (a `void *` result is returned as the parameter, or as a `char *` converted to `void *`). Every other read is `byte_range`. Three small pieces in
   `variable()`, `pointer_conversion()` and `return_statement()`, same pattern as V1's `byte_call_ok`.
5. **The six bodies meet nothing else:** the user-code analogues of all six (names changed, `char *` parameters, the vlibc-owner's work-in-progress annotations) are accepted by today's encoder (all six reach Silicon: hook exit 3); the
   committed (unannotated) bodies are refused only for `missing_decreases` at their loops. The real `src/string.c` today gets exactly six `annotation_reserved_library` at the six definitions and nothing else. [R: section 4]
6. **Test include:** a test under `tests/vlibc/` reads the real source with `#include <../src/string.c>`: resolved through the driver's own `--sys_include=<vlibc>/include` (`<vlibc>/include/../src/string.c`), so it follows
   `CERASTES_VLIBC_SRC` with **no new search directory and no new option** [R: `inc1.c`, `inc1.cpp` resolve]. Cost: EDG flags a file found through a `--sys_include` directory as system (its relaxations apply: warnings dropped,
   discretionary errors not counted); the answer is the check the headers already have, extended to the sources (section 1.5).
7. **Self-test option** for the twins: `--cerastes_verify_selftest=vlibc_source_fixture`, **additive** (it does not replace the hook, so `regen_vpr.py`'s `silicon_timeout` and a test's `verify-options:` coexist), reading **one
   compiled-in directory** (`<cerastes>/tests/vlibc/negative`) as a second vlibc source directory, and refusing (exit 2) any file whose own directory is not that one. It names no path, so a user who passes it gains nothing
   (they can only name cerastes's own test files); section 3 gives the argument.
8. **Nothing in `check.cpp`, `lower.cpp` or VIR** (a defined function over `Ptr(char)` formals is an ordinary verified function; the analogues pass `check_program` and the lowering). About 350 lines of C++ in total
   (section 6). V1's code is touched at four places (`pointer_conversion`, the run loop's recognition block, `recognize_heap_shape`'s dispatch, `read_marker`'s `lib`): V2's code waits for V1's audit fixes.

## 1. The path rule (question 1 of the briefing)

### 1.1 Where it is decided

- **`VerifyConfig::vlibc_source_dirs`** (`verify_config.h`): canonical directories; the driver fills it with `canonical_path(CERASTES_TOOL_VLIBC_SOURCE_DIR)` (= `${CERASTES_VLIBC_DIR}/src`, one line in `tool_paths.h.in` and
  `src/driver/CMakeLists.txt` beside `CERASTES_VLIBC_INCLUDE_DIR`); an empty or missing directory gives an empty list (no file is a vlibc source file). The self-test option adds the fixed fixture directory (section 3).
- **A pure function** `is_vlibc_source_file(const std::vector<std::string>& dirs, const std::string& path)` beside `is_library_file` (`verify_config.cpp:111-126`: canonicalize, `path_is_under` per directory: whole components, strictly below).
  Unit-testable without a front end in `cerastes --selftest` (`src/driver/selftest.cpp`) with temporary directories, symlinks and `..`.
- **`seq_in_vlibc_source_file(seq)` / `in_vlibc_source_file(p)`** in `il_query.{h,cpp}`, a copy of `seq_in_library_file` (il_query.cpp ~153-177): `physical_file(seq)` (`conv_seq_to_physical_file_and_line`: the file EDG read,
  whatever `#line` made of its name), `full_name`, one cached answer per file record. False outside a verify run, for seq 0 and for an unplaceable file (fail closed: a file that cannot be placed is never a source).
- A vlibc source file is **still a verified file and never a system file** (it is under neither the platform's directories nor `library_dirs`; `is_system_file` unchanged) and **not a library file** (`library_dirs` unchanged), so
  every rule that is keyed on `written_by_program` (a contract or marker the program writes, an asm label, a weak declaration) applies to it as to user code. `written_by_program` (encode.cpp, a `static` helper near `redirection`) is NOT changed.

### 1.2 The definition site (the one new predicate in the encoder)

`bool vlibc_source_definition(a_routine_ptr r)`, a pure test of the IL, true exactly when ALL hold (each a separate positive condition):

1. `verified_body(r) != nullptr` and the body's position `bs->assoc_block->position` AND `r->source_corresp.decl_position` are in a vlibc source file (both are positions of the definition as written; EDG gives a macro-expanded
   definition the position of the use);
2. `il_header.source_language == sl_C` (libvlibc is compiled as C);
3. `is_library_routine(r)` (`is_library_routine`: reserved name, no class member, no template, `name_linkage == nlk_external`), which excludes `static` (the existing `static` rule at 29341 fires first) and C++ linkage;
4. `vlibc_own_name(name)`: the generated list says the name is paired with a standard name (`vlibc_strlen`, paired `strlen`). **A standard name is never exempt** (0048 item 5: vlibc's `src/` defines only `vlibc_` names); `vlibc_realloc`
   and the other names declared with no contract are not in the list at all (`is_library_routine` false: ordinary functions, unchanged);
5. not `inline` and not `static` (`has_internal_linkage_or_inline(r)` false): an inline definition provides no external definition to verify against a contract another unit trusts.

Used at two places only: `check_reserved_library` (skips the "define it" clause, nothing else) and `lib_trust` (the `defined` variant). A definition that fails 1 to 5 keeps today's refusal; the message gains a clause where the cause is known:

| case | result | message (tag `annotation_reserved_library`) |
|---|---|---|
| a vlibc source file, C++ unit | today's refusal | today's text + " (a vlibc source file is verified only as C: libvlibc is compiled as C; decision 0075 item 15)" |
| a vlibc source file, C, a standard name (`strlen`) | today's refusal | today's text (`is a function of the C library ... cannot define it`) |
| any other file (user file, user header, `src/string.c` of a user tree) | today's refusal | unchanged |
| a vlibc source, C, own name, `inline`/`static` | today's refusal / the `static` rule | unchanged |

### 1.3 Positive identification: attacks and how each ends [R for the code facts, I for the cases]

| attack | what happens |
|---|---|
| a user file named `src/string.c` in a user tree | its canonical path is not under `<vlibc>/src`: not a source; the definition is refused as today |
| a symlink in the user's tree pointing at `<vlibc>/src/string.c` | `realpath` resolves it: it IS the real file; verifying it is verifying vlibc's source (legitimate, nothing to refuse) |
| a symlink inside `<vlibc>/src` pointing at a user file | resolves outside `<vlibc>/src`: not a source |
| `..`, `.`, double slashes, a relative `-I` | canonical path removes them |
| `#line 1 "<vlibc>/src/string.c"` in a user file | the position's physical file is still the user's (`il_query.cpp`'s `physical_path`/`physical_file` use the physical file); and `reject_line_directives_pass` (encode.cpp ~42483) rejects the `#line` in every verified file (a user file, a vlibc source file) |
| a copy of vlibc's file anywhere else | not under `<vlibc>/src`: refused as a user definition |
| a user header included from a vlibc source defining a `vlibc_` name | the definition's own position is the header's: not a source: refused (the rule is per definition, not per unit) |
| a user macro (`-D`, or a `#define` before the include) that changes the body or the contract's text | contract text: `library_contract_text_intact` (the existing `annotation_macro_changed`) refuses a program macro over any identifier of the contract. Body text: not protected, as in every user program; harmless, because no other unit ever reads a source file's body (other units trust the header alone) and the only consumer of "the real file verified" is cerastes's own suite, which has no such macro |
| `CERASTES_VLIBC_SRC` naming a user tree | that tree is "vlibc" by definition for that build (`check.sh` refuses it on `main`, `--version` names its commit): a documented limit of 0046 item 1, not a new one |
| a hard link inside `<vlibc>/src` | whoever can write there owns the tree; out of scope as for the pin |
| a C++ unit including the real file (`inc1.cpp`) | the file parses in C++ [R: `inc1.cpp` reaches the encoder] and then is refused at its first definition: the C++ row above |

### 1.4 How a test "includes the source"

**`#include <../src/string.c>`** in a test under `tests/vlibc/` (a `.c` test, `mode: c23`). Why this and not the alternatives:

- It uses only what the driver already passes (`--sys_include=<vlibc>/include`, verify_main.cpp `build_edg_command`): `<vlibc>/include/../src/string.c`. Probe [R]: the frozen binary resolves it in C23 and C++20, and reports the six definitions at `<vlibc>/include/../src/string.c:NN`.
  It follows `CERASTES_VLIBC_SRC` automatically (the clone), which is the point of question 590 (the pinned commit's file, whichever tree the build reads).
- `#include "../../third_party/vlibc/src/string.c"` (a relative path in the test) is rejected: it reads the submodule even when the build reads `CERASTES_VLIBC_SRC`, so the file would not be under the build's `<vlibc>/src` and the
  test would fail for a reason unrelated to the code.
- A new search directory (`--sys_include=<vlibc>/src` and `#include <string.c>`) is rejected: a bare `string.c` collides with a user's own file of that name found through `-I` (the vlibc directory comes first, so a user's
  `#include <string.c>` would silently read vlibc's). A staged directory with a private prefix would work but is machinery (a generated directory of symlinks) for no gain.
- Passing the source as the file to verify (`cerastes verify <vlibc>/src/string.c`) works too (path rule only), and is what a vlibc developer runs; it cannot be a harness test (a test file starts with `// expect:` lines, vlibc's sources do not).
- One test = one unit = the whole file: **all six bodies and the three helpers are verified in each such test** (the file cannot be included in part). The vlibc-owner's measured times (memcmp 13.5 s, strcmp 17.2 s as hand-written fixtures; the
  encoder's Viper about 37 s each) put one unit near two to three minutes: a `tests/long/` candidate; the orchestrator decides the tier. The per-function must-fail twins are separate files (section 3), so they cost one function each.

### 1.5 The front end's system relaxations (a cost of 1.4, and its check)

A file EDG finds through a `--sys_include` directory has `from_system_include_dir` set (il_def.h:225-232), so EDG's own relaxations for system files apply to it as they do to vlibc's headers (0046 item 3 lists them: warnings
dropped, discretionary errors not counted). The headers' answer carries over: **`scripts/check_vlibc_headers.sh` compiles `<vlibc>/src/string.c` (C23 only) as a primary, non-system file in its probe configuration and requires no
diagnostic** (it already has the driver's argument list: `cerastes --cerastes_print_edg_command c23`; one more compilation per source file, no new mechanism); vlibc's CI already compiles the sources with `-Wall -Wextra -Werror` under two compilers.
`cerastes verify <vlibc>/src/string.c` run directly is not affected (the primary file is not system). This file is the scripts owner's; the change is three lines [I].

## 2. The definition of a reserved `vlibc_<name>` (question 2)

### 2.1 What is refused today and where [R]

`check_reserved_library` (29514): for a library routine, the "define it" clause (~29588-29608: `bs->assoc_block != nullptr && written_by_program(bs->assoc_block->position)`) rejects every body written in a user or source
file, with the 0048 item 5 text for a `vlibc_` name. It also rejects a contract or a marker the program writes on the routine or a parameter (the attribute loops at the head of the function). Probes [R]:

- the real `src/string.c`: six times `annotation_reserved_library` "`vlibc_strlen` is vlibc's own function ... a program cannot define it", and nothing else (`run.sh <clone>/src/string.c`);
- a definition that repeats the header's contract token for token (`rep1.c`): one error, the "define it" one: EDG's must-match rule discards the identical list (question 116), so **no attribute of the repeat reaches the encoder**;
- a definition with a *partial* contract (`rep2.c`): EDG's own `#3607 attribute "cerastes::requires" does not match the attributes of an earlier declaration`; with *no header* (`nohdr.c`): "cannot give it cerastes::requires" at the contract;
- a repeat of the marker on a parameter (`rep3.c`): "cannot mark a parameter with cerastes::must_init".

### 2.2 Which the code can check: "repeats no contract, or repeats it token for token"

The code checks the **first**, and the second is invisible: a definition's `requires`/`ensures` that EDG did not discard is a *different* one and never reaches the encoder as a match (EDG error #3607), and a contract with no declaration of the
header before it is refused (`nohdr`). A marker repeated on a parameter is NOT discarded and stays refused (`rep3`). So the record text reads: "the definition repeats no marker; a repeat of the contract is accepted exactly when
it is token for token the header's (the front end discards it)". The code adds one positive check, because the vacuous case is the danger:

- **the definition must have the header's contract**: `contracts_of(r)` is non-empty, every entry (and every marker `library_markers(r)` finds) is written in a library file, and none is written elsewhere. A vlibc source that
  forgot `#include <vlibc/string.h>`, or whose function name is spelled differently from the header's, would otherwise be a `vlibc_` function **with no contract**, verified against nothing: refused,
  `annotation_reserved_library`: "the definition of `vlibc_strlen` in a vlibc source file has no contract from vlibc's header (include <vlibc/string.h> before it; decision 0075 item 15)".

### 2.3 `lib_trust(r)`'s `defined` variant

Today `lib_trust` returns early for any routine with a verified body (~29377: `verified_body(r) != nullptr` -> `t.has == false`), so trust and the integrity checks of 0046 item 4 never run for a definition. New, in that one place:

```
if (verified_body(r) != nullptr && !vlibc_source_definition(r)) return memo(t);   // as today
// (for a vlibc source definition: fall through to the same else-branch as a bodiless routine)
```

The else-branch's `has_body` clause (the `elsewhere || has_body || reserved_rejected_` branch) becomes `has_body && !defined` (a definition in a vlibc source is the one body allowed); everything else is the bodiless routine's test: `is_library_routine`, `elsewhere` (a contract not written in a library
file: refused), the declaration that carries the contract (the secondary declaration whose own attributes hold it: for a definition the header's declaration is a secondary one [B: confirm in the first build with `--il_display` on a header + definition]),
the tag on the line above, the tag's name, `vlibc_class_problem`, `library_contract_text_intact` per contract attribute. The block is moved into one helper `trusted_declaration(r, lib_attrs, &t)` used by both (a behaviour-neutral
refactor of 100 lines: `scripts/object_identity.py --before <rev>` proves it). Result: `t.has = t.ok = true`, `t.defined = true`, `t.decl`, `t.reason` as for a bodiless routine; any failure is `lib_internal_error` (exit 3) as for a header,
because `vlibc_contracts.py check` refuses such a header before it can be pinned; the "no contract in library files" case above is a plain rejection (exit 2: it is the source's mistake, not the header's).

**Consumers of `lib_trust(r).ok` re-read** [R: grep `lib_trust(`, 14 sites]: 5003 `lib_restrict_ok` (requires `body_scope(r) == nullptr`: false for a definition, correct); 5737 `ours` (already true by the body); 6035 `read_marker`'s `lib` (**wanted**: read only the header's
markers, and a `void *` pointee allowed: ~6269 `pe->kind == tk_void && !lib`); 8709 `function_of` (guarded `!has_body_here`: a definition is a verified function, `lib` stays null, `trusted_reason` empty); 23530, 29677, 29699 (a call
or a heap routine: `has_body_here` is decided first at 30881); 30888 `callee_for_call` (`has_body_here` returns before it: **a call of a defined vlibc function in the same unit is a call of an ordinary verified function**);
42024, 42040 (guarded by `body == nullptr`, except the one run-loop change below). So the only consumers that see `defined` are the two intended ones.

### 2.4 Shape (B) for a definition, the run loop and the dispatch

- Run loop (~42022-42036): the block `if (body == nullptr && mentions_void_pointer(r))` becomes `if ((body == nullptr || lib_trust(r).defined) && mentions_void_pointer(r))`, so `recognize_heap_shape` runs for the definition before its `check_signature`
  (byte parameters and result are then `Ptr(char)` through `routine_vtype`'s hook). `recognize_byte_shape` reads the contract, markers and parameter types of the routine, none of which depend on the body [R: `recognize_byte_shape`].
- `recognize_heap_shape` (~28665): when `lt.defined`, only the (B) branch (the `void_param && !deallocation_form` block) may be taken; if the signature dispatch would choose (A) or (D), the definition is **rejected, not misread**: `unsupported_declaration`,
  "a definition of vlibc's `vlibc_malloc` (an allocation routine): only byte-range routines are verified in vlibc's sources (record 0075 item 15; the allocator's sources are a later milestone)", at the definition, and `reserved_rejected_.insert(r)`.
  (`src/alloc_core.c` is a vlibc source file too; this is what its `vlibc_malloc`/`vlibc_free` definitions get, a pinned refusal rather than a silent heap shape on a function with a body.) [I: the message is exit 2, not 3]
- `heap_shapes_` stays empty for a definition (as for a bodiless (B) routine), so no allocation or typed-view code sees it.

### 2.5 `void *` inside the body (the one new reader rule)

Today a `void *` parameter in a definition is `unsupported_type` at the signature (`f_void.c`, `voidp.c` [R]). After 2.4 the signature reads, and the body's reads are controlled so that a byte parameter cannot be used as anything but the byte pointer it is:

- **State:** in `encode_body`, when `byte_shapes_.count(r) != 0U && lib_trust(r).defined`, `cx_.byte_params` = the body-scope parameter variables whose declared type is `[const] void *` (matched by index with the `ByteShape`), `cx_.byte_defn = r`.
  Positive: the address of such a parameter taken (`p->address_taken`) is `byte_range` ("the address of a `void *` parameter").
- **(i) The conversion** (`pointer_conversion`, before the `value_type(operand->type)` that today refuses a `void *` operand with `unsupported_type`): `cx_.byte_defn != nullptr`, `to_ptr && from_ptr`, the operand, after the usual peel
  of parentheses (`heap_peel`), is an `enk_variable` that is a member of `cx_.byte_params`, and the target `e->type` is a pointer to **plain `char`** (`byte_char_pointer`, the V1 helper: `ik_char`, typedefs skipped) whose pointee qualifiers are the parameter's own, with `const` allowed to be added and nothing else
  (no `volatile`, no `_Atomic`). Then the operand's node is inserted in `cx_.byte_param_ok` and the result is `expr(operand)`: the VIR formal, already `Ptr(char)` (so `x->type == to.t` holds). A C cast `(char *)__dest`, C's implicit `char *d = __dest;` and the
  `const` forms are all this node, compiler-generated or written (P93 (c), the table of nine forms in `edg-backend-report-3.md` section 4). **At most one conversion per parameter** (the record's "converts once"; a second one is `byte_range`:
  "the `void *` parameter `__s` is converted twice: a byte-range definition converts each `void *` parameter once, at the top (decision 0075 item 15)"). A target of any other type (`unsigned char *`, `int *`, `void *`, a structure) is `byte_range`.
- **(ii) The result** (`return_statement` inserts `peel_place(s->expr)` in `cx_.byte_return_ok` when the function is a byte definition with `void_result`): a returned **bare byte parameter** (`return __dest;`), or a returned `eok_cast` of a `char *`
  operand (no pointee qualifier: a `const char *` cannot become `void *` without discarding) to `void *` (`return dest;` with `dest` a `char *`: the node is compiler-generated in C): the conversion node is accepted by a second branch of `pointer_conversion`
  only when it is in `byte_return_ok`, and its value is `expr(operand)` (a `Ptr(char)`). The contract's `__r == __dest` is then a postcondition Silicon proves, so a function that returns another pointer fails there, as the twins show.
- **(iii) Every other read** of a byte parameter: `variable()` (`variable()`, hot but one pointer test): `if (cx_.byte_defn != nullptr && cx_.byte_params.count(v) != 0U && cx_.byte_param_ok.count(e) == 0U)` ->
  `reject_byte_range(e->position, "the `void *` parameter `__dest` is used other than converted once to a pointer to plain `char` or returned (decision 0075 item 15)")` (`__dest == 0`, `__dest[1]`, a call argument without a cast, an
  assignment, a conversion to `int *`, `sizeof __dest`, a mention in a loop invariant or `check`: all refused; the vlibc-owner's invariants name the converted locals). `value_type` of the node's own `void *` type stays the refusal for anything that reaches it by another route.
- Locals stay `Ptr(char)` ordinary locals: `char *dest = (char *)__dest;` is a declaration with an initializer whose conversion is read by (i); `dest[i] = src[i]` is ordinary code [R: the analogues with `char *` parameters and these exact locals are accepted: `gen/my_memcpy.c`].
  `const char value = (char)byte;`, `int byte = __c % 256;`, `a += 256`, `size_t i = 0U` are accepted today [R: `gen/my_memset.c`, `my_memcmp.c`].

Soundness of the read [I]: the contract's callers pass only pointers to plain `char` converted to `void *` (V1's `byte_argument`), and the contract reads the same `void *` as `Ptr(char)`; the body's `char *` is the same pointer value; an access through a character
type is always defined (C23 6.5p7), so reading the parameter as `char *` loses no fact a caller can rely on, and the one-conversion/no-other-use rule keeps every other pointer type out.

## 3. The self-test option (question 3)

### 3.1 The form

`--cerastes_verify_selftest=vlibc_source_fixture`, parsed by the same option as the hooks (`is_hook` accepts the name) but **additive**: it sets `Args::vlibc_source_fixture = true` and does **not** replace `Args::hook`, so it combines with `silicon_timeout` (what
`scripts/regen_vpr.py` appends, HOOK_OPTION, appended last to the test's own `verify-options` at regen_vpr.py:99) and with any other hook. (A hook that replaced `a.hook` would make `regen_vpr.py` regenerate the twins' Viper under the wrong hook, or the twins run without Silicon's hook.) The success line names it
(`po.note` joins `self-test hook vlibc_source_fixture`, as `library_fixture`'s does, audit S7), so a run under it is never mistaken for a real verification of a user program. The run's other behaviour is a normal run: a twin ends `error ...` (exit 1) at the seeded fault.

### 3.2 The directory

One **compiled-in** directory, `CERASTES_TOOL_VLIBC_SOURCE_FIXTURE_DIR` = `${CMAKE_SOURCE_DIR}/tests/vlibc/negative` (a path macro beside `CERASTES_TOOL_LIBRARY_FIXTURE_DIR`, `tool_paths.h.in`; it need not exist). With the option on:
`canonical_path(dirname(a.file))` must equal `canonical_path(<that>)`, else **refused at once, exit 2** ("the vlibc_source_fixture self-test hook reads only <dir>: `<file>` is not in it"); then it is appended to `vlibc_source_dirs`. "The test's own directory" of the
briefing is therefore that fixed directory, checked, not whichever directory the file is in. The twins are files directly in it (`tests/vlibc/negative/string_src_<name>_<fault>.c`, test-mutator's naming).

### 3.3 Why it cannot weaken a proof (and why a user who passes it gains nothing)

1. **The status buys one thing**: the exemption of the "define it" clause for a `vlibc_<own name>` (section 1.2). It changes no contract: the definition is verified against the header's contract (section 2.3's integrity checks run on it, `annotation_macro_changed` and
   the tag included), and the *header* is the same pinned shim every unit uses. A twin's seeded fault is in its **body**; it cannot change the contract (a contract written in the twin is refused, `nohdr`/`rep3`).
2. **No other unit reads the definition.** A call of `vlibc_memcpy` in any other unit (or in the same unit) uses the header's contract (`lib_trust`'s bodiless route in other units; in the same unit a verified function whose contract is the header's): nothing a source file
   says about itself reaches a caller. So a unit with the option can fail a proof the real source passes (that is its purpose) but can pass none that another unit relies on.
3. **A user who passes the option** on their own file gets exit 2 (not in the fixed directory); on a file of cerastes's own `tests/vlibc/negative/` (they would have to be editing cerastes's tree) gets what the harness gets. Nothing outside cerastes's tree can be given the status, which
   is the argument `library_fixture` already makes for its fixed directory ("no other directory can be given library status", 0046 item 11), and it stays true here: a path is compiled in, never read from the command line or the environment.
4. **C only** (the same predicate) and **verified file** (the twin is an ordinary verified file; `#line` and diagnostic pragmas in it are refused as in every verified file).
5. **A twin ends verified only if its body is correct**, and the line says it ran under the hook. The positive pin that the real file verifies is the include test (1.4), which does not use the option.

### 3.4 What the harness needs (not mine; listed for the orchestrator)

`scripts/run_tests.py`'s closed list `VERIFY_OPTIONS_ALLOWED` gains `--cerastes_verify_selftest=vlibc_source_fixture` with its self-test in `scripts/test_run_tests.py` ("a new driver option is added to the list together with its self-test", tests/README.md); a twin lists it in its
`// verify-options:` line (one line, no option twice: the hook `silicon_timeout` of `regen_vpr.py` is a separate token, and the two combine because the option is additive). Docs: `tests/README.md` "Verify options" gains the line.

## 4. What the bodies of `src/string.c` meet in the encoder (question 4) [R: `edg-backend-v2/p/`, frozen v1-vlibc binary, regeneration hook]

Method: `gen.py` turns `src/string.c` into user code (`vlibc_X` -> `my_X`, `void *` -> `char *`, the header's contract written on the definition, the header's helpers included through `<vlibc/string.h>`), once from the committed bodies (`m4.6-v`
`fd179cd`) and once from the vlibc-owner's working tree (the loop annotations they are writing, `string.c` uncommitted). Everything below is the hook's verdict (no Silicon: it says the encoder and lowering accept, not that Silicon proves).

| body shape (the side report's list) | verdict today | lifted by / rewrite |
|---|---|---|
| reserved parameter names (`__s`, `__dest`, `__s1`...), `size_t __n` | accepted [R] | none |
| a definition of a reserved `vlibc_<name>` | `annotation_reserved_library` x6 (the real file) | section 1 and 2 (items 1, 2) |
| `void *` parameter / result in a definition | `unsupported_type` (`voidp.c`, P93 `f_void.c`) | section 2.4 and 2.5 (shape (B) for a definition) |
| `(char *)__dest`, `(const char *)__src` conversion, `return dest;` (`char *` as `void *`) | not reachable today (the signature refuses first); the nine IL forms are known (P93 (c)) | section 2.5 (i) and (ii) |
| `const char value = (char)byte;` with `byte` in -128..127 (value-preserving) | accepted [R: `gen/my_memset.c`] | none |
| `int byte = __c % 256; if (byte < 0) byte += 256; if (byte > 127) byte -= 256;` | accepted | none |
| `int a = s1[i]; if (a < 0) a += 256; ... result = a - b;` | accepted [R: `my_memcmp.c`, `my_strcmp.c`] | none |
| loop exits with `&&` (`while (i < __n && s1[i] == s2[i])`, `while (__s1[i] != '\0' && __s1[i] == __s2[i])`) | accepted, with invariants [R] | none |
| `size_t i = 0U;` + `++i`; `int result = 0;` + one `return` | accepted | none |
| a loop with no `CERASTES_DECREASES` | `missing_decreases` at the loop (all six committed bodies) | the vlibc-owner's annotations |
| `for (size_t i = 0U; i < __n; ++i)` carrying `CERASTES_INVARIANT(i <= __n ...)` | **front-end error #20 "identifier `i` is undefined"**: the annotation precedes the `for`, outside the scope of its init declaration (`for1.c`) [R] | rewrite as `size_t i = 0U; ... while (i < __n) { ...; ++i; }` (what the WIP source does) or `for (; i < __n; ++i)` (accepted, `for2.c`) |
| invariants naming the converted locals (`cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i)`), `cerastes_strlen(__s)`, `cerastes_forall(__vlibc_byte_is, s, __c, i)` | accepted [R] | none |
| `-O2` idiom recognition (the side report's note): irrelevant to verification | n/a | none |

No body shape that the encoder cannot take was found, so **no early message was needed**; the one authoring constraint to pass on is the `for`-scope one above (the vlibc-owner already did). I did not run Silicon (not my part; the plan gives the verification time to the vlibc-owner).
The WIP annotations of `strcmp` (`i <= cerastes_strlen(__s1) && i <= cerastes_strlen(__s2)` ...) and `memset` (`cerastes_forall(__vlibc_byte_is, s, __c, i)`, the `n` argument being the loop index) are read by the encoder as written.

## 5. Refusals kept or added (question 5)

| # | refusal | tag / exit | where | message (shortened) | home |
|---|---|---|---|---|---|
| 1 | a definition of a reserved name outside a vlibc source file (any user file or header; a standard name anywhere) | `annotation_reserved_library` (unchanged) | `check_reserved_library` | unchanged (0048 item 5 / C23 7.1.3) | stays |
| 2 | a vlibc source file in a C++ unit defining a reserved `vlibc_` name | `annotation_reserved_library` | same | unchanged + "a vlibc source file is verified only as C" | stays (libvlibc is C) |
| 3 | a definition of an own name in a vlibc source with no contract from the header in library files, or with a contract written outside one | `annotation_reserved_library` (new text) | `lib_trust` defined variant | "has no contract from vlibc's header ... (include <vlibc/string.h> before it)" | stays |
| 4 | a contract or marker the source writes on a reserved routine (not discarded as an identical repeat) | `annotation_reserved_library` (unchanged) | `check_reserved_library` | unchanged | stays |
| 5 | tag missing, naming another routine, class problem, macro over the contract's text: for a definition as for a declaration | `internal_inconsistency`, exit 3 / `annotation_macro_changed`, exit 2 (unchanged texts) | `lib_trust` | unchanged | stays |
| 6 | a definition of an (A)/(D) vlibc routine (`vlibc_malloc`, `vlibc_free`): only byte-range definitions are verified in M4.6 | `unsupported_declaration` (new text) | `recognize_heap_shape`, `defined` branch | "only byte-range routines are verified in vlibc's sources ..." | the allocator's sources (a later milestone, M4.5d2v follow-up) |
| 7 | a byte parameter read other than converted once to plain `char *` / returned; its address taken; a second conversion; a conversion to another type; a `void *` result returned as anything but the parameter or a `char *` | `byte_range` (V1's tag, new texts) | `variable`, `pointer_conversion`, `return_statement`, `encode_body` | section 2.5 | M8 |
| 8 | `vlibc_source_fixture` on a file outside `tests/vlibc/negative` | driver refusal, exit 2 | `parse`/`build_edg_command` | "reads only `<dir>`" | stays (test infrastructure) |
| 9 | `vlibc_realloc`, `vlibc_aligned_alloc`, `vlibc_free_sized`, ...: no contract, not in the reserved list | none new: ordinary functions (0048 item 2) | | | unchanged |
| 10 | a vlibc source file's `#line`, diagnostic pragma, weak/alias/asm label | existing refusals (it is a verified file) | | unchanged | stays |

No new `Diag` tag; `byte_range` (V1) and the existing `annotation_reserved_library`, `unsupported_declaration`, `internal_inconsistency` carry everything.

## 6. Where the code goes, and the paragraph for `internal/encoding.md`

| piece | file | size [I] |
|---|---|---|
| `vlibc_source_dirs`, `is_vlibc_source_file`, the self-test flag in `VerifyConfig` | `src/backend/verify_config.{h,cpp}` | 35 lines |
| `seq_in_vlibc_source_file`, `in_vlibc_source_file` | `src/backend/il_query.{h,cpp}` | 30 |
| `CERASTES_TOOL_VLIBC_SOURCE_DIR`, `CERASTES_TOOL_VLIBC_SOURCE_FIXTURE_DIR` | `src/driver/tool_paths.h.in`, `src/driver/CMakeLists.txt` | 6 |
| the option (parse, `is_hook`, the fixed-directory check, `po.note`) | `src/driver/verify_main.cpp` | 45 |
| a `cerastes --selftest` case for `is_vlibc_source_file` (symlink, `..`, a sibling `src2`, a directory named `src` elsewhere) | `src/driver/selftest.cpp` | 50 |
| `vlibc_source_definition(r)`; `check_reserved_library`'s one clause; the message additions | `src/backend/encode.cpp` | 45 |
| `lib_trust` defined variant and `trusted_declaration` extraction | `encode.cpp` | 40 (moved code ~100, behaviour-neutral) |
| run loop, `recognize_heap_shape` dispatch, `read_marker`'s `lib` unchanged (it follows `lib_trust(r).ok`) | `encode.cpp` | 25 |
| `cx_.byte_defn/byte_params/byte_param_ok/byte_return_ok`, `variable()`, `pointer_conversion()` (two branches), `return_statement()`, `encode_body` | `encode.cpp` | 90 |
| the paragraph below, and an `il-inventory.md` section (`<../src/...>` resolves; EDG flags the file system; `decl_position` of a definition; the secondary declaration that holds the header's contract) | `internal/` | 40 |

`check.cpp` / `lower.cpp` / VIR: **nothing expected** [R: the analogues pass `check_program` and the lowering; a defined function with `Ptr(char)` formals, `must_init` markers, a `forall` over a helper and `Result == Formal(k)` is an ordinary verified function; V1's frozen
selftest is byte-identical to q's]. [B] two things to watch in the first build: the method's `c_type_name` of a byte parameter (`const void *`: messages only), and that the verified method's `.map` rows point into `string.c`.

**Paragraph for `internal/encoding.md` (section 8, after V1's "Byte-range routines and `restrict`"; to be written at the build):**

> **vlibc's own sources (record 0075 item 15, M4.6 Part V).** A *vlibc source file* is one whose physical canonical path (`realpath` of the file EDG read, never a `#line` name) lies below `<vlibc>/src`, `<vlibc>` the tree the build reads
> (`VerifyConfig::vlibc_source_dirs`, compiled in like the include directory; `il_query`'s `in_vlibc_source_file`). It is a verified file, neither a system nor a library file. `vlibc_source_definition(r)` is true for a definition of a `vlibc_` own
> name (the generated list's `paired` field; never a standard name) with external linkage, in C, whose declarator and body are in such a file; it exempts exactly `check_reserved_library`'s "define it" clause. `lib_trust` then does for the definition what it
> does for a bodiless declaration (the declaration that carries the contract, the tag, the class, `library_contract_text_intact`; the `defined` variant), so the definition is verified against the header's contract and no other; a definition with no contract
> from a library file, or one that writes a contract or marker of its own, is refused. A byte-range definition goes through `recognize_byte_shape` like its declaration (`byte_vtype` reads its `void *` parameters as `Ptr(char)`); in its body a byte parameter is read
> only as the operand of one conversion to a pointer to plain `char` (`pointer_conversion`, `byte_param_ok`) or as a `return` operand (`byte_return_ok`), else `byte_range`. `--cerastes_verify_selftest=vlibc_source_fixture` (additive, one compiled-in directory,
> `tests/vlibc/negative`, a file elsewhere refused) adds that directory to `vlibc_source_dirs`, so the must-fail twins are verified as vlibc sources. A test reads the real source with `#include <../src/string.c>`.

## 7. Tests this needs (for test-mutator; invariant 2) [I]

Must-verify: `string_src.c` (`#include <../src/string.c>`, c23; long tier probably). Must-fail twins in `tests/vlibc/negative/` with the option: one seeded fault per body (`string_src_strlen_off_by_one.c`...: a copy of the body, the header's contract untouched), each `error` at the
postcondition / loop-invariant / permission line it should; plus, for the rule itself: a user file defining `vlibc_strlen` (refused, pins today); the same body with `#include <vlibc/string.h>` omitted (`annotation_reserved_library`, the vacuity case, with the option); a
copy that repeats the contract (accepted: the repeat is invisible) and one that repeats a marker (refused); a twin in a directory named `src` outside the fixture (the option refused); the file included from a `.cpp` unit (`inc1.cpp`: refused with the C-only text);
a `#line` naming the vlibc path (refused); a standard-name definition (`size_t strlen(...) {...}`) inside the fixture (refused: `is a function of the C library`); a second conversion of a parameter, a `__dest == 0`, a conversion to `unsigned char *`, a bare `return __s;` and `return dest;` of a
`const char *` (each `byte_range`). `cerastes --selftest`: the path predicate.

## 8. Open points, decisions I need, risks

1. **Test tier and cost** (section 1.4): one unit verifies all six bodies and the three helpers; expect minutes. The orchestrator decides `tests/long/` or the normal tier, and whether a single `string_src.c` is enough or the vlibc-owner should confirm per-function times first.
2. **"Converts once":** I implement it as at most one conversion per `void *` parameter (the record's words). If the orchestrator prefers "to one type, any number of times" it is one line removed; none of the six bodies converts twice.
3. **`const` added at the conversion** (`const char *s = (char *)...` from a non-const `void *`): allowed here (harmless: the reader only loses permission); the contract's cast (V1's `byte_cast_operand`) keeps the exact-qualifier rule. Record text says "with its qualifiers": say if exact is wanted.
4. **System relaxations** (1.5): accept the check-script extension, or choose the staged-directory include instead. The relaxations are the same ones vlibc's headers already have.
5. **The directory of the self-test option** is `tests/vlibc/negative` itself (where the plan puts the twins); the other negative tests there do not carry the option, so nothing changes for them. A subdirectory would be as good; the test-mutator's discovery of `negative/` decides.
6. **V1's audit:** V2 edits `pointer_conversion` (V1's first branch), `recognize_heap_shape`'s dispatch and the run-loop block V1 changed; V2 waits for V1's fixes (briefing). No `src/` edit until `GO-V2`.
7. **[B] confirm at the first build:** (a) the header's declaration is a secondary declaration of a defined routine with its own `attributes` list (lib_trust finds it) [probe with `--il_display`]; (b) `byte_call_ok`-style insertion for a `return` reaches `expr()` before `returned_local_address`; (c) the explicit cast `(char *)__dest` of a `void *` parameter is one `eok_cast` over an `enk_variable` with no lvalue-to-rvalue node in between (P93 (c) says so for locals; the parameter is the same entity kind).
8. **Doc owner:** "Verifying a program"/"Annotations" say a program cannot define a reserved name: add that vlibc's own source files, and only they, may define their `vlibc_` names.
