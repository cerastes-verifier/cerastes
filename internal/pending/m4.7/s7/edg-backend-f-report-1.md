# edg-backend-f report 1: question 836

## Outcome
The four refusals are in `part-836.patch` (against HEAD 5e91b32caa; `git apply --check` passes on W). 22 files: 5 under `src/backend`, `internal/il-inventory.md`, 16 new files under `tests/memory`. No existing test, golden or Viper file changes. Built in `q836-dev`. Frozen copy: `frozen/q836`.

1. **Register asm label** [R]: every variable of every region with `!asm_name_is_valid && asm_name_or_reg.reg != anr_invalid` is refused at its declaration (collected in `collect_entities`, so unread bodies are covered; a `CERASTES_PURE` body that nothing applies was verified by the base and is refused now). A parameter cannot carry the label (#18).
2. **`#ident`, `#pragma ident`** [R]: recorder on `ident_directive` and `ident_pragma`, same late gate as `#pragma weak`. A hook fuzz at every token position of a C and a C++ program (`#ident`, `#pragma ident`) accepted nothing. `#sccs` is already #11, `_Pragma` already refused.
3. **Reserved names** [R]: `__x`, `_X` declared by the program in a verified, non-library file. Exempt: names in vlibc's generated list (`_Exit`), anything with a declaration in a library file, builtins (no position).

## Decision for you: the rule is wider than the record's "with C linkage"
I refused three more shapes, each with a binary that contradicts an accepted program (probes `edg-backend-f/{static,p}/`, gcc 15.2, clang 21). Record 0076 item 8 and question 836 need a sentence.
- **C `static` functions and variables** (your question "can it matter": yes). `static __int128 __divti3(...)` returning 0: cerastes base verified, `gcc -O0` exit 1 [R]. `static int __divti3 = 1;` beside an `__int128` division: gcc and clang -O0 segfault [R, compilers; I did not run the base on this form].
- **C++ `extern "C" { static ... }` functions**: g++ does not mangle them (`nm`: `t foo`), so they are as the C `static` ones [R symbol; I for the replaced operator].
- **C++ variables of the global namespace** (C++ linkage): unmangled. `int __divti3 = 1;`: base verified, g++ and clang++ -O0 segfault [R].
C++ names that are mangled stay accepted (`static int __f`, `int __g()`, a namespace's `__v`): pinned by `reserved_name_mangled.cpp`.
Also covered without extra code: `namespace { extern "C" int __f(); }` has `nlk_external` and is refused.
To narrow to the record instead: drop `nlk_internal` and the C++ branches in `symbol_is_name` and three tests (`reserved_name_helper_static.c`, `_helper_variable.cpp`, `_extern_c_static.cpp`). I recommend keeping them.

## Owed, not my files
- Invariant 8: `doc/modules/ROOT/pages/verifying.adoc`, the "Pragmas" bullet (about line 1950). Suggested: "Every `#ident` and `#pragma ident` in your own files: gcc copies the string into the assembler's text. A `register` variable with an asm label. A function or variable named with `__` or `_` and a capital letter first, where the symbol is that name (in C, any at file scope; in C++, `extern "C"` ones and global variables)."

## Proof against `$S/base` (`q836-proof`, `cmprej.py`, `cmpvpr.txt`)
The base is older than HEAD, so "only new" holds the landed commits' tests and mine.
- Viper: 31070 common files; only `.regen.lock` and `MANIFEST` differ, and no MANIFEST entry of the base changed or went. 220 files only new.
- Rejections: 5874 common runs, 0 changed. 6 only in base (three `pred_addr_reject_*` tests whose files HEAD no longer has). 70 only new, all equal to their headers.
- Refusal texts: 5874 common, 0 differ. VIR self-test: 0 differ, 36 new files.
- `run_tests.py --check-headers`: 13149 of 13149 ok. `format.sh --check`: 159 files conform.
- The new tests: 19 of 19 runs print exactly their `expect:` lines with Silicon where needed, by `edg-backend-f/check_new.py` (2 at a time through memrun).
- **Not run:** `run_tests.py` on any test (no share given), `run_selftests.py`, the Viper lint, `check.sh`.

## Also
- A file-scope register variable was refused before as "defined in another translation unit"; it now gets the register text (one error). No test had it.
- No further wrong program met beyond the three shapes above.
- No process of mine is left. `q836-dev` is a registered worktree (intent-to-add entries in its own index); remove it when done.

## Addendum: Re-read F's hole (typedef / decltype `static` in `extern "C"`)
- Fix: in C++ every non-member function with internal linkage and a reserved name is refused (the type-linkage test stays as a further refusal). `part-836.patch` is rewritten from `q836b-dev` (created at 1b20f9cbe4; `refs/tmp/m4.7-s7-cs2` is now 20bde7e4ec, which differs only in a doc page and record 0076; the patch applies to it).
- Tests: `reserved_name_mangled.cpp` and its twin use `n::__first` (external linkage) instead of `static __first`; new `reserved_name_typedef_static.cpp`, `reserved_name_decltype_static.cpp`, `ident_directive_cpp.cpp`, `ident_header.c` + `headers/ident_string.h`. 24 of 24 new runs as expected (direct, `check_new.py`).
- The five programs of `audit-f/keep` are refused. My earlier `p/accept.cpp` (it had a `static __helper`) is now refused, as intended.
- C++ files of tests/ and doc/ (1185): the only reserved function names declared are `__vlibc_bytes_equal` (inline, C++ external linkage, mangled); the other hits are keywords, builtins, macros and `std::_Exit`.
- Headers 13279 ok; `format.sh --check` 161 files. One "positive test without a must-fail twin": `tests/memory/static_local_ext_pure_constant_local.cpp`, from commit a969a324c5 (834/835), not in this patch.
- `frozen/q836` deleted (its include path was gone). `q836b-dev` is kept.
