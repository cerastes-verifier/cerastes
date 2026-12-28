# Audit G (Opus): the EDG fork reads a character device as a source file (820f86f735, merged as 2242292c51)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written; S = W/build/m5b-keep-written/b2; G = S/auditor-G; FK = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork.
Builds: S/frozen/f3 (has the fix; I checked its SHA256SUMS) and S/frozen/base. Compilers: gcc-16, clang-21.

## Verdict

**The diff does what it says for `/dev/null`, and I found no regression in it.** Question 2143's program verified wrongly on base. On f3 the wrong contract fails and the right one verifies (Silicon).

**The hole class is not closed.** Two older roads still end in a wrong `verified` on f3 as well as on base. I found neither logged in `internal/` or `doc/`.
- **Item 1** is in the flag line this commit edits, and it contradicts a sentence of bug file 0046.
- **Item 2** is a driver default that has nothing to do with devices.

Neither makes f3 worse than the current pin. My recommendation is to put item 1 into this fork change before the pin moves, since its suites would otherwise run twice. Item 2 is one option in the driver.

## Blocking (unsound, older than the diff, both run to `verified` with Silicon)

**1. A header that "cannot be opened" is still passed by in silence, and the same user can build the program at that moment.**
- **Where:** FK/src/lexical.c:7425-7429 keeps `OFF_OKAY_IF_CANNOT_OPEN`. FK/src/host_envir.c:1571-1580 maps every errno except ENOENT to it.
- **Why the compilers differ:** `fopen_interface` opens an absolute name made from the working directory (`resolve_file_name`, host_envir.c:5553). The compilers accept the relative name. So EACCES or ENAMETOOLONG can come from the working directory's prefix alone.
- **Program** `/abs/w1.c`:
```c
#include <cerastes.h>
#include <n.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef FOUND2
    return 1;
#else
    return 0;
#endif
}
```
- **Set-up:** `<cwd>/d1/n.h` is an ordinary file without the macro. `/abs/d2/n.h` has `#define FOUND2 1`.
- **Command, run in `<cwd>`:** `cerastes verify /abs/w1.c -Id1 -I/abs/d2`

| working directory | base | f3 | gcc and clang binaries |
|---|---|---|---|
| ordinary | postcondition error | postcondition error | print 0 |
| its parent has mode 000 (entered before) | **verified** | **verified** | build, print 0 |
| its path is longer than 4096 bytes | **verified** | **verified** | build, print 0 |

- **Reach:** the primary file must be given by an absolute name; a relative one should fail to open too (from the code, not run). A job started by another user below a closed directory is the realistic case.
- **Also passed by on f3:** an unreadable header, a link loop, a socket, a directory without search permission. Both compilers stop on each, so the same user builds nothing. Another user, such as root, may read the unreadable header.
- **Fix:** pass by only ENOENT, ENOTDIR and a directory; make every other failure an error. Those three are the cases where I saw both compilers go on. ENOTDIR must stay passed by: `<sub/x.h>` with `d1/sub` a regular file is read from `d2` by both compilers. ENOTDIR now lands in `OFR_CANNOT_OPEN`, so it has to be told apart.
- **Correct in bug file 0046:** "In the rows 'as before' no program is built by either compiler" holds for the table's rows that I ran, but not for this failure kind. The commit message's "none of a regular file, a character device and a directory ... ends the search with an error" is also too wide: a socket is still passed by.

**2. `#include <foo>` without a suffix reads `foo.stdh` from an earlier directory.**
- **Where:** FK/src/host_envir.h:2261, `DEFAULT_INCLUDE_FILE_SUFFIX_LIST "::stdh:"`, used in `search_for_input_file`. The driver does not override it (W/src/driver/verify_main.cpp, the EDG option list).
- **Program:** as in item 1, with `#include <foo>`. `d1/foo.stdh` holds `#define FOUND2 1`; `d2/foo` holds a comment.
- **Command:** `cerastes verify s.c -Id1 -Id2`, and the same for `s.cpp`.
- **Result:** base and f3 both say **verified**, in C and in C++. The gcc and clang binaries (built as C) print 0. With `d1/foo.h` instead of `.stdh` the answer is right.
- **Fix:** pass `--incl_suffixes=::` from the driver. On f3's cerastes-fe this reads `d2/foo`. `--incl_suffixes=:` breaks the include, and an empty value is refused.
- Files left in G/sfx/.

## Should fix

**3. Accept only the null device, not every character device** (host_envir.c:1535-1552, `S_ISCHR`).
- clang reads the devices I tried as empty (`/dev/zero`, `/dev/urandom`, a terminal). gcc and f3 read their contents.
- `h.h -> /dev/tty` on a terminal with typed text: f3 and gcc read the text, clang reads nothing. That is a new silent difference from clang. Base read `d2/h.h`, which was also wrong.
- `/dev/zero`: f3 allocates until memory ends ("out of memory" in 4.7 s under my 3 GB cap). Without a cap it would take the machine's memory. gcc does the same.
- Comparing `st_rdev` with that of `/dev/null`, and making any other device an error, closes both.

