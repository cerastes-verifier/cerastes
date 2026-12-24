# edg-fork-p report 3: Part U (bug drafts)

**Outcome.** Seven new upstream bug files, 0025 to 0031, with index rows; 0023 and 0024 reproduce again on unmodified
upstream `6c9d69db9f`. **One of them opens a wrong verification in cerastes at today's pin (0027, C mode).** Nothing
committed, nothing on GitHub.

## For you first: cerastes accepts and encodes the wrong program (0027)
- [R] `$S/p/u/cerastes/mul.c`: `#if 'a' * 'a' * 'a' * 'a' * 'a' != 8587340257` selects `R 2`, else `R 1`;
  `int f(void) [[cerastes::ensures(r, r == 2)]] { return R; }`. gcc-16 and clang-21 builds print `f() = 1`.
- [R] Today's `build/cerastes verify` passes the front end, the source scan and the encoder and emits
  `res := 2 ... assert res == 2` (`mul.c.vpr`); the same with `L'a'` (`lch.c`).
- [R] Silicon did **not** run: I made the `execve` of java fail with `strace -e inject` (no Silicon or java is my
  rule), so the driver stopped with exit 3 "Silicon could not be run".
- [I] So the verdict would be "verified": a wrong program. To settle it (needs the prover):
  `build/cerastes verify build/m5b/s2/p/u/cerastes/mul.c`.
- Why: EDG computes character constants in `#if` as `int`; cerastes suppresses diagnostic 61 ("integer operation
  result is out of range"); the scan's rule 0011 item 4 (c) covers `u`, `U`, `u8` constants only. C++ is fail closed
  (#61 stays an error: `mul.cpp`, `lch.cpp`).
- Choices (no cerastes change in this session, so it needs a home): (a) extend rule (c) to every character constant
  in a condition and in replacement lists (fail closed, over-refuses `#if X == 'a'`); (b) a fork fix of 0027; (c) both.
  I would take (a) first, then (b) to give the over-refusals back.

## Files (`internal/edg_bugs/`)
| No. | Bug | Wrong how | cerastes today |
|---|---|---|---|
| 0025 | paste with a `__VA_OPT__` right operand: no diagnostic | accepts invalid; a raw string's `_Pragma` runs | the scan refuses the shape |
| 0026 | `'` before the end of a line or of pasted text ignored | accepts invalid | line end refused; pasted `0x1'a'` accepted (`res := 26`), cannot be built natively |
| 0027 | character constants in `#if` not `intmax_t`/`uintmax_t` | **another group compiled** | **hole, above** (C) |
| 0028 | false requires-expression in a rescanned lambda is not false | accepts invalid / rejects valid | templates refused; M5 |
| 0029 | local class's default member initializers lost in a rescanned lambda | **wrong value, wrong overload, uninitialized read at run time** | templates refused; M5 |
| 0030 | concept lambda naming a requires parameter | **concept false; internal error in code generation** | concepts refused; M5 |
| 0031 | copy by constructor template taken as trivial | **wrong value and wrong code** (returns 1, gcc/clang 7) | refused; M5/M7 |

- The pp-number (2) and the line-end form are one bug (0026), with one cause [I from code]: `skip_digit_separator`'s
  `strchr` finds the NUL that begins a lexical escape. The line-end form needs no macro and was not known.
- 0027 is wider than lane I's reproducers: plain `'a'` arithmetic too. Integer literals are right.
- 0028 to 0030 say "M5 must not ..." for contracts; m5b.md's "Owed by M5" items 2 to 4 match.
- Causes: 0025, 0026, 0027 read in the source (lines in the files); 0028 to 0031 not investigated. No suggested fix
  was built or tested.
- Controls and modes are in each file; gcc 15.2.0 and clang 21.1.8 are the references (the gcc-16 run above aside).
  GCC rejects the run-time form of 0029 for another reason (it says so in the file).
- Already on M8's list of EDG differences: `u'a'` signed in `#if` (inside 0027) and 0024. The paste and the pp-number
  were notes in m5.md. Not re-run: that list's other items (lone CR, `#` after a comment, raw strings, GNU comma,
  2^63 in `#if`, `defined` in an argument, `-D` bytes, `__LINE__`).
- Not included: `bug-cpgen-group` (not one of the four; it is the fork's).

## To remove later
The detached worktree `$S/p/upstream` (in the fork clone: `git -C <clone> worktree remove`) and `$S/p/upstream-stock`.
The clone's own checkout was not changed. No process of mine is left. `internal/pending/m5b/record-drafts.md` shows as
modified in `$W`: not mine.
