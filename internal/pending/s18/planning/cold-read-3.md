# Cold read 3 of S18's plan (Opus), on rule H in its accepted form

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

Read by hand at `813b96edfc`; nothing was run. **Pairs exist: four Blocking.** In each, `a.c` verifies one contract and `b.c` calls under another.

## Blocking

**B1. The premise is too weak.** It names only the `#include` lines of user headers.
- **System include.** Only `a.c` has `#include <limits.h>` above `#include "h.h"`. `h.h`: `#ifndef INT_MAX` / `#define INT_MAX 100` / `#endif`, contract `r == INT_MAX`.
- **Selected include.** The `#include` lines are identical, but only `a.c` has `#define FAST` above `#ifdef FAST` / `#include "n3.h"` / `#else` / `#include "n4.h"` / `#endif`. No header names `FAST`. `#define WHICH "n3.h"` with `#include WHICH` does the same.
- **Same line, different file.** `"h.h"` found in two directories.

*Change item 4:* "Two files for which the front end reads the same files, system files included, in the same order, …". List a differing system include as still trusted, here and on the page.

**B2. An accepted `#define` steers a protected header.** `a.c` (C23) has `#define _GNU_SOURCE`. `h.h`: `#include <limits.h>`, `#ifndef PATH_MAX` / `#define PATH_MAX 1024` / `#endif`, contract `r == PATH_MAX`. That is 4096 in `a.c` and 1024 in `b.c`, because strict mode hides glibc's value.
- Nets (i) and (ii) read user headers only, and 0011 exempts `#if`. `#ifdef` leaves no record.
- §1's exclusion ("0011 item 4's list") names five macros. `_XOPEN_SOURCE`, `_DEFAULT_SOURCE` or a system header's guard (`#define _LIBC_LIMITS_H_`) are outside it.

*Change item 1, either way:*
- **Add (iii):** the name is on no conditional line of a protected file the run reads. This closes it. The way out is a header holding the `#define`. It turns the planned `_GNU_SOURCE` must-verify into a must-fail, so the owner must hear.
- **Or exclude the class:** "any macro that a protected file tests". Then "nothing that a `.c` file writes can change how a header reads" (Context) is false and must go.

**B3. A contract that crosses the end of the header.** `h.h` ends `int cap(void) [[cerastes::ensures(r, r ==`. Below the include, `a.c` writes `3)]];` and `b.c` writes `4)]];`. Item 1 looks only above the include, 841 sees no name, and I found no rule on file boundaries.
*Add to item 1:* a declaration or contract that begins in a user header ends in that file.

**B4. `defined` in a command-line macro.** Both runs use `-DH='defined(N)'`; `h.h` has `#if H`; `a.c` has `#define N`. `N` is in no header's text, and an operand of `defined` makes no record. 0011 (h) accepts the form. §1 lists "`-D` macros in a header", but here the `.c` file's own `#define` differs.
*Change (i):* also no identifier of a command-line macro's replacement list, or of a protected file's macro holding `defined`.

## Should fix

- **Item 4, "the one thing a file may add afterwards", is false.**
  - `extern int table[];` with `cerastes_owns(table)`: the `.c` file's bound completes it. Add incomplete arrays to item 2.
  - C++: `extern const int N;` in the header, `inline const int N = 3;` below. `contract_variable` returns early on external linkage. This breaks the one definition rule, so keep that entry in "Still trusted". I did not check that EDG accepts it.
- **Item 2** should name the bodies of specification functions the contract reaches: a header predicate over `struct wrap` can own `w->s`, an opaque structure. In C the walk does not enter predicates (`contract_function`); 0076 says M6 must change that.
- **Commit 2's must-fails** lack the marker on a result: `CERASTES_OWNING struct stack *stack_new(void);`.
- **Context, `LOG_MODULE`: "no way out before M8" is wrong.** A private header that defines it and then includes `log.h` passes items 1 to 3.
- **Common programs refused but not named:** `#define FOO_IMPLEMENTATION` above a single-header library (same way out), and `#error` under a platform `#if`.
- **Item 1** does not say whether `#include_next` is an `#include` line.

## Notes

- **(a)** A paste reached from `#if` is refused by 0011 (f); a paste in ordinary text has its root in the header, so (ii) sees it. (i) has no keyword filter, so `#define int long` is caught. A program macro expanded in protected text is refused. Defining `CERASTES_H` is refused (`annotation_macro_changed`).
- **(c)** A redeclaration with another contract is an error (0006 item 6), as is a function typedef's; weak constants and `#pragma weak` are refused. A header's inline body is expanded when read, so a later `#define` cannot reach it.
- **(e)** Incomplete enumerations without a fixed type are refused. I found no pair through unions, pointers to pointers or flexible arrays.
- `pp_scan.cpp` is in `src/backend`, not `src/driver` (§1's table).
