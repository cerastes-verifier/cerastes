# Re-read H2-R4 (Opus): Part H2 after its change of approach, snapshot 9fa93861d2, frozen/h2g (sha256 checked), 2026-12-27

## VERDICT: PASS. No pair found, neither another instance of (T) or (D) nor a new mechanism. Four small findings, all fail closed or text only.
D = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/auditor-h2r4; code: h2-wt/src/backend/encode.cpp. "Accepted" = reaches Silicon through the no-prover hook; a pair needs both files verified by Silicon.
This is a search and a reading, not a proof.

## Findings
- **F1 (should fix; false refusal with an untrue text; since h2e, `base` accepts).** A user header that declares a `va_list` function of the C library again (`#include <stdarg.h>`, `<stdio.h>`, `int vprintf(const char *f, va_list a);`): "`__va_list_tag` is defined in this file ... passes or returns it by value ... define `__va_list_tag` in a header". It is the S1 family: the front end's own structure has no position, which counts as the primary file's, and `completed_in` (12402) takes the array form of the parameter for the object. Fix: a class without a position is the front end's own and is never a completed type (or adjust the parameter first). Probe: p5/vp. A program's own `va_list` functions were refused before H2 (va1 to va9).
- **F2 (note; false refusal that item 30 and the page do not name).** Under `_GNU_SOURCE` a user header that declares `getrusage`, `bind` or `accept` again as POSIX writes them is refused by the composite check (glibc uses an enumeration, or a transparent union); the text is true. `getrlimit`, the implementer's example, is no new refusal: the front end refuses it on `base` too (#147). Name it in item 30; way out: leave the system function's declaration out.
- **F3 (note, text).** One header that declares a function twice with two types is told "declare it with one type in both (or include only one of them)"; there is one header (p8/same). Where both spellings are typedef names, the report shows only those (`ep` against `up`, p6/co1), not the types that differ.
- **F4 (note, page).** verifying.adoc:1853 says "an enumeration without a written base type"; C++'s `enum class e;` has none and is accepted, rightly: say "that has no fixed base type". The page's paragraph on second declarations names parameters and results, not a variable (`extern unsigned g;`, `enum e g;`), which is refused as well.

## Question 1: attacked and not broken
| generator | files | h2e accepts | h2g accepts | what h2g accepts |
|---|---|---|---|---|
| gend.py, (D): 48 type pairs x place x header form x primary form | 2738 | 609 | 149 | one type spelled two ways, nothing else |
| gent.py, (T): 12 kinds x header forms, C and C++ | 1164 | 572 | 413 | pointers, cells, fixed bases, contracts the file does not reach |
| gene.py: spellings of the completing definition; uses of the enumeration in contracts and inline bodies | 249 | 119 | 24 | pointers and cells |
| vcmp.py: the encoded contract of the header's function (.vpr) under 2 to 5 completions | 270 forms | 87 encoded, 15 differ | 65 encoded, **0 differ** | but for the member-length facts of item 27 |
| vcmp2.py: one header of 15 functions under 28 texts below the include | 28 | - | 16 encoded, 0 differ | the same, and facts about the file's own `static` |
Calibration: on h2e the sweeps find B1 (gent, gene, vcmp) and B2 (gend) by themselves.
- About 260 probe directories by hand (hand*.py). Refused: a base type that only the .c file writes (#3546), contract types reached through a pointer, member, table or static inline, header macros that complete a type or spell a declaration, prototype-scope tags, `static const int N;` completed below, C23 tag redefinition, packed, aligned, `alignas`, `#pragma pack`, weak, `redefine_extname`, asm, `gnu_inline`, constructors, dynamic initialization, a library name defined without its header, `restrict` on a definition, `[static 3]`, a marker or contract that only the definition writes, function pointers over `unsigned` against an enumeration.
- Accepted by the hook and refused by Silicon: `extern "C" int cap()` defined in another namespace (the front end links the two; postcondition of `m::cap`), swapped parameter names (bound by position), `&p->v[8]` through a header's pointer to a structure of other length (`lifetime`), a fixed base (`check`).
- Verified and wrong, but in item 29's trust: p5/odr, two .cpp files that each define `inline int helper()` with its own contract (C++'s one definition rule). No header text is involved.
## Question 2
I read `same_declarations`, `same_function`, `same_unqualified_type`, `same_variable_type`. A null type, an unknown kind, VLAs and too deep nesting all give "not the same". No difference passed. (D) itself answers for enumerations against integer types at every pointer level and in rows, for rows with and without a length, `[*]`, typedef and `typeof` spellings, and two header declarations (two files, nested, one file, split `#include`). Older rules or the front end answer first for pointee qualifiers, `_Atomic`, `_BitInt` (#147), nested function types (`annotation_mismatch`) and deeper rows (unsupported type), so there I have only read (D)'s comparison, not exercised it. `f()` cannot be unprototyped: only C23 is accepted. `_Noreturn` inside a pointer parameter: the front end's error in my form (#238), so the comparison was not reached.
## Question 3 and 4
- 144 ordinary programs (good.py, both languages), 219 with unnamed entities (genu.py; h2e refuses 21 of them: S1), 105 redeclared vlibc functions (genv.py): h2g accepts exactly what `base` accepts. 418 redeclared C library functions (lib.gen.py): the same but for F1 and F2.
- S1 is closed; the probes of the four earlier rounds (about 700 files) gain only its six programs. No report with "line 0" on h2g.
## Question 5
Record items 27 to 30, question 1734 and the page: true, but for F2 (item 30) and F4. No `inhale`, `assume` or axiom in the diff. Must-fail tests for both rules lie in the working tree's tests/memory/negative (24 files); I did not run them.
## Not reached
`run_tests.py`, drafts.py, mutants, `--strict-*`; Silicon on the 144 ordinary programs (hook only); (D) for variables in C++ beyond four shapes.
## My slip
A `--keep-vpr` without a path wrote b1, b2, b3 `.vpr` and `.vpr.map` into the root of the s18 worktree at 14:35:39. I checked that all six were new, untracked and mine, and removed them; nothing else was written outside D.
