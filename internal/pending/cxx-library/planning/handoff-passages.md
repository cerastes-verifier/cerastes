# Passages for `internal/handoff.md`, from the planning of the C++ library row (2026-12-26)

Not put into `internal/handoff.md` by the planning: S15's session writes the joined one. Whoever writes the next
handoff takes these in; the session that starts the row merges `main` first and reads them here if they are not there yet.

## For §1 (the state)

- **The C++ library row is planned** (`.claude/plans/cxx-library.md`, branch and worktree `cxx-library`, record 0083,
  questions 2100 to 2124): four sessions, likely five; three before M5. On Linux cerastes will read libstdc++ (the newest installed)
  by default, `--stdlib=` and `--compiler=` choose another, the success line names the library when the translation
  unit read it, a program may carry a check that the build runs too, vlibc gets an exact forwarding `<cstdlib>`, and the refusal of
  1615 ends in its session 3 (1617 with it). The planning commit is on `cxx-library` and holds documents only.
- **Order:** after the cerastes half of "keep what was written" is in `main`; sessions 1 to 3 before M5 verifies a
  program over a library class; session 4 (the compiler's answer, the build's check) beside M5.
- **Until its session 3 is in `main`,** every use of a C++ library class, type or macro rests on libc++ on Linux:
  record 0020's amendment, item 6 (the refusal of sizes, 1615; the stated gap of 1617) describes what holds.

## For §2 (the next session's first steps), when the row is next

1. Start condition: `main` holds the pin move's close and keep-written's cerastes half. Then, in the worktree
   `.claude/worktrees/cxx-library`: `claude --agent orchestrator --model opus --effort xhigh`, first message
   `The C++ library row, session 1, from Step 0 (.claude/plans/cxx-library.md)`.
2. Step 0 is a comparison (the plan's §3): the planning's list of tests that differ under libstdc++ was measured on the
   pin move's Commit 3 (`9ee8ac2ba2`), and keep-written changes some of those tests.

## For §3 (the owner's steps)

- **After each of sessions 1 to 3 of the row: push the branch** (or `main` once it holds them) and read the
  macOS job: bootstrap's table has one row there (libc++), the forwarder under Apple's libc++, the tests tied to libc++ run, `--stdlib=libstdc++`
  is refused, the `libstdc++` goldens are no orphans. No Mac is at hand, so that job is the only evidence for macOS.
- **`/home/matt/Documents/cerastes/vlibcpp`** (question 2119): its `CLAUDE.md` line 39 says to build with
  `clang++-21 -stdlib=libc++` "because cerastes's Linux front end reads libc++". After the row's session 2 the default is
  libstdc++; that line and the repository's checks are the owner's to change.
- **vlibc (session 1, part P):** one commit in `/home/matt/Documents/cerastes/vlibc` (the forwarder `cstdlib` in the
  shim directory, `#include_next` before the guard in `stdlib.h` and `string.h`, its `CLAUDE.md` and tests; question
  2123); the owner pushes it before cerastes's new pin can be fetched elsewhere (CI).
- **Installed packages the row needs on every test machine:** `libstdc++-16-dev`, `libstdc++-15-dev`, `libc++-21-dev`
  (present on this workstation and on the old computer on 2026-12-26; `scripts/ci-linux.sh` installs what CI needs).

## For §8 (open owner questions)

None from this planning: 2100 to 2106 and 2120 to 2123 are answered (2107 is void); 2108 to 2119 and 2124 are
settled by the planner for review
(`internal/questions.md`, "The planning of the C++ library row").
