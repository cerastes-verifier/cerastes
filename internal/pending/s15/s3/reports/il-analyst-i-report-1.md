# il-analyst-i report 1 (S15 session 3, IL evidence for Parts A and Z)

**Outcome:** done; all of A to D answered with output from this session. Full tables: `build/s15/s3/il-evidence.md`. No counsel call. No Silicon run. No file changed outside `S/il-analyst-i/`, this report, the evidence and the state file. (One `--keep-vpr` run wrote `a.vpr`, `a.vpr.map` into the worktree root; I moved both into `S/il-analyst-i/vpr/a/` at once.) Binaries: the build of 2026-12-26 19:57, before `main` moved; the cited functions are unchanged by `fceea164a0`.

## Decisions for the orchestrator
1. **C: the `const` row parameter cannot take a non-`const` matrix** [R]: `a1(M)` is `error #167-D` in verify (`verify_main.cpp:657`, record 0032 item 3; EDG only warns, gcc and clang are silent); C++ accepts. Item 7's parameter in C then works only for a `const` matrix, a `const int (*)[3]` or a written cast. Changing the promotion is not in the plan: I would leave it, pin it (M8) and put it on the page. The `M` positives of Part A must be C++ or cast.
2. **Item 8 and `sizeof(MSG)`** [R]: the record's written-literal test (`literal_is_program_text`) is false for `sizeof(MSG)` and true for `sizeof MSG` (the program's own macro). With the test alone the parenthesized form stays refused: fail closed, but a user writes it. Either pin it or also use `macro_body_is_literals` (not tried on a `sizeof` node).
3. **Already accepted today** [R], so no must-fail or "newly accepted" test may assume otherwise: `const A3 a` / `const U u` / `constexpr A3 a` (typedef of a non-`const` array); a local bound `char a[sizeof("abc")]` (the IL has `sizeof(char[4])`, no literal).
4. **Older than S15, for a note** [R]: `char a[sizeof(__FILE__)]` is accepted as a local bound (`probes/D/u4.c`): the size depends on how the path is written. Not a `sizeof("abc")` path; I did not run Silicon on it.
5. **C `case` on a `const` element** [R]: accepted by EDG C and by cerastes today (`case B[0]`), rejected by gcc-16. Part A adds `M[1][2]`, `En[0]`, `bool` elements to the same. Strictest-reading rule: owner's call whether it needs a pin.

## Surprises for the encoder [R] (evidence file, "Surprises" and B, D)
- `is_const_array_object` and `const_array_gate` see no `const` in a matrix or `const Row R[2]` (not `constexpr`); `f_get_type_qualifiers(v->type, FALSE)` sees it at every array depth and not through pointers.
- Element values fold by shape and language (table B): struct members of elements only under `constexpr`; plain elements in C initializers and `case`; pointer elements `Q[0]` to `&g` in C and `constexpr` code. Contracts never fold in C or `const` C++.
- Addresses and decays are always folded constants in code (offset + path + original), never in contracts. The path of a row address is `[+1,+2]`, `[+3]` or `[+5]` for one object: use the offset or the original.
- `sizeof`: the literal node must be tested DIRECTLY under `sizeof` (`*"abc"`, `"abc"[0]`, `"abc"+1` are accepted today and are no literal operand). `_Static_assert` refuses through its own path. C's `u8"abc"` is an ordinary `char` literal in the IL: only the source text rejects it. `length` counts bytes.
