# Audit H2 (Opus): Part H2 of S18 (record 0076 item 27), snapshot d9811e854c, 2026-12-27

Paths: A = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-h2; probes in A/p/<name>/ (h.h, a.*, b.*); encode.cpp = the h2-wt tree's.
Helpers: A/run.sh (no-prover hook), A/pair.sh (Silicon on a and b, then gcc -std=c23 / g++ -std=c++20, plain and -fsanitize=address,undefined), A/sweep.py.

## VERDICT: BLOCKING, two holes. In every pair below both files verify with Silicon on frozen/h2 and the linked program is wrong.

**B1. The walk never looks at a signature: a completed structure passed or returned BY VALUE by a function type that a header writes.**
`held()` gives nothing for `tk_routine` ("A function type has no layout", encode.cpp, class CompletedByThisFile), and `markers()` reads only `owning` attributes of the parameters.
| pair | header | linked |
|---|---|---|
| byval2 | `struct s; int take(struct s v, int k) CERASTES_REQUIRES(0 <= k) CERASTES_ENSURES(r, r == k);` (a: one `int`; b: two `long`) | exit 1: b's proved check `x == 3` is false |
| byvaltd | the same through `typedef struct s val;` | exit 1 |
| byval6 | the same in C++20 (.cpp) | exit 1 (plain only) |
| mm5 | `_Bool` result, the structure between two integers | exit 1 |
| byval11 | `struct s make(int k)` (result; a: five `long`, b: one `int`) | ASan SEGV in `make` |
| byval5 | a contract type `typedef int take_fn(struct s v, int k) ...` | exit 1 |
| fpmem | a function pointer MEMBER of a header's structure: `struct ops { struct s (*make)(int k); };`, contract `owns(*o)` | plain exit 139 |
Item 27's own words refuse it ("may stand only as the pointee of a pointer" in what is written in a user header); its "Where it looks" (atoms, applications, markers) does not. The record needs the signature named.
Fix (fails closed): a parameter or result type, typerefs skipped, that holds a completed type by value, in any function type written in a user header that a judged contract reaches: the function's declarations, contract types, function types behind members, parameters and results. Must-fail tests: parameter, result, contract type, member, C++.

**B2. An array bound that the .c file gives to a PARAMETER's type (C's composite type).** `completed_array` reads variables only; a parameter goes through `enk_param_ref` -> `type_held`, and `held()` drops an array's bound.
| pair | header's parameter (contract `cerastes_owns_range(p, ..)`) | a / b redeclare | ASan |
|---|---|---|---|
| row1 | `int (*p)[]` | `[5]` / `[2]` | stack-buffer-overflow in `put` |
| row8, row9 | `int (*p)[n]`, `int (*p)[*]` | `[5]` / `[2]` | the same |
| rows3 | `int p[n][n]` | `p[][5]` / `p[][2]` | the same |
| rows4 | `int (*p)[][3]` | `[4][3]` / `[2][3]` | the same (plain exit 139) |
`reads_range` is accepted the same way (rowr/a.c, one file, hook only).
`has_every_bound` counts a VLA as bounded, so extending it to parameters as it is would leave row8, row9 and rows3 open.
Fix (fails closed): a parameter's row type in a header's declaration without a constant bound at any level that another declaration completes. Where no declaration completes it the version refuses it already (row7, rowvla: `int (*)[]`, `int (*)[*]`), so no accepted header needs it.

Cost of both fixes: a text scan of the 101 headers under tests/ and doc/examples/ (macros not expanded) finds no by-value use of a tag that the header leaves incomplete and no row without a constant bound: no flip expected; the regeneration decides.

