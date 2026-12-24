# Re-read H2, question 839 (commit `821008451b`, `refs/tmp/m4.7-s7-c839`)

## Verdict
- **The commit does what it says and can go in.** Audit H's wrong programs are all refused, in C and C++. Nothing that must stay accepted is refused.
- **The library-name family is still not closed.** Three small groups still verify and give a wrong binary: `realloc` and `fegetround`; `move`, `forward`, `as_const`, `addressof` and `forward_like` in `namespace std`; and three names of the dynamic loader. I expect the fix to be five table entries and one new rule.
- **I made a mistake in your worktree, now cleaned up.** See the next section.

[R] = output I produced this session. `A` = `/tmp/claude-1000/s/322064495391/scratchpad/a839`. I kept to my read-only role, so there is no report file under `$S`: save this text.

## My mistake: stray files in the worktree root
- **What happened:** a wrong `awk` command of mine (`print … > …`) created 289,718 empty files in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7`, named like `192548: 24`. They were there from about 19:16 to 19:19 UTC.
- **Cleanup:** I stopped the process. I deleted only files that were empty, dated within that window, and named exactly as my command would name them. All 289,718 matched and none was tracked.
- **State now:** `git status` shows the same seven entries as before. No such name is in the index, `HEAD`, `m4.7` or any `refs/tmp` commit [R].
- **Possible effect on others:** a `git status`, `git add` or directory listing by another agent in those minutes may have been slow or listed them.

## Blocking (all older than this commit)

### 1. `realloc` and `fegetround` are missing from `compiler_knows` (`src/backend/encode.cpp`)
`A/n/realloc4.c`:
```c
#include <cerastes.h>
static int g = 0;
int* realloc(int* p, unsigned long n)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 1 && r == nullptr)
{ g = 1; (void)n; return nullptr; }
int main(void)
{ g = 0; int* q = realloc(nullptr, 4UL);
  CERASTES_CHECK(g == 1); CERASTES_CHECK(q == nullptr);
  return g == 1 && q == nullptr ? 0 : 1; }
