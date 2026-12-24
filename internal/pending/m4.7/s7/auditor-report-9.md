# Audit H, question 838 (commit `06bbcc8c`, `refs/tmp/m4.7-s7-c838`)

## Verdict
- **The commit does what it says.** Every definition of a listed name that I tried whose symbol is that name is refused. No accepted form replaces a library call. It only adds refusals, so it can go in as it is.
- **The family is not closed.** Three groups of library or runtime names can still be defined, are `verified`, and give a wrong binary. The first is wrong at -O0 with both gcc and clang.
- All three are older than this commit.
- **Your decision:** widen this commit or make a second one. Blocking 1 is the reverse of 838: the compiler replaces the program's call, or assumes what it does, instead of writing a call of its own. I count it because the briefing's item 1 asks for any library or runtime name that is accepted.

[R] = output I produced this session. Probes are in `/tmp/claude-1000/s/322064495391/scratchpad/a838/` (called `A/` below). I kept to my read-only role, so nothing is under `$S` and there is no report file there: save this text if you want it kept.

## Blocking

### 1. Names the compilers know as built-in functions: `abs`, `isalpha`, `toupper`, `ffs`, ...
The compilers put the library's meaning in place of the call, or drop the call because the library's function has no side effects.

`A/e/abs_plain.c`:
```c
#include <cerastes.h>
int abs(int x) CERASTES_ENSURES(r, r == (x < 0 ? 0 : x)) { return x < 0 ? 0 : x; }
int clamp(int x) CERASTES_ENSURES(r, r >= 0 && (x > 0 || r == 0)) { return abs(x); }
int main(void) { int v = clamp(-3); CERASTES_CHECK(v == 0); return v == 0 ? 0 : 1; }
```
- cerastes: `verified (3 functions; ...)`, exit 0 [R].
- gcc and clang, gnu23: **exit 1** at -O0, -O1, -O2, -O2 -fno-inline, -Os and -O3 -march=native [R].

`A/c/isalpha.c`, where a side effect disappears:
```c
static int g = 0;
int isalpha(int x) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g) && g == 1) { g = 1; return 1; }
int main(void) { g = 0; (void)isalpha(65); CERASTES_CHECK(g == 1); return g == 1 ? 0 : 1; }
```
- cerastes: `verified`. clang exits 1 at all six settings. gcc exits 1 at -O0, -O1 and -O2 -fno-inline [R].

**49 names, each `verified` in C with at least one wrong binary [R]:**
- **Absolute value:** `abs labs llabs imaxabs uabs ulabs ullabs uimaxabs`
- **Bit search:** `ffs ffsl ffsll ffsimax`
- **`<ctype.h>`:** `isalnum isalpha isblank iscntrl isdigit isgraph islower isprint ispunct isspace isupper isxdigit tolower toupper`
- **`<wctype.h>`:** the twelve `isw*` functions, `towlower towupper`
- **Strings:** `strcasecmp strncasecmp`; clang only: `strlcpy atoi atol atoll strtol strtoul`
- **Exit:** `_exit` as `int _exit(int)`; clang only, it crashes

**C++ with `extern "C"`:** I ran ten names.
- Eight are `verified` with a wrong binary: `ffs isalpha isdigit iswalpha labs strcasecmp strlcpy toupper`.
- `atoi` is `verified` and I saw no wrong binary.
- `index` is not verified.
- Inside a namespace `extern "C" int abs(int)` is also `verified`, and clang++ is wrong.
- A plain C++ `int abs(int)` has a mangled name and is right.

**Fix:** add these names to the same rule.
- **Also add names that gcc or clang report as built-in but for which I have no wrong verified program:** `index rindex isascii toascii alloca fork vfork execl execle execlp execv execve execvp gettext dgettext dcgettext strfmon strftime strtoll strtoull strtod strtof strtold posix_memalign memalign aligned_alloc putc putc_unlocked fopen fread umaxabs`, and the `printf` and `scanf` family. For `index` and `rindex` gcc is wrong natively, but my probe failed on a lifetime error.
- **How to regenerate the list:** `A/g/run.py` declares every candidate name with a wrong type and reads the compilers' warnings. It misses names that only LLVM's optimizer knows (`strlcpy`, `atoi`).
- **Refuse definitions only.** `tests/vlibc/abs_user_contract.cpp` and its negative twin declare `abs` with a contract and no body, and must stay accepted. A one-line grep found no definition of these names in `tests/` or `doc/`; that is not a full run.
- **`static` in C is not affected here.** The `static` probes I ran for these names were right at every setting. Refusing them too is only for simplicity.

### 2. Names that the C++ runtime calls before `main`
clang++ always links libstdc++, whose start-up code calls these by name and reaches the program's definition.