**4. Tests are missing.**
- **cerastes:** I found no test under W/tests with a header linked to `/dev/null` (no link in the tree; the one file naming it is a string-literal test). Invariant 2 asks for a must-verify and a must-fail. G/v/w1.c and G/v/w1ok.c are such a pair, with `d1/n.h -> /dev/null`.
- **Fork:** the header test shows that the device is found. It does not show that a real header further along the path is not read, which was the bug. The changed pipe behaviour has no test; the bug file says so.

## Notes

**5.** Driver over-refusal: a blanked header counts as the program's own file even in a system directory, because its canonical path is `/dev/null`. Text above such an include is therefore refused (seen with a `-I` directory; the system-directory case is from the code).

**6.** `#embed` and `__has_embed` of a device: f3 stops with an error. gcc accepts both. clang refuses `#embed` but answers `__has_embed` (2, empty). Base read the next file. This is fail-closed.

**7.** Races, from the code only: the type test uses `stat` by name after `fopen`, not `fstat`. A header found earlier and gone at a later include is searched for again, so the next directory's file can be read. A file that vanishes between the open and the test is now an error, which is better than before.

**8.** Two byte-identical `#pragma once` copies with one modification time: f3 verifies, clang's binary prints 1, gcc's prints 0. This is already recorded as open (record 0011, near line 481; internal/notes/m8.md:815).

## The four questions

**(1) Roads.** f3 agrees with gcc and clang on `/dev/null` for:
- `#include` with `<>`, with quotes and with an absolute name; `#include_next`; `__has_include`; `__has_include_next`;
- `--preinclude` against `-include`;
- repeated includes, and several names of the one inode;
- a device at nesting depth 12, past the limit of 8 open files where files are closed and reopened by name.

Other roads:
- `#import` is an error on both builds (fail-closed).
- `import <n.h>;` is an error on both builds.
- `__has_include` is refused by the driver.
- **Include cache:** it stores names and "not found" per directory, and nothing in it is specific to devices.
- **Inode test:** it can only suppress a file that has a guard or `#pragma once`, which an empty file never has.
- **Precompiled headers and header maps:** the verify command line has no option for them; read, not run.

**(2) Driver.**
- `/dev/null` is read as empty there too. A link to it is a verified file, never a system file.
- With the hook, these reach Silicon as they should: several names of the device in one program, a device inside a user header, one reached through a system header, C and C++. The "two ways" and file-list checks did not misfire.
- A primary file that links to `/dev/null` gives "nothing to verify".
- Text above the include is refused, as for any header.

**(3) Errors on f3.**

| `d1/h.h` is | f3 | gcc and clang |
|---|---|---|
| a pipe with a writer | error (also under `__has_include`) | read it |
| no read permission, link loop, socket | passes by | stop |
| a directory, a dangling link | passes by | pass by |

- `__has_include` of a name longer than the system allows: f3 answers no; both compilers stop.
- With too few file descriptors, `#include` ends in an error.
- What can still be passed by where a compiler reads it: item 1.

**(4) `fopen_with_result` unchanged: true.** It calls the same body with `character_device_allowed=FALSE`, and the condition then equals the old one. Its callers (host_envir.c:1727 and 1787, error.c:6056, modules.c:246 and 312) still accept regular files only. The device is allowed only through `open_source_file`.

## Reproduced and not reproduced

- **Reproduced from bug file 0046:** the rows `/dev/null`, `/dev/zero`, pipe, socket and directory; the `#embed` paragraph for a link to `/dev/null`. I used base in place of upstream.
- **Not reproduced:** the upstream column on an upstream binary; `/dev/full`; `/dev/tty` without a terminal; block devices; `#embed` of `/dev/zero` with `limit(4)`; the fork's tests and six suites (running elsewhere).

## Not reached

- macOS.
- Working directories whose path the system cannot report.
- `cerastes verify` itself on a terminal device (only the front end was run).
- Names with non-ASCII bytes beyond three probes: no wrong file was read; one Latin-1 header name is an error on both builds.

## Housekeeping

- Scratch is in G (4.6 MB): `cmp.sh` and `runin.py` rerun the comparisons. I removed item 1's working directory, so `x/top/cwd/d1/n.h` has to be made again.
- I started configuring a build of my own before your message about f3; it failed at configuration and I deleted it.
- One early command used `cd` into G/p, which is inside W, against the briefing. It changed nothing outside G.
- No process of mine is left. No `advisor` or `counsel` call.

