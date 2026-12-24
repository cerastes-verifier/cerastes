# Re-read F (M4.7 session 7), auditor on Opus

**Verdict**
- **Question 836: one blocking hole left.** A wrong program still verifies through the reserved-name door, and a g++ binary contradicts it. The register-label and `#ident` refusals hold.
- **Last fix of B2: sound.** I found no loop that slips through.
- **Lint of B2: sound.** It accepts nothing weaker than item 23's rows. You can land both B2 parts.

Ran 17:37Z to 18:05Z, 28 of the 45 minutes. [R] = I ran or read it, [I] = inferred.
`W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, `S` = `W/build/m4.7/s7`, `A` = `/tmp/claude-1000/s/322064495391/scratchpad/af` (temporary). I may not write in the repository, so there is no report file under `S`: this hand-back is the only copy.

## Blocking

**1. C++: a `static` function in an `extern "C"` block, declared through a typedef, still replaces the operator.** `A/keep/typedef_static.cpp`:
```cpp
#include <cerastes.h>
typedef __int128 Div(__int128, __int128);
extern "C" {
static Div __divti3;
}
static __int128 __divti3(__int128 a, __int128 b)
{
  return 0;
}
int main()
{
  __int128 y = 3;
  __int128 z = 6 / y;
  CERASTES_CHECK(z == 2);
  return z == 2 ? 0 : 1;
}
```
- **cerastes `--std=c++20`, the 836 build, full Silicon:** rc 0, `verified (2 functions; ...)`. The only other output is warning #177-D [R].
- **Native:** g++ 15.2 -O0 **exits 1**. g++ -O1 and -O2, and clang++ 21.1 at -O0, -O1 and -O2, exit 0 [R].
- **It is an older hole that this commit leaves open:** `frozen/c16`, which has no 836 code, verifies it too [R].
- **Cause:** `src/backend/encode.cpp`, `symbol_is_name(a_routine_ptr)` in `refs/tmp/m4.7-s7-c836`. For an internal-linkage function in C++ it looks only at the linkage of the function's *type* (`routine_name_linkage`). A typedef written outside the block has C++ linkage, so the test is false, while g++ leaves the name unmangled because of the block. `nm` shows `__divti3` for g++ and `_ZL8__divti3i` for clang++ [R].
- **Same cause, other spellings.** g++ -O0 exits 1 for all of these [R]:

| Form | cerastes |
|---|---|
| `using Div = ...` | verified with Silicon |
| `static decltype(other) __divti3;` | verified with Silicon |
| `static inline Div __divti3;`, with `__divti3` also called | verified with Silicon |
| a typedef in a namespace | accepted, reader only |
| a typedef in a nested `extern "C++"` block | accepted, reader only |

- **Fix, simplest and fail closed:** in C++, refuse every non-member function with internal linkage and a reserved name. That flips `__first` in this commit's own new test `reserved_name_mangled.cpp`, and nothing else that I know of.
- **Fix, narrower:** also refuse when a declaration takes its function type from a type name. I did not check that the IL keeps that for every spelling.
- **Goes with it:** a must-fail test of this form, and corrections to two sentences. Record 0076 item 8 says "a function whose type or name has C linkage". The `il-inventory.md` 836 section says that a `static` function of an `extern "C"` block has a type with C linkage.

## Should fix

**2. `S/frozen/q836` now refuses every program.** Its source tree `q836-dev` was removed, and that `include/` path is compiled in. Each file gives `#1696: cannot open source file "cerastes.h"` with exit 2 [R]. A probe script that counts exit 2 as "refused" would pass vacuously. Rebuild it from a kept checkout, or delete it.
- I worked around it with `A/cerastes836`, a copy of the same binary. Its 84-character `q836-dev` path is replaced by an equally long scratch path that holds `git archive` of the 836 commit.

## Notes
- **Test gap:** nothing pins `#ident` in a user header or in a C++ file. Both are refused today [R].
- **Lint:** `aw_v`, `aw_d` or `aw_l` assigned inside `if (false) { ... }` is accepted ("assigned once, before the loop"). The amount is then arbitrary, so Silicon can only fail more [I].

## Part 1: what I found sound [R]
- **Audit P's programs:** the three blocking items and `__divti3` in C are refused, each with the new text.
- **Register labels**
  - Refused: nested block, `for` header, `switch`, `if (0)`, an unread `static inline` or `CERASTES_PURE` body, file scope, pointer, structure, `auto`, and a label built by a macro or string concatenation.
  - Of 91 label spellings, none is accepted. The ones the front end does not know (`r16`, `ymm1`, `k1`, `" ebx"`) are its error #1118.
  - Without `register` the label is accepted. gcc and clang say they ignore it, and all binaries exit 0.