```
- cerastes: `verified`, in C and as `extern "C"` in C++ (`realloc5.cpp`) [R].
- clang and clang++: **exit 1** at -O1, -O2, -O3 and -Os; right at -O0. `clang -O2 -fno-builtin` exits 0 [R].
- gcc and g++ are right.
- `realloc` is not in vlibc's reserved list either (`abort calloc exit _Exit free malloc memcmp memcpy memset strcmp strcpy strlen`).

`A/m/fegetround.c` is the `isalpha` shape: `int fegetround(void)` sets `g = 1` and returns 7, and the caller drops the result and checks `g == 1`.
- cerastes: `verified` in C and C++ [R].
- gcc 15 and 16: **exit 1** at -O0 and -O1. g++ 15: exit 1 at all five settings. `gcc-16 -O1 -fno-builtin` exits 0 [R]. clang is right.

**Fix:** add both names. Only their definitions need refusing: `static` forms ran right, and `tests/memory/negative/reject_realloc.c` and `reject_realloc_cast.c` only call `realloc`.

### 2. `move`, `forward`, `as_const`, `addressof`, `forward_like` in `namespace std`
g++ folds a call of these to its argument when the types are pointers.

`A/m/std_move.cpp`:
```cpp
#include <cerastes.h>
namespace std
{
int* move(int* p) CERASTES_ENSURES(r, r == nullptr) { return nullptr; }
}
int main()
{ int a = 1; int* q = std::move(&a); CERASTES_CHECK(q == nullptr); return q == nullptr ? 0 : 1; }
```
- cerastes: `verified` for all five names [R].
- g++ 15: **exit 1** at -O1, -O2, -O3 and -Os. g++ 16: exit 1 at -O1 and -O2. Both are right at -O0 [R].
- The control here is `-fno-fold-simple-inlines` (exit 0). `-fno-builtin` does not help [R].
- clang++ does not compile them ("unsupported signature").

The commit misses these because the names are mangled, so `symbol_is_name` is false.

**Fix:** refuse every definition a program puts in `namespace std`, which [namespace.std] makes undefined behaviour anyway. No file in `tests/` or `doc/` contains `namespace std` (grep) [R].

### 3. Names that glibc's start-up looks up in the program
- **Function `_dl_audit_preinit`** (`A/n/preinit.c`, the `btowc` shape): `verified`. gcc, gcc 16, clang and the C++ compilers all **exit 1** at every setting [R].
- **Variables `int _rtld_global = 3;` and `int _rtld_global_ro = 3;`** (`A/n/rtld.c`, `rtld_ro.c`): `verified` in C and C++. Every binary crashes (139 and 136) at every setting [R].

Nobody would pick these names by accident, but they are wrong in plain gcc C.

**Fix:** add the three names to `runtime_uses`. A rule for every `_x` name at file scope would flip `tests/memory/reserved_name_near.c` and its twin, which define `int _x`.

## Should fix
4. **The three new messages end in a broken sentence.** The code adds its usual ending to a full sentence: "…so a program cannot define it (C23 7.1.3, POSIX): **give yours another name is not supported by "cerastes verify" (decision 0012)**" [R]. The advice is there but reads wrongly. Word them as noun phrases like the first table's, or report them without the ending.
5. **`getenv` with `-static`.** `A/m/getenv_s.c` (the `btowc` shape) is `verified`. gcc and clang binaries exit 1 with `-static` and 0 without it [R]. It is a common name, so I would add it to `runtime_uses`.
6. **`doc/modules/ROOT/pages/verifying.adoc:1960` covers only the compiler-known names.** It does not say that `stdout`, `stdin`, `getc`, `fflush`, `btowc` or `_end` are refused too.

## Notes
7. A **variable** named `_exit` is accepted and crashes with `-static` only [R]. The other 95 `compiler_knows` names are harmless as variables [R].
8. `runtime_uses` is tested only through the variable `stdout`, and `linker_defines` only through a variable. The function path of both has no test in the commit; my probes show it refuses.

## Sound
- **Point 1:** every Audit H program that verified with a wrong binary is now refused, in both languages. That covers `c/`, `e/`, `f/`, `i/`, `j/`, `p/` and `v/`, including a namespaced `extern "C" abs`, `mcount`, `_end` and `_edata` as arrays and functions [R].
- **Point 2, how far the search went:**
  - I defined 3,206 names (glibc, libm, libgcc and loader exports, the compilers' built-in lists, and LLVM's library names as I know them) with 60 signatures. I compiled them with gcc 15, gcc 16 and clang at -O0 to -O3. Only `realloc` and `fegetround` differed [R].
  - Start-up: I tested 121 names that the libraries or start files refer to, each as function and variable, with clang++, g++, g++ with libstdc++ forced, and `-static`. Only the names in items 3 and 5 were reached. No further name is reached after `main` [R].
  - `isnan`, `isinf` and `signbit` with integer arguments did not compile everywhere and are not fully covered.
- **Point 3:**
  - `abs_user_contract.cpp` is `verified`, and its negative twin gives `error postcondition @ L16` [R].
  - A declared `isdigit` with a contract, called, is `verified` in C23 and C++20; the wrong check fails [R].
  - `<ctype.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<wchar.h>` and `<wctype.h>` are accepted in both languages [R].
  - They are also accepted with glibc's inline bodies active: `putc_unlocked`, `getc_unlocked`, `putchar`, `fputc_unlocked`, `getchar`, `vprintf` [R]. The preprocessed output had no inline `getc` or `putc`.
- **Point 4:**
  - Accepted, and right natively: locals, parameters, members, tags, a typedef and enumerators with listed names; global variables `index`, `abs`, `printf`, `isdigit`, `alloca`; namespace functions `abs`, `printf`, `fflush`, also through `using` and an inline namespace [R].
  - clang does not compile a C global `int printf`.
  - My C++ global-variable probe failed its check, but it fails the same way with neutral names, so that is not this rule.
- **The commit's nine tests** give their expected verdicts and lines in every mode [R]. The native claims in the comments of the five refusal tests hold [R].
- The diff adds no inhale, assume or axiom.

## Not reached
- Other targets (gcc expands more `<fenv.h>` functions on PowerPC, from memory), `-m32`, musl, libc++, lld and mold.
- Floating-point signatures, which cerastes refuses.
- `run_tests.py`, the lint, `check.sh` and the doc build: not run.

## Runs
- About 255 verifier runs through `memrun`, at most 4 at a time, with `frozen/c839` (checksums match).
- Compilers: gcc 15.2.0, gcc 16, clang 21.
- No process of mine is left. Finished at 19:29 UTC, inside the time box.