## Should fix
**S1. A pointer's own CELL is refused, and item 30 does not name it.** `struct s; int make(struct s **out) CERASTES_REQUIRES(cerastes_owns(*out)) ...`, the usual out parameter of an opaque type: accepted by h1 (and verified there with Silicon, p/outp), refused by h2. Also `cerastes_owns(n->payload)` (cell), `owns_range(v, n)` over `struct s **v` (cellarr), `reads_range` over `struct s *const *` (td5), `cerastes_owns(gp)` of a global pointer (gcell).
A cell of pointer type does not depend on the layout of `s` [inferred from the shape, encoding of the cell not read]; `cover_atom` even has the branch for it ("a pointer's own cell"), but `call()` runs `no_pointer` first, so it only ever adds. The message is untrue there ("uses more of it than a pointer to it"). Either accept a place whose own type is a pointer (then `cover_atom` decides), or name it in item 30 and on the page. Fails closed as it is.
**S2. Item 28: "So every refusal of today keeps its text" is false for item 27.** The driver's gates run after the encoder: p/stdc/a.c (`#pragma STDC FP_CONTRACT ON`), b.c (`redefine_extname`), c.c (`GCC visibility`) give their pragma error on h1 and item 27's error alone on h2. By the order in verify_main.cpp the comparison of the two readings, the pragma operators, the evaluation modes and `constants_not_kept` are replaced the same way [read, not run]. No soundness content: exit 2 either way. Change the sentence, or hold the report back as `refused_pragmas` is.

## Notes
- N1. A `.c` file's own contract that uses a header's `sizeof` macro over its own structure is refused (p/bytes/a.c `BYTES(struct s)`, b.c `LEN(p->v)`), with a text that speaks of "a header's contract" at the `.c` file's own line. Item 30's last entry covers it only by its general words; an array-length macro is common: name it.
- N2. `extern struct s g;` in a header is accepted (p/glob/a.c). No pair: a file cannot use a global that another unit defines (M8). The row that lifts that owes the check.
- N3. An enumeration that the `.c` file completes is accepted under `owns_block` (p/enum1, enumf, enumg). No pair found: enumerators outside `int` and an underlying type added later are refused, so the size stays 4.
- N4. No accepted program reaches the branch "passed to a specification function" (the implementer says so too): untested code until M8.
- N5. No `inhale`, `assume` or axiom in the diff: it only refuses.

## Attacked and not broken (probes in A/p)
- Definition's position: macros of the header, whole, half and pasted (mac1 to mac3), inside another structure, then redeclared and typedef'd (def1/a), inside `typeof` (def1/d), first named in a member or, in C++, in a parameter (inmem, protox). In C a tag first named in a prototype is another type (proto: front-end error).
- Header's text that could pass as the `.c` file's: `p##n`, a pasted atom name, `__VA_ARGS__` forwarding, glibc's `__CONCAT`, a whole prototype from a macro (pos1 to pos5, hmac); the `.c` file repeating the contract, a contract on the header's second declaration (both, two).
- Ways to the structure: `typedef struct s *`, nested by-value members with an `owning` member, `owns(o->v)`, `owns(o->q)` (td, nest, nest2, nest3), contract types reached only through a member (memct, memct2), a result atom (resu). `ref_to_uninit` member: accepted, but gives no permission (rtu2: Silicon refuses the write).
- Values completed later: `static const` scalar, array, structure, through a `pure` body (cons1, 2, 3, 6: item 8), `extern const int T[]` (cons5: item 27).
- Older refusals that close a route: `void *` (voidp, voidp2, voidm), asm label, `[static N]`, `restrict`, markers on function types or rows (ctmark, ctmark2, rowown), unions, bases, member classes and references in C++, `--std=c17`, contract types with rows (row6), a parameter's function type that differs between declarations (cbmix, cbmix2).
- The nine `b` files of test-mutator-2's pairs that I ran (block, range, reads, typedef, owning_param, owning_result, member, member_deep, contract_type): each exits 2.
- The gate: `reported_count` counts errors only; `report` runs under a fresh context, so `suppress` cannot drop it (read).
- Expressions the reader might not know: `sweep.py`, 1500 of the verified tests (random, no options, vlibc and long left out), each made a user header of a one-line file: h2 accepts every one that h1 accepts; 39 are refused by both, so 1461 count (one of the 39 for its mode line) (sweep.out). 14 hand-written header contracts: the same outcome on both (expr.h1, expr.h2).

## Claims reproduced / not
- Reproduced: `decl_position` moves to the definition (il_display, A/il/out.txt, and the probes); a folded null constant keeps its expression (same file); decisions 2 and 4 of the implementer's report (omac, gown: accepted on h1, refused on h2); drafts' `b` files as above.
- Not reproduced: the implementer's 278-run corpus and 49 draft runs; the IL shape of `cerastes_old`; `variable_secondary_types` on display output.

## Not reached
Self-test hooks, costs, `--strict-init` and `--strict-owner`, `-isystem`-like routes to a protected header, library and vlibc fixtures, il_display of parameter types after a redeclaration, mutants of the new class.
