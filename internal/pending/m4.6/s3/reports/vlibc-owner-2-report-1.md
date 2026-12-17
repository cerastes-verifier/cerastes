# vlibc-owner-2 report 1 (M4.6 session 3), 2026-12-16: the loop annotations of vlibc's `src/string.c`

**Outcome.** All six `vlibc_` bodies carry an invariant and a measure above each loop and verify as user code against the
header's contracts; the longest takes 88 s. vlibc's own `scripts/check.sh all` is green (6 configurations, 108/108 each).
Committed in the clone on `m4.6-v`: **`3e4d20f`** on top of `fd179cd` (local, no trailer). The clone's `include/` is unchanged:
`git diff --stat fd179cd -- include` is empty [R]. Changed files: `src/string.c` and `CLAUDE.md` (the clone). No header change
is needed. Nothing in the m4.6 worktree changed (`scripts/` untouched).

## 1. The annotations [R: `git -C <clone> show 3e4d20f`]

Each loop has its comment, then `CERASTES_INVARIANT(...)` and `CERASTES_DECREASES(...)` (nothing in an ordinary compiler):

| body | invariant | measure |
|---|---|---|
| `vlibc_strlen` | `i <= cerastes_strlen(__s)` | `cerastes_strlen(__s) - i` |
| `vlibc_memcpy` | `i <= __n && cerastes_forall(__vlibc_byte_same, dest, src, (size_t)0, i)` | `__n - i` |
| `vlibc_memcmp` | `i <= __n && cerastes_forall(__vlibc_byte_same, s1, s2, (size_t)0, i)` | `__n - i` |
| `vlibc_strcmp` | `i <= strlen(s1) && i <= strlen(s2) && cerastes_forall(__vlibc_byte_same, __s1, __s2, (size_t)0, i)` | `strlen(s1) - i` |
| `vlibc_strcpy` | `i <= strlen(src) && cerastes_forall(__vlibc_byte_same, __dest, __src, (size_t)0, i)` | `strlen(src) - i` |
| `vlibc_memset` | `i <= __n && cerastes_forall(__vlibc_byte_is, s, __c, i)` | `__n - i` |

One body change the annotations force: **`memcpy` and `memset` were `for (size_t i = 0U; ...; ++i)`; they are now `size_t i = 0U;`
before a `while (i < __n) { ...; ++i; }`**, because an annotation is read before the loop's own declarations exist (the
annotations page, "declare a loop counter before the loop"). The file's top comment and `CLAUDE.md` say so. The bodies are
otherwise unchanged (one `return`, no `break`, each `void *` converted once at the top, a comment above each loop).

## 2. Verification as user code [R: build/m4.6/s3/vlibc-owner-2/runs.log]

`gen.py` writes a scratch copy of each body from the clone's header and `string.c`: the six helpers verbatim, each `vlibc_` twin's
header contract on the definition under the name `my_<name>`, the body unchanged, and `char *`/`const char *` for every `void *` in
the signature (the encoder refuses `void *` in user code: `unsupported_type` and `unsupported_annotation` for `must_init` on a `void *`,
scratch1, which is item 15's job). Through `build/m4.6/s3/frozen/v1-vlibc/cerastes verify`, one run at a time, machine load 3 to 5
from other agents:

| body | result | wall |
|---|---|---|
| `my_strlen` | verified | 7 s, 8 s |
| `my_memcpy` | verified | 11 s |
| `my_memset` | verified | 9 s |
| `my_memcmp` | verified | 44 s |
| `my_strcmp` | verified | 88 s |
| `my_strcpy` | verified | 14 s |

Every one verified first try (all with the `(size_t)0` lower bound; `strcpy` also needs no hint for the ground row). No body is over
120 s. No body shape was refused beyond `void *` (above).

**Seeded faults** (one per body, `seeds/`; sanity that the proofs are not vacuous; they are not the item 15 twins):
`strlen` loop condition `|| i == 0U` (invariant-preserved, 11 s); `memcpy` `dest[i] = 0` (invariant-preserved, 31 s); `memset` `s[i] = 0`
(invariant-preserved, 15 s); `strcpy` terminator stored at `__dest[0]` (postcondition, 29 s); `strcmp` loop without the `!= '\0'` test
(invariant-preserved, 77 s); `memcmp` measure `i` (termination, 91 s). **A finding for the twin writers: `memcmp` faults in the
invariant or the result (`s1[i] <= s2[i]` in the loop condition; `result = a - a`; `i <= __n` in the condition) did not finish in 250, 100 and
280 s (killed: "interrupted"), although the correct body verifies in 44 s.** A `memcmp` must-fail twin therefore should seed a
fault that fails fast (the measure, as above), or its test will time out; the same may hold for a `strcmp` fault in the result, which I did not try.

The real file, `cerastes verify <clone>/src/string.c -I <clone>/include --std=c23` (frozen v1-vlibc): six `annotation_reserved_library`
errors, one per definition ("`vlibc_strlen` is vlibc's own function ... a program cannot define it"), and nothing else: the
annotations parse and the helpers resolve [R, output of that run]. Whether the `void *` bodies verify as vlibc source files is item 15's.

## 3. vlibc's native checks (clone `3e4d20f`, `include/` as `fd179cd`)

- Nine header forms, gcc-16 and clang-21, C23 and C++20, `-Wall -Wextra -Werror`, `-O0` and `-O2`, with and without
  `-D_FORTIFY_SOURCE=3` (`vlibc-owner/hc/run.sh`): 36 compilations each, 0 failed.
- `src/string.c` alone, C23, `-Wall -Wextra -Werror`, gcc-16 and clang-21 at `-O0` and `-O2`: 4 of 4 compile.
- **`scripts/check.sh all`**, with the side session's workarounds (a `make` wrapper that turns `-j` into `-j8`, first on `PATH`;
  clang-21's sanitizer runtime from `apt-get download libclang-rt-21-dev`, unpacked, overlaid on a copy of the resource dir,
  `CCC_OVERRIDE_OPTIONS=+-resource-dir=<scratch>/rt/res`; `VLIBC_CERASTES_INCLUDE_DIR` = the m4.6 worktree's `include`; nothing installed):
  gcc 108/108, clang 108/108, gcc-asan 108/108, clang-asan 108/108, gcc-tsan 108/108, clang-tsan 108/108. Every build's `string.c.o`
  is newer than the edited `src/string.c`, so the new text was compiled [R: build/m4.6/s3/vlibc-owner-2/vlibc-check-all.log]. All six
  configurations ran; none is "not run".

## 4. Notes for the orchestrator

- The clone's `build/` (ignored) holds the six configurations' build trees, their caches now naming the scratch `make` wrapper
  (`build/m4.6/s3/vlibc-owner-2/wrap/make`) as `CMAKE_MAKE_PROGRAM`: delete the six directories (or re-point them) when the session's
  scratch goes; they were the side session's directories, reconfigured here.
- A statement for the record text of item 15 (a [I] reading): the user-code scratch is a *necessary* not sufficient check; the real
  `void *` bodies add the item 12/15 conversion rule, which the encoder work must show.
- `scratch1` showed `void *` is refused in user code; `scratch2` used `char *`. The `(char*)__dest` casts on a `char *` are the identity
  there, so the byte-range conversion of item 12 is not exercised by these runs.

No process of mine is running. Files: clone `src/string.c`, `CLAUDE.md` (commit `3e4d20f`); scratch under
`build/m4.6/s3/vlibc-owner-2/` (`gen.py`, `v.sh`, `scratch1/`, `scratch2/`, `seeds/`, `runs.log`, `rt/`, `wrap/`, `hc/`).
