# A header that is a character device (`/dev/null`) is passed by, and another file is read in its place

Found: 2026-12-28, in M5b "keep what was written", half B (question 2143). Reproduced on upstream `main`
(`6c9d69db9f`), Linux x86-64, `linux-clang-debug`. Status: fixed on branch `0046` (commit `63b0279891`), merged
into the fork's `cerastes`; not filed.

Labels: `bug`, `preprocessor`

## Summary

The front end accepts only a regular file as a source file (`fopen_with_result`, `host_envir.c`). A name that the
include search finds and that is a character device, for instance a header that is a link to `/dev/null` (a common
way to make a header empty), is treated as not there: the search goes on to the next directory of the include path
and reads another file. GCC and Clang read the device as an empty file. No diagnostic is issued, so a program is
compiled with contents that the other compilers never saw.

The same test makes the search pass by any other name that is not a regular file, a pipe among them: with a writer
at the pipe's other end GCC and Clang read what is written, and the front end reads the next file of the path.

## Reproducer

```sh
mkdir -p d1 d2
ln -s /dev/null d1/h.h
printf '#define FOUND2 1\n' > d2/h.h
cat > m.c <<'END'
#include <h.h>
#ifdef FOUND2
int second = 1;
#else
int first = 1;
#endif
END
cpfe -E -I d1 -I d2 m.c
```

**Actual:** the preprocessed text has `int second = 1;`: `d2/h.h` was read.

**Expected:** `int first = 1;`, as `gcc-16 -E -I d1 -I d2 m.c` and `clang-21 -E -I d1 -I d2 m.c` print it.

`#include "/dev/null"` alone is a catastrophic error, `cannot open source file "/dev/null": not a regular file`;
GCC and Clang accept it.

## Confirmation

What a header `h.h` in the first of two `-I` directories gives, with the second directory holding a real one
(GCC 16.0.1, Clang 21.1.8, upstream `6c9d69db9f`; the block device and the socket were tried as an unprivileged
user):

| `d1/h.h` is | GCC | Clang | upstream front end | with the fix |
|---|---|---|---|---|
| a link to `/dev/null` | reads nothing | reads nothing | reads `d2/h.h` | reads nothing |
| a link to `/dev/zero`, `/dev/full` | runs out of memory | reads nothing | reads `d2/h.h` | error, "not a regular file" |
| a pipe (FIFO) with a writer | reads it | reads it | reads `d2/h.h` | error, "not a regular file" |
| a link to `/dev/tty`, no terminal | error | error | reads `d2/h.h` | reads `d2/h.h` (as before) |
| a socket | error | error | reads `d2/h.h` | reads `d2/h.h` (as before) |
| a link to a block device that cannot be opened | error | error | reads `d2/h.h` | reads `d2/h.h` (as before) |
| a directory | reads `d2/h.h` | reads `d2/h.h` | reads `d2/h.h` | reads `d2/h.h` (as before) |

A character device other than the null device is not read, as the compilers differ in what they take from it: GCC
reads its contents (for `/dev/tty`, what is typed; for `/dev/zero`, until memory ends), Clang reads nothing.

The three rows that are "as before" are files that cannot be opened at all. They are passed by for the same reason
as any other file that cannot be opened (no permission, a loop of links, a name that is too long), which is a bug
of its own, [0047](0047-a-file-that-cannot-be-opened-is-passed-by.md): a user who can build such a program with GCC
or Clang exists there, and 0047's fix makes each of the three an error. A block device that the user can open was
not tried (it needs privileges); with the fix it ends the search with an error.

`#embed` of a device had the same form: the search passed the device by and read a file of the next directory.
GCC reads a device in `#embed` (`/dev/zero` with `limit(4)` gives four zeros), Clang rejects it ("device files are
not yet supported by '#embed' directive").

## Fix

`host_envir.c`: a source file may be the null device (a character device with the `st_rdev` of `/dev/null`), for
reading only; `fopen_with_result`, which other readers and writers use, is as before. `lexical.c`: the include
search no longer passes by a file that can be opened and is neither regular, the null device nor a directory, so
that the open is an error; the file of an `#embed` or `__has_embed` has to be a regular file (its size is taken
from the file system, which says nothing about a device), and another kind is a catastrophic error instead of
being passed by.

Tests: `tests/tests/changes/GH-character-device-header/` (a real header further along the path is not read),
`GH-character-device-other.sft.c` (`/dev/zero` is an error) and `GH-character-device-embed.sft.c`. The pipe case
has no test (the harness cannot make a pipe); it was run by hand.

## Impact on cerastes

Unsound (question 2143): cerastes reads the program as its front end does, so a tree in which a header is blanked
by a link to `/dev/null` is verified with the next header of the path, while the program that GCC or Clang builds
has none of its contents. Confirmed by runs: `#ifdef INT_MAX` behind a `limits.h` that links to `/dev/null`
verified the arm that no build takes.
