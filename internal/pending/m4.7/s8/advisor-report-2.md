# Advisor report 2 (M4.7 session 8): question 841, a contract that names a `static` of a header (Opus; read-only, nothing run)

**Verdict: proceed after the changes. The narrow rule as worded still lets the same wrong programs through.** Settled: 1, 2 and 4 (each stricter than default (a), so fail closed). The owner's: 3, inside question 841, with a default.

## Findings
1. **Blocking. "Declared outside the primary source file" misses three shapes of the reported case.** By reading, not run.
   - *Declared twice.* Header: `static int slot; int *where(void) ENSURES(r, r == &slot);`, and each `.c` adds `static int slot = 0;`. EDG keeps one variable whose `decl_position` is the defining declaration (`internal/il-inventory.md:6345`), so it lies in the `.c` and the contract is accepted. The same for a function: `static int inc(int);` in the header, its body in each `.c` (`il-inventory.md:9813`: in C the position is the definition's).
   - *Declared in the `.c`, named by the header.* Each `.c` has `static int slot;` above `#include "h.h"`, whose contract says `r == &slot`. The brief's reason "no other file can write that contract about this object" is false here.
   - *Written by a header's macro* that both files expand: `seq` is the `.c`'s line, only `orig_seq` shows the header (`third_party/edg/src/basics.h:905-923`).
2. **Blocking (question 4). Accepting a function with a body leaves a pair that verifies and is wrong.** `a.c`: `static int slot;`, `where` declared with `r == &slot`, and under `#ifndef PART_B` a `main` that checks it. `b.c`: `#define PART_B 1`, `#include "a.c"`, the body of `where`. In `a.c` everything is primary, so it is accepted; `b.c` has the body, so it is accepted. The rule must hold for the definition too.
3. **Should fix. "Specification functions mean the same in every file" is not true** when the header only declares one (`CERASTES_PURE static bool ok(int);`, `int get(void) ENSURES(r, ok(r));`) and each `.c` defines its own `ok`. Refuse a specification function that is named outside the primary file while its body stands in it. If that does not fit this commit, it goes to the owner with 841; it may not be left unsaid.
4. **Should fix. The exemption for `const` arrays must be by element type.** An element of a header's `static unop const tab[] = {inc, dec}` is the identity of an internal function. Exempt integers and characters only.

## Rulings
**1. Is the narrow rule enough? No. Settled: the rule below.** Unsound as worded, fails closed as amended.

| Form asked about | Result |
|---|---|
| tentative definition; `extern` after `static`; a forward `static` function | finding 1: test every declaration |
| a header's macro | finding 1: test `seq` and `orig_seq` |
| a header's unnamed namespace | internal linkage, same rule |
| C++ `const` or `constexpr` scalar | a value; the page already says to keep it in one header |
| `const` pointer at file scope, a reference | refused at the declaration today (`encode.cpp:18543`, record 0041 item 2) |
| `static const` array | its address is refused in every contract (`encode.cpp:5629`), its elements in a contract without a body and in a function type's (`encode.cpp:10893-10901`); with a body, finding 4 |
| `pure` function or predicate that names a global or a function | refused (question 834); item 24's `p->cb == inc` needs an instance, which a contract without a body and a function type refuse (0069 item 4; 0076 "Not built"). **When M6 lifts that, the walk must enter predicates and getters: note it in `internal/notes/m6-m7.md`** |
| `#line` | refused in a verified file (`line_directive_in_verify`) |
| a `.c` that includes a `.c` | finding 2 |
| a contract with a body here, read elsewhere without one | the reader is refused, and now the definition too |

**2. The right test? Settled: the text, not the object's position.** The variable's or function's every declaration (`decl_position` and all of `variable_secondary_decls` / `secondary_decls`) and the mention itself must lie in the primary file, each by `seq` and by `orig_seq`. Compare the file *record* (`physical_file(seq) == il_header.primary_source_file`), not the name, so a file that includes itself is refused. A position of 0 is refused (a `-D` macro, a pasted or generated token). The driver has no option that includes a header, so there is no such case.
   *Alternative:* "a file some other file could include" cannot be decided from one file.

**3. The `.c` case: the owner's (part of 841).** It is not fully closed: two `.c` files that each write out the contract over a `static` of their own both verify and are wrong together, and so does one `.c` compiled twice with different `-D`. A careful user is mostly protected: a `run(tick_fn *f)` over the file's own counter disagrees with a header's plain `run(void (*)(void))`, which is `annotation_mismatch` once the file includes its own header (0076 item 10).
   *Recommended default:* keep it accepted, with the page's sentence below; fixed by M8's comparison of contracts between files. *Alternative:* refuse every such contract; that closes it, but changes `expect:` lines among the 13 tests of the survey, which only he can allow, and ends callbacks over a file's own state. Tell him in these words that (a) leaves this open.

**4. A function with a body: settled, refused when its linkage is external (`main` apart). I do not agree with the brief.** Why: finding 2. It also covers a C++ `inline` function of a header, whose two files both have the body, and it reports the error where the contract can be mended. A function with internal linkage and a body stays accepted: no other file reads it. *Cost:* a one-file program whose exported function names a header's `static`; the way out is `static` or moving the variable.

## The rule (record 0076 item 8, question 841; pointer in 0041 item 7)
> **A contract that other files can read names no object that each file has for itself.** It is the contract of a function without a body, of a function with external linkage that has one (`main` apart), or of a function type. A variable or function whose linkage is not external may be named in it only where the name in the contract and every declaration of what it names are written in the primary source file itself: by the position in the text and by the origin of a macro's token, compared by file record; a position that is not known counts as outside. Else the contract is refused at the name (`unsupported_annotation`), since a file that includes the same text reads it about another object.
> Not counted: a named constant, and an element of a `const` array of integers or characters, which stand for their values; and a specification function, unless it is named outside the primary file and its body stands in it, which is refused.
> Still trusted: a contract written in the `.c` file about that file's own `static`. Two files that each write one, or one file compiled twice, are compared by nothing (M8).

**Page** (`verifying.adoc`, "The single-unit assumption"):
> A `static` variable or function in a header is a different one in every file that includes it, so a contract that other files can read may not name it: cerastes rejects it. Declare it `extern` and define it in one file. A contract may name a `static` of the `.c` file it is written in. It is then a promise about this file's own object that no other file's verification checks: do not copy such a contract into another file that has a `static` of the same name, and do not build one file twice with different `-D` options.

## Code and tests
- Walk each clause's IL tree in `encode_contract` with the walk of question 834 (`mention_function`, `mention_use`, `encode.cpp:21331` on): it already sees folded addresses. Do not test VIR's `SrcLoc`: `diag_position` has already chosen between the two positions.
- A contract is read at a call, but one with a structure pointer or a block atom is read always (`encode.cpp:50686`), so such a header is refused in every file that includes it. Say so on the page.
- Must fail: `g`, `h`, `t`, `multi`; finding 1's three; finding 2's `b.c`; finding 3; finding 4 with a body; an unnamed namespace and an `inline` function (C++). Must verify: the same with `extern` and one definition; a `static inline` function with a body and such a contract; a header's `static const int K[3]` read by a function with a body; `fnptr_ct_global.c` unchanged.
- I expect no `expect:` line to change: no header of `tests/` or `doc/` has a `static` variable or names a `static` in a contract (grep). The rejection comparison must confirm it.

**Checked:** auditor-report-2 S2 and the programs; the survey (13, rerun); records 0041, 0075 item 11, 0076 items 8 to 10 and 24; the code at the lines above; the page. **From the brief, not checked:** the native results; that 841 has no answer yet (if he has answered, his words win).

**Needs** (at most 2 at a time, on the frozen base): both files of each of finding 1's three shapes, of finding 2 and of finding 3. If one is refused today, its sentence stays and its test pins the older text. Finding 3 is the least certain.