`A/f/x_btowc.cpp`:
```cpp
static int g = 0;
extern "C" int btowc(int x) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(r, cerastes_owns(g) && r == 0) { g = 1; (void)x; return 0; }
int main() { int v = g; CERASTES_CHECK(v == 0); return v == 0 ? 0 : 1; }
```
- cerastes: `verified`. clang++: **exit 1** at all six settings [R].
- Same result for `wctob`, `pthread_once` and `secure_getenv` [R].
- Variables: `int stdout = 3;` and `int stderr = 3;` are `verified`, and clang++ crashes (139) at all six settings [R].
- g++ is right in these probes because its binary does not load libstdc++. A program that uses libstdc++ should behave as with clang++ (inferred, not run).

**Fix:** add `btowc wctob pthread_once secure_getenv stdin stdout stderr`. `fflush` is also called by libstdc++ at exit; I have no wrong check for it.

### 3. Names that the linker defines: `_end`, `_edata`
The linker's own value silently replaces the program's definition.

`A/j/end2.c`:
```c
const int _end[2] = {7, 8};
static int get(int i) CERASTES_REQUIRES(0 <= i && i < 2) CERASTES_ENSURES(r, r == 7 + i) { return _end[i]; }
int main(void) { int v = get(1); CERASTES_CHECK(v == 8); return v == 8 ? 0 : 1; }
```
- cerastes: `verified`. gcc and clang -O0: **exit 1** [R]. `_edata` is the same [R].
- As functions, `int _end(int)` and `int _edata(int)` crash at -O0 (139) [R]. `_end` is `verified`; I did not verify the `_edata` function.
- `end`, `etext`, `_etext`, `data_start`, `environ` and `optind` gave right binaries. `__bss_start` is refused already.

**Fix:** refuse `_end` and `_edata`, or more simply every file-scope name that begins with `_` (C 7.1.3 reserves those). I did not check what that wider rule would flip.

## Should fix
4. **`tests/memory/negative/compiler_calls_wcslen.c` pins a claim it does not show.** Its comment says clang calls a definition that fits, but the program has no loop and exits 0 at clang -O1 to -O3 [R]. The author's `show/wc2` does exit 1 [R]. Use that shape in the test, or say in the comment that it pins the name only.
5. **`edg-backend-h-report-1.md` says gcc did not run the program's `memmove` "(the types differ)".** With `gcc -O2 -fno-inline`, both `compiler_calls_memmove.c` and `compiler_calls_static.c` exit 1 [R]. The rule is right; the sentence is wrong. The report also held `PROOF_PLACEHOLDER` under "Outcome" when I first read it.

## Notes
6. `mcount` is `verified`, and with `-pg` both gcc and clang binaries crash [R]. This needs an unusual flag, so it is a cheap addition to the list.
7. In C++ a `static` function of a listed name is refused although it is normally mangled. That fails closed, and the author already reported it.

## Sound
- **No name is missing for calls that the compilers write themselves.** I compiled 11,990 files from `tests/` and `doc/` with gcc and clang at six settings (140,964 objects; 2,916 did not compile) and listed each undefined symbol the file does not name [R].
  - Unlisted library names came only from glibc's header inlines (`putc getc vfprintf stdin stdout`).
  - The other names were `__`, `_U` or `_G` names, mangled C++ names, or the project's own.
- **Refused, all [R]:**
  - C: through a macro, `##`, a typedef'd type, `static`, `static inline`, `extern inline`, `CERASTES_PURE`, a user header, function-pointer variables, tentative definitions (plain, array, thread-local, after `extern`), a struct variable, a `static` variable
  - C++: `extern "C"` alone, in a block, in named, inline and unnamed namespaces, and after an earlier declaration; an unnamed-namespace function; plain, `inline`, reference, `const` and namespaced `extern "C"` variables
  - For other reasons: a `\u` name, a `system_header` header, a block-scope declaration
- **Accepted and safe, by `nm` with g++ 15, g++ 16 and clang++ [R]:** a global C++ function (`_Z7memmovei`), a namespace function with `using`, and `static int memmove` in an `extern "C"` block (`_ZL7memmove`). clang's own call stays an undefined `memmove`.
- **No over-refusal found [R]:** these stay accepted:
  - locals, parameters, members, a tag, a typedef and an enumerator with listed names
  - declarations without a body, repeated or from `<string.h>`, `<stdio.h>` and `<wchar.h>`
  - C++ data members, namespace functions and namespace constants
- **The commit's eight tests** give their expected verdicts and lines [R]. The diff adds no inhale or assume.

## Not reached
- C++ member functions, friend definitions, and a C++ `const` variable whose address is taken: each probe was refused for an unrelated reason.
- A `#line` trick: my probe was malformed.
- `std::` names beyond one probe. `namespace std { int move(int); int abs(int); }` is `verified`, but clang++ does not compile it.
- Other targets, `-m32`, lld, mold, musl and libc++. Floating-point names were left out as briefed.
- `run_tests.py`, the lint, `check.sh` and the doc build: not run.

## Runs
- About 215 probes through `memrun`, 4 at a time, with `frozen/c838` (checksums match): 150 exit 0, 8 exit 1, 57 exit 2. A first batch of 15 used a wrong option and was repeated.
- Compilers: gcc 15.2.0, gcc 16, clang 21.1.8.
- No process of mine is left, and nothing in the repository was written.

