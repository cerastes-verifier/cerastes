# A header that cannot be opened is passed by, and another file is read in its place

Found: 2026-12-28, in M5b "keep what was written", half B (question 2036). Reproduced on upstream `main`
(`6c9d69db9f`), Linux x86-64, `linux-clang-debug`. Status: fixed on branch `0047` (commit `2cf248d0f2`), merged
into the fork's `cerastes`; not filed.

Labels: `bug`, `preprocessor`

## Summary

The include search (`try_to_open_source_file`, `lexical.c`) passes `OFF_OKAY_IF_CANNOT_OPEN`, so a file that is
there but cannot be opened, for whatever reason, is treated as not there: the search goes on to the next directory of
the include path and reads another file, with no diagnostic. GCC and Clang stop with an error. `__has_include` of
such a name answers 0.

The reason can lie outside the header. The name that is opened is made absolute from the working directory, while GCC
and Clang open the relative one, so that a working directory below a closed directory (`EACCES`), or with a path
longer than the system allows (`ENAMETOOLONG`), lets every header of a relative search directory be passed by,
while GCC and Clang build the program.

## Reproducer

```sh
mkdir -p d1 d2
ln -s h.h d1/h.h
printf '#define FOUND2 1\n' > d2/h.h
cat > m.c <<'END'
#include <h.h>
#ifdef FOUND2
int second = 1;
#else
int first = 1;
#endif
END
cpfe -E --include_directory=d1 --include_directory=d2 m.c
```

**Actual:** the preprocessed text has `int second = 1;`: `d2/h.h` was read.

**Expected:** an error that `d1/h.h` cannot be opened, as `gcc-16 -E -Id1 -Id2 m.c` ("Too many levels of symbolic
links") and `clang-21` give it.

## Confirmation

What a header `h.h` in the first of two `-I` directories gives, with a real one in the second (GCC 16.0.1, Clang
21.1.8, upstream `6c9d69db9f`, an unprivileged user):

| `d1/h.h` is | GCC | Clang | upstream front end | with the fix |
|---|---|---|---|---|
| a file without read permission | error | error | reads `d2/h.h` | error |
| a link to itself | error | error | reads `d2/h.h` | error |
| a socket | error | error | reads `d2/h.h` | error |
| a directory | reads `d2/h.h` | reads `d2/h.h` | reads `d2/h.h` | reads `d2/h.h` |

With `__has_include` of a name of 256 characters GCC and Clang stop, and the front end answers 0. A working directory
whose parent has mode 000, or whose path is longer than 4096 bytes, was tried with cerastes (question 2036): GCC and
Clang build the program and run the arm that the header of the first directory selects, and the front end read the
second directory's header.

## Fix

The search goes on only where the file is not there: `ENOENT`, `ENOTDIR` (a part of the name that should be a
directory is not one, as for `<sub/x.h>` where `d1/sub` is a file) and a directory. Every other failure to open a
file of the search is a catastrophic "cannot open source file" error, with the system's reason. `__has_include`,
`__has_embed` and `#embed` use the same search.

One difference is left in the other direction: a search directory whose own name is too long is an error now, as in
GCC; Clang drops such a directory and goes on.

Tests: `tests/tests/changes/GH-include-cannot-open.sft.c` (a name that is too long: the harness cannot make a file
without read permission, and a loop of links does not survive being copied) and `GH-include-not-a-directory/`
(a search directory that is a file is passed by).

## Impact on cerastes

Unsound (question 2036): cerastes reads the program as its front end does, so a tree with a header it cannot open
is verified with the next header of the path, while the program that the same user builds with GCC or Clang has the
first header's contents (the working-directory cases), or one that another user builds does.
