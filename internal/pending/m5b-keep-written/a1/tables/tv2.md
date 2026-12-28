# T-V, second pass: the dry run of record 0084's C1 and C3, and every field value against the text (il-analyst-3)

**Build** [run]: `cerastes-fe` built on this workstation from the fork snapshot `kw-snap-3` = d95d9a74d6 (0035 amended + the
field with the C23 fixed-type enumerator fix, the parenthesized-operand fix and M6's string rule; **not** 0036, not E, not
the crash fixes) and W's `CMakeLists.txt cmake src include scripts` at 365e4e492e: `S/il-analyst-3/s3/out/cerastes-fe`.
**Runs:** 17,344 (every file of `tests/` and the doc examples that expects `verified` or `error`, each mode; 9,053
files), no front-end failure. Rows: `S/il-analyst-3/tv2final.tsv`. Tool: `S/il-analyst-3/tools/tv2.py` (C1 (a) to (g),
C3 (i) to (v) as the record words them after the amendments of this session; the completed IL display).

## Result: what meets no clause
**Nothing, in the gate.** Every constant and every array type of a verified or `error` run meets a clause or a place that
the record names, but 3 files whose array type fails only by the tool's approximation: `tests/memory/const_array_global_chars.c`
(and its 2 negatives), `static const char H[] = "\xe9z"` (the tool looks for the display's escaped bytes `"\351z"` in the
source; the token is written).

| clause | constants (occurrences over all runs) |
|---|---|
| (a) expression, the reference's where both | 59,311 |
| (b) literal | 192,130 |
| (c) zero of the front end's own (incl. empty bases) | 466 |
| (d) implicit enumerator | 699 |
| (e) containers; field designators; run-time elements | 8,644; 92; 379 |
| (f) enumerator as named | 84 |
| (g) function-name string; range-`for` end | 90; 2 |
| array types (i), (i) compound literal and temporary; (ii), (ii) initializer; (iv); (v) | 676, 18; 2,677, 150; 274; 79 |

## Outside the gate, by who holds them (the record's own places)
| what | constants | files | note |
|---|---|---|---|
| message of a `static_assert` | 478 | 172 | not walked |
| address target of `__builtin_FILE()`-like constant | 35 | 35 | not walked: target of an (a) address |
| arguments of an allow-listed attribute | 2 | 1 | not walked |
| elements of a folded list under an (a) aggregate | 24 | 11 | **half B's duty** (`unfold_aggregate` opens `enk_temp_init`): verified `struct_init_self.cpp`, `struct_literal_member.c`, `struct_literal_value_cpp.cpp`, `struct_value_cpp.cpp`, `struct_value_literal.c`, `scalar/constant_front_end_made_values.cpp` (the record names 5) and 5 negatives |

## Template arguments (C3's sentence of Audit M, F1)
`S/il-analyst-3/tools/ta.py` over the 527 C++ runs of files with a C++ mode only or a `.cpp` name [run]: **no verified or
`error` test or example names a type whose instance has a constant as a template argument, or an array bound inside a
type argument** (nested instances, alias templates and library instances included; the check finds all of them on the
probe `tmp/p14.cpp`). Only 5 of those files have template syntax at all, none with a constant argument. C files cannot name
one. No `static_assert` condition needed the exemption.

## The other direction: a field whose text is not what it says
About 1.93 million value-1, 2,213 value-2 and 469 value-3 constants, each compared with its written range (all records of
the IL, library headers too). **No computed value holds a field; no constant holds an expression (or reference) and a
field (M4, also the display's new assertion): 0.** Value 1: the text is one literal token or joined strings, through
parentheses and braces, with the same value; every exception was read:
- macros that give a literal (predefined names, `INT_MAX` and kin, `assert`'s stringized condition and `__LINE__`, `#x`);
- 6 rows on lines with characters outside ASCII (the columns count characters; the text is the literal);
- 836 shared constants without a position (libc++'s template arguments and the like): each value is written as a literal
  in the file or in libc++; strings without a position stand quoted in a file of the program, but 2 with escapes;
- 41 sub-aggregates whose braces were elided hold value 1 (no computed value; M1 says "the braced list that was written");
- 3 `__short()` value-initializations hold 2 (a zero, as M2 says).
Value 2 is zero or an aggregate with no members but empty bases; value 3 always names an enumerator of its type with that
value (4 through a macro parameter).

## Findings of this pass (reported as found)
1. Fixed in kw-snap-2: a literal as the whole parenthesized operand of `sizeof`, `alignof` or `__typeof__` held no field.
2. Fixed in kw-snap-3: a use of a C23 fixed-type enumerator held no field (21 constants in verified tests).
3. Taken into the record: C3 (ii) refused every C `assert` (now (v)); an array bound's own expression is `sizeof` of the
   string's type (now C1 (a) judges the reference's); (c) and empty bases.
4. **Open (sent):** a written string literal loses its field when the unit holds the same text as a `static_assert` message
   or a shareable attribute string (both allocated shareable with no field; M6 then clears the literal): every user `""` in
   a unit with libc++ headers, and any user literal equal to such a text. Probes `tmp/p18.c`, `p18.cpp`, `p17.cpp`. No
   verified or `error` test hits it.
5. The programs of question 2011 (`S/orch/o1/`): every array-type spelling is refused by C3 (`o1.tsv`); the ones that C3
   passes (`p6`, `p7`, `p8`, `p10`) read the bytes of a function name, which a reader refuses by C1 (g)'s last sentence.

## What the tool does not do
It does not model readers (C2), `reject_bounds`, or cerastes's own conversion checks; 0075 item 10 (d)'s "written
position" is taken as "some use of the string stands in a file of the program and what stands there is no predefined or
`-D` name" (a predefined name behind a macro of the program is counted as written); a shared string is judged per use in
an expression. Constants in templates' prototype instantiations are not counted (not verified).
