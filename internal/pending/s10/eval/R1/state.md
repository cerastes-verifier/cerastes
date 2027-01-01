# R1 state (evaluator claude-mythos-5-2, S10 session 1, reserve area R1)

Scratch: `build/s10/eval/R1/` (`vd/<spec>/` the differential's files and kept Viper, `f/` and `fout/` the findings' bench runs, `h1/ h2/ ann/ ucn/ q/ dm/ pp/ nat/` probes).
Kept: this directory (`ledger.md`, `handback.md`, `findings/`, `programs/`).

## Done
- Ledger H1 to H48, each closed or marked not reached: 43 held, 2 refuted, 1 known class, 2 not reached.
- **F-R1-02** (new, unsound, W1 in gcc's and clang's C builds): `_Noreturn` on a function first declared through a typedef of a function type
  (or `typeof`) is dropped by the front end without any diagnostic (`third_party/edg/src/decl_spec.c` 10859).
- F-R1-01 (W1 in all eight builds; the page calls it intended): `#ifdef __CERASTES__` in the program's text.
- Everything else of the five ranked ideas held: the tool refuses most of what the front end reads loosely, and where it accepts, the values
  (sizes, constants, initializers, scopes, layouts: 289 `sizeof` pairs and about 90 others) equal gcc 16's and clang 21's in both modes.

## Tools (all in `programs/`)
- `vdiff.py <spec> [name-prefix...]`: the value differential. A spec block is `=== name [c|cxx]` plus a program whose `main` holds lines
  `RESULT: <expr>`; it builds eight native binaries (gcc-16, /usr/bin/clang; C23, C++20; -O0, -O2), then asks the tool to verify a check of
  each native value. Marks: `ok`, `!!!` (verified although a build differs, or nothing builds), `??` (an error: read the message), `ref`.
  About 5 s a program and mode; 160 programs take 8 minutes.
- `gen_sizeof.py`, `gen_float.py`: write `spec_sizeof.txt`, `spec_float.txt`.
- `fe.sh <c23|c++20> <file> [--il_display|--cerastes_walk]`: the frozen front end alone with the driver's words plus `--remarks` (0.2 s): shows
  what the driver hides (remarks). It also runs some cerastes gates (`ambiguous_source_text`, the fork's spec-only errors).
- `nat.sh <files>`: gcc and clang builds and runs, one line each (`NATCXX=1`, `NATSAN=1`, `NATOPTS=`).
- `mk.py`, `qq.py`: A6's quick probes, with this area's share (`MKWARN=1` shows warnings).
- `-D` forms (H25) were run by hand: `memrun cerastes verify misc/dm1.c --std=c23 -D$'X=0\n#define Y 1'` and the like, the same words to gcc and clang.

## What I learned about the code
- The driver passes no `--remarks`: a remark of the front end is never printed. The remark sites in C mode (103 lines of `es_remark`) are
  lint-like but for `decls.c` 13512 (`main` without a type is accepted silently) and #815 (a qualified return type, harmless).
- In clang mode the front end drops a misplaced GNU attribute silently (`decls.c` 680), but the fork records every written attribute
  (`src/backend/pp_events.cpp` 385 ff.), so the allow-list still sees it.
- The fork refuses names that an annotation would declare in code's scope (#3650 to #3654).
- `apply_c11_noreturn` is the one place found where a written specifier is lost because the function's type is a typeref; the attribute
  code copies the type first (`attribute.c` 8270). Other specifiers on a typedef-declared function (`inline`, `static`, `extern`) were not tried.
- Refused wholesale: floating expressions, unions, `void *` in expressions, `nullptr_t`, structures and enumerations in a block, block-scope
  function declarations, brace elision, array and out-of-order designators, `_Alignas`, `offsetof`, `__func__` and kin as arrays.
- An enumeration's values are assumed in the bit range of its enumerators in both modes, and every conversion into it is checked.

## Next (not reached)
- H33: the SDK's declarations in non-strict form (only read); H39 lexical splitting.
- Neighbours of F-R1-02: `inline`, `static`/`extern` and `[[...]]` on `fn g;` declarations; a `_Noreturn fn g;` in a header; the same in
  C++20 with `[[noreturn]]` spelled through a macro; x86-64 Linux.
- A declaration differential in the style of A6's `int/gen.py` (random declarators, typedef chains, redeclarations): every hand-written
  form held, a generator was not written.
- `volatile` forms (no run can show a dropped `volatile`, so they were left).