- **`#ident`:** 24 forms in each language, none accepted. They cover a function body, an annotation's argument, kept and dropped macro arguments, a user header, digraph, splice, comments, a macro as the string, and raw, wide and `u8` strings.
- **Reserved names, refused**
  - Functions: `extern "C"` in a block, a namespace and an unnamed namespace; a macro-pasted name; a declaration inside an `extern "C"` function; one before a system header's own, or after it.
  - Variables: block-scope `extern`, also in a lambda and in a template; `inline`, `thread_local`, `constinit`, `extern const`.
  - C: tentative definitions, typedef'd functions and function-pointer variables.
  - Also refused: redeclared `__builtin_*` and `__sync_*`, and an asm label that gives a reserved symbol.
- **Reserved names, accepted as they should be:** typedefs, tags, enumerators, members, parameters, locals, labels, macros and C++-mangled names.
- **Symbols against verdicts:** I compared `nm` with the verdict for 25 C++ linkage forms. The form of item 1 is the only accepted one whose symbol is the plain name.
- **vlibc:** defining `_Exit` or `__vlibc_bytes_equal` is refused. Repeating vlibc's own declaration is accepted.
- **System headers:** 189 of 189 one-header programs are accepted (61 in C23, 128 in C++20).
- **New tests:** I ran 13 of the 14 `negative/*.c` and `.cpp` tests' files through the reader. The 11 refusals report the line their header names. The two `error check` tests reach Silicon, which I did not run.

## Part 2: the last fix of B2 [R]
- **No path skips the settle step.** `encode_body` calls `settle_predicate_loops_of` after every body, also after earlier refusals. Its only early return before the body is read refuses the function.
- **47 programs in 87 runs:** uncalled and inline functions, nested loops either way round, `switch`, `if (0)`, after a `return`, around `goto`, `do` forms, `n` in the condition or measure or a `check`, two places, templates, lambdas, `constexpr`.
  - `frozen/c16` and `frozen/b2` give the same verdict on every one, so the fix accepts nothing new. No run ended in an internal error.
- **The 8 accepted ones** hold no predicate loop that names `n` without the pair. With Silicon, 2 verify and their `check(1 == 2)` twins fail. The other 6 are reported, for `permission`, `leak` or `precondition`.
- **If all three agreed wrongly:** the only way is `collect_local_uses` missing a use of `n`. It covers every expression and statement field of `Stmt`. A missed use would leave `*n` in the frame, so the loop body has no permission and Silicon reports it [I; Audit B2 injected exactly this into the Viper and saw it fail].

## Part 3: the lint of B2 [R]
Patch sha256 `535a4a87...`, applied to HEAD's `scripts/` in scratch. Its `lint_viper.py` and `lint_mutate.py` equal the worktree's.
- **Mutants:** 2,165 on the written atom over five files, 448 of Re-read B1R's kinds over two files, and about 65 multi-line ones.
- **Every form you named is refused:**
  - the framing row dropped, moved or weakened;
  - each of the ten atom rows dropped, weakened, swapped, over the formal, of another category, or after a leak row;
  - the separation row;
  - the unit over the guarded read;
  - `old` over the copy;
  - a changed exemption, and a second cell;
  - in a loop that leaves `*n` in the frame, any exemption or unit that names it.
- **What survives is not weaker than item 23:**
  - lines of records 0038 and 0045 (the `kv > none` rows, the value-kept line, the "aliased" lines), as in B1;
  - an exemption of `false`, which is stricter;
  - a getter over the bare cell;
  - the order of the amounts' assignments.
- **False refusals:** 325 files emitted with `frozen/c16` (the B2 tests, Audit B2's probes and mine, both modes), 0 refused.
- **The patch's 15 new tests** pass in my copy.

## Not reached
- `run_tests.py`, the corpus comparisons and the VIR self-test: not run.
- The full lint suites and the base corpus: I read only the lint-owner's logs. They show 0 failures and 15,534 files clean; the one problem in `base/st` is the missing MANIFEST.
- macOS symbol names, and the regeneration of `tests/` with the 836 build.

## Runs
- 19 full Silicon runs through `memrun`, at most 4 at a time; none hit a limit. The reader probes used the zero-timeout hook through `memrun`. The lint mutators ran 4 processes without it.
- No process of mine is left, and I changed nothing in the worktree. Copy `A/keep/` (five programs of item 1) if you want them for tests.

