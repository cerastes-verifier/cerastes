# Audit 649 report (M4.6 session 6): a string literal lent to a range atom at a nonzero offset

Verdict: **PASS. Blocking list: empty.** No wrong program verified in 110 probe programs. Two should-fix items are tool
failures (exit 3) on wrong programs, both fail closed and both specific to this route (the first lent cell past the
extent); one should-fix is test gaps.

Audited 2026-12-18 12:10 to 12:31 New York time. W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6.
Binary: `W/build/m4.6/s6/frozen/c2/cerastes` after `. W/build/env.sh` and `. W/build/m4.6/s6/frozen/c2/env.sh`,
`verify <file> --keep-vpr --timeout=100`, at most two runs at a time. Marks: [R] run or read by me this session;
[I] inferred. The advisor was not called. Nothing was written into the repository.

## What I read [R]
- Record 0075 item 10 with (c), (i), (k), (l); `W/build/m4.6/s6/design-640.md`; the re-read FIX5 report, issue 1.
- `W/src/backend/encode.cpp:25466-25501` (the classification). `git diff e51c70e7 -- src/backend/encode.cpp` has no
  changed line that names `range_atom`, `cell_atom`, `single-cell` or `atom_element_`: the block is Commit 5's.
- `W/src/vir/lower.cpp:13284-13308` (`literal_share`, `literal_lend_cap`), `13350-13389` (facts row, group rows),
  `13484-13496` (`literal_rooted`), `17781-17803` (`lent_from_literal`).
- The emitted Viper of the pin `lit_reads_elem_subscript.c` (whole file) and the caller's rows of four probes.

## Why the route is sound [R for the Viper text, I for the argument]
The lend is an ordinary Viper method call: the callee's `requires` (non-null, `0 <= k`, `0 <= n`,
`offset + k + n <= len`, the two quantified `acc` rows over `[offset + k, offset + k + n)` at `amt`, the flag and
type-range rows, `acc(lv, amt)`) is exhaled by Silicon, whatever the caller's own rows say. The only trusted text is
the `Block` domain's four tagged axioms and `program_start`: per literal `write / (L + 1)` of the cells `[offset, offset + size)`, one value row per byte, and
`offset + size <= len` (an inequality: no cell past the extent is given, and none is provable, since a model with
disjoint blocks always exists). At most `L` groups cover a cell, so no cell reaches `write`. The kept Viper of all
probes contains no `inhale` and no `assume` (`grep -c` over `out/*.vpr`: none). Not audited here: that
`program_start`'s bytes are the front end's for every literal form (Audit C1's subject; my value probes are (2)).

## The attacks (all [R]; programs in `p/`, `p2/`, `p3/`, `p4/`, logs and Viper in `out/`, the table in `results.txt`)
Counts: 110 programs, one run each at `--timeout=100`: 28 exit 0, 59 exit 1, 19 exit 2, 4 exit 3 (two internal
checks, two timeouts); one timeout rerun at 300 s; two direct Silicon runs on kept Viper.
Every exit 0 is a correct program that I checked by hand, and each has a failing twin.

(1) Cells inside the extent, the cap.
- `reads_range(s + 2, 2)`, `reads(s[1])` with `"abc" + 2` (cell 3), `reads(s[i])` with `i == 3`,
  `reads_range(s + k, n)` with `(2, 2)`, `reads(s[0])` with `""`, `reads_range(s + 4, 0)`: verified.
- Past the extent, `permission` at the call: `reads_range(s + 2, 3)` (the briefing's case), `reads_range(s + 3, 2)`,
  `reads_range(s + 5, 0)`, `reads(*(s + 4))`, `reads(s[2])` with `"abc" + 2`, `reads(s[0])` with `&"abc"[4]`,
  `reads(s[i])` with `i == 4`, `reads_range(s + k, n)` with `(2, 3)`, `reads_range(s + 2147483647, 1)`.
- `"abc" + 5`: `out-of-bounds` at the argument. `"abc" + i` with `0 <= i <= 3` and `reads(s[1])`: `permission`;
  `-1 <= i`: `out-of-bounds`; `&"abc"[i]` with `0 <= i <= 3`: `permission`.
- Equal literals beside it: three calls `f("abc")` (L = 3); `f(p) + f(q) + f("abc")` with two pointer locals tied to
  equal literals; `g("abc", q)` and `g(p, "abc" + 1)` with two read parameters; a callee that itself holds an equal
  `"abc"`: all verified, no exit 3. In the kept Viper I read (the pin and four probes, one atom each) the amount
  is `min(m, write / (L + 1)) / 2`, `m` the liveness cell's permission for a written literal.
(2) Value rows. Verified with the right value and `check` fails with a wrong one: `"a\0bc"` cell 3 (99) and
  cell 4 (0), cell 5 is `permission`; `"a\xff"` cell 1 is -1, not 255 (C and C++); `"ab" "cd"` cell 2 (99), cell 5
  `permission`; `"a\101\n"` cell 1 (65); `f("abc")` and `f("abd")` give 99 and 100; in a loop three calls sum to 294
  and the invariant `t == 97 * i` fails.
(3) Owned atoms. `owns(s[0])`, `owns(s[3])`, `owns(*(s + 2))`, `owns_range(s + 1, 2)`, `owns(s[i])` with `i == 1`:
  `permission` at the call ("needs to own ... without owning it"). `owns_range(s + 1, 0)` with a body that writes
  `s[1]`: the callee fails (`out-of-bounds` and `permission`). `char *q = "abc"; own(q + 1)`: `permission`.
  `g(q, q + 1)` with `reads(s[1]) && owns(t[0])`: `permission`. Refused before any lend (exit 2): a cell atom beside
  a range and two element atoms on one parameter (decision 0060 items 1 and 3, so design 640's D640-2 combination
  cannot be written today), `requires reads(s[1])` with `ensures owns(s[1])` (0060 item 1), a cast that drops
  `const` in the callee (0012), `(char *)"abc"` in C++, a literal for `const unsigned char *` or `const int *`.
(4) Giving back. `requires` only: `permission` at the end of `h` ("does not give back the share of the string
  literal"), also for a declared callee followed by a read of `q[1]` (the read itself is fine: the holder keeps half).
  With `ensures`: `f(q); q[1]; f(q); q[3] == 0` verifies; the wrong value fails `check`.
(5) Pointer locals (item 10 (k)) and variable offsets. `const char *q = "abc" + 1; f(q)` with `reads(s[1])`: 99
  verified, 98 fails; with `reads(s[3])`: `permission` (C and C++). `f(q + 2)` with `reads_range(s + 1, 2)`:
  `permission`; with `(s + 1, 1)`: 0 verified. `q` tied to `"abc"` or `"abcdef"` by a branch: `reads(s[5])` is
  `permission`, `reads(s[3])` verifies with `v == 0 || v == 100` and fails with `v == 0`. `reads(s[i])` with
  `i == -1` (with or without `"abc" + 1`): `permission`. `reads_range(s - 1, 2)`: refused (0065 items 1 and 8).

## Blocking
None.

## Should fix
1. **Exit 3 with "cerastes bug" on a wrong program (fail closed).** `p2/h08p_callee_holder_past.c`: `f` has
   `reads(s[4])` and names a literal of its own (`const char *t = "xyzwvuts"`), `h` calls `f("abc")`. Output: the mapped
   `permission` error at the call, and `internal check: Silicon's own check of the precondition of 'f' (cerastes bug:
   ... insufficient permission to access loc(block_of(t__0), k).v_schar`, exit 3. The same through a pointer local
   (`p4/k06_local_past_callee_holder.c`). [R] Silicon on the kept Viper (`sil/h08p.vpr`, the harness's options with
   one verifier) reports three errors: the in-block row (line 204), the row "the first cell has some permission"
   (line 205), and the call's precondition (line 215); the rows between them (206 to 214) pass. [I] Cause: the two failed
   rows are assumed afterwards, and with a second literal block held the assumption "the cell past the extent has
   permission" is satisfiable by that cell being a cell of the other literal; the caller's share rows then pass at
   half a group share, and the call needs the callee's whole group of that literal plus the lend of the same cell.
   Route-specific: the offset 0 form (`reads_range(s, 5)`, same callee, `p4/k05`) gives exit 1 only, because its
   first cell is inside the extent. Record 0075 item 10 (l)'s "a cell past it fails `permission` at the call" holds
   here only together with a tool failure. Where [I]: the rows of a range lend in `W/src/vir/lower.cpp` (the block
   that starts near 17781); I did not locate the emission of the two rows.
2. **A timeout instead of `permission` once three literals are held (fail closed).** `p3/k01p_equal_three_past.c`
   (two calls `f("abc")` then `f4("abc")` with `reads(s[4])`): `Silicon did not finish within 100 seconds`, and again
   at the default 300 seconds (`out300/k01p.log`), exit 3. Three distinct literals do the same
   (`p4/k09_distinct_three_past.c`, 100 s). With two literals the same program takes 15 s and reports `permission`
   (`p4/k07`); with three and the offset 0 form (`reads_range(s, 5)`, `p4/k08`) 12 s and `permission`. [R] It is not
   a proof: Silicon with `--numberOfErrorsToReport 1` on `sil/k09.vpr` reports the in-block row of that call (line
   267) in 5 s. [I] Same cause as item 1: the search after the assumed rows over three blocks that may alias. A user
   who writes one out-of-extent element lend in a function with three literals gets no diagnostic at a C line.
3. **Tests (invariant 2).** The session's pins lend a written literal at offset 0 of the argument to a constant
   element or offset atom. Not pinned, and behaving as (l) and (k) say in my runs: (a) a pointer local tied to a
   literal, at an offset or not, passed to an element atom or an offset range (`grep` over `tests/memory/**/lit_*`:
   no file has both; the briefing's item (5)); (b) an argument at an offset together with an atom offset
   (`f("abc" + 2)` for `reads(s[1])` and `reads(s[2])`); (c) a variable index (`reads(s[i])`, in and past the
   extent); (d) the callee that holds a literal (item 1's shape, and its verifying twin `p2/h08`); (e) three
   literals held (item 2's shape). (d) and (e) would have shown items 1 and 2.

## Notes
4. Record 0075 item 10 (l) says "`k` a constant"; `reads(s[i])` with a parameter `i` takes a literal as well
   (`p/a06*`: verified at 3, `permission` at 4 and at -1). The record is narrower than the behaviour, soundly.
5. The headers of the session's pins cite "item 10 ((k) ...)"; the amendment is (l). `internal/encoding.md` has no
   line for question 649 or (l) (`grep -n "649\|(l)"`: no hit). The comment at `encode.cpp:25466-25467` and the
   refusal's text still describe "a range atom (the literal's extent)" and `reads(*p)`, `owns(*p)` without saying
   that an element atom is the range kind.
6. `(q + 1)[1]`, `(("abc") + 2)[2]`, `("abc")[2147483647..2147483647 + 1)` are the message spellings: correct, noted
   only for the docs.

## Reproduced / not run
- Reproduced: `tests/memory/lit_reads_elem_subscript.c` verified (my copy `p/base.c`). The other pins were not run
  as files; equivalents of each were (`*(s + 1)`, `reads_range(s + 1, 1)`, `s[3]`, past the extent, a wrong value,
  `""`, an owned element atom).
- Not run: `run_tests.py`, `check.sh`, the VIR self-test, `lint_viper.py`, `format.sh`; `--strict-init` and
  `--strict-owner`; most probes in C++20 (nine were); a `const` array (Part C2's `GB_` block) lent to an element
  atom at an offset; literals longer than nine bytes; the string-parameter route (item 6 (i)).
- Not determined: the exact rule by which the driver drops Silicon's precondition error when a mapped row failed at
  the same call (it does in every past-extent probe but item 1's two). What settles it: reading the driver's mapping
  of a `call.precondition` error, not done in the time box.

## Files and processes
- `/tmp/claude-1000/s/148884288000/scratchpad/a649/`: `p/` (76 probes and the pin's copy `base.c`, `manifest.txt`), `p2/` (21), `p3/` (6),
  `p4/` (6), `out/` (logs, `.vpr`, `.vpr.map`), `out300/` (the 300 s rerun), `sil/` (two direct Silicon runs),
  `results.txt`, `gen/` (the generators and `run.sh`).
- Processes: none of mine left (`ps` after the last run; every background run I started reported its end). One
  `java` and `z3` pair seen then has other JVM flags (`-XX:TieredStopAtLevel=1 -XX:+UseSerialGC`) than my runs and is
  not mine [I: the other agent's runner]; I did not touch it. Peak concurrency of mine: 2.
