# Audit P, report 1 (Opus): the pragma operator's event, commit b44db95e4d (789b19d6a7..b44db95e4d)
2026-12-26 23:57 to 2026-12-27 00:19 EST. Probes: S/auditor-p/. The lane tree `tev` has the commit's macro.c, macro.h, lexical.c and lexical.h byte for byte [run, md5].

**Verdict: approve the commit's code, no blocking finding in it. The answer to the question is still yes, in two shapes (P1, P2):** the event satisfies C5 in full and the operand holds the program's word. Each is refused by another gate that stays, so C5's rule is not sufficient alone. P1 should be fixed in the fork in this half.

## Should fix
**P1. A chain entry's `definition_position` is wrong after `pop_macro` (fork; older than this commit, but C5 rests on it).** [run: m-evw; the code concerned is the same in the pin [read]]
Program (S/auditor-p/t7/pop.c; its three headers stand for system headers):
    #include "aud_defs.h"            // AUD_XSTR, AUD_STR
    #define AUD_WORD ivdep           // the program's
    #pragma push_macro("AUD_WORD")
    #include "aud_redef.h"           // #define AUD_WORD system_header, no #undef
    #pragma pop_macro("AUD_WORD")
    #include "aud_use.h"             // #define AUD_RUN _Pragma(AUD_STR(GCC AUD_WORD)) ; AUD_RUN
The pragma that runs is `GCC ivdep` (gcc -E and clang -E agree). Listing: `AUD_WORD (... defined at file aud_redef.h line 1)`. Operator, three operand positions, "written at" places, invocations, definitions: all in the headers.
Cause [read]: a redefinition without #undef reuses the symbol and moves its position (macro.c 10839, 10892); pop_macro_pragma (symbol_tbl.c 18551-18600) restores `*macro_def` only; new_pp_invocation (macro.c 1564) reads `macro_symbol->decl_position`.
**With the real libc++ and no header of mine** (S/auditor-p/t8/libcxx.cpp) [run]:
    #define _LIBCPP_TOSTRING(x) _LIBCPP_TOSTRING2(x evil)
    #pragma push_macro("_LIBCPP_TOSTRING")
    #include <__config>
    #pragma pop_macro("_LIBCPP_TOSTRING")
    #include <vector>                // also <cstddef>, <atomic>
libc++'s own `_Pragma(_LIBCPP_TOSTRING(clang diagnostic ignored str))` then runs as `clang diagnostic ignored "-Winvalid-offsetof" evil`; its event has only libc++ positions (`_LIBCPP_TOSTRING ... defined at __config line 231`). clang++ -stdlib=libc++ builds it without an error.
Reach: cerastes accepts a plain push_macro/pop_macro in a program's file (pp_scan.cpp 641; tests/scalar/source_push_macro_plain_literal.c). Any system header that defines the name without #undef serves. The string's first token must be a system file's, or "written at" shows the program.
What refuses it: record 0011 item 4 (program_macro_in_system_file). It reads the IL's assoc_macro, which pop restores: on the pin the record names the macro `#define AUD_WORD ivdep` at the program's line [run, IL]. That cerastes refuses the whole program is [inferred], not run (an accepted program would start the prover). To settle it: `cerastes verify` on t8/libcxx.cpp with one function that has a contract, expected `program_macro_in_system_file`; the same program is the must-fail test for half B.
That gate exempts `#if`/`#elif` lines of a protected file [read], so an operator there would have C5 alone. I know of no such header.
Fix: save and restore the symbol's decl_position in a_saved_macro_state, or take the position from the definition; one fork test (pop after a redefinition without #undef, both directions). The other direction is an over-refusal: a system macro restored by pop is "defined at" the program's line [run, t5/pushprog.c].

**P2. C5's reason is false for an invocation that a system header leaves open (record 0084 C5, half B).** [run: m-evw]
Header ends in `SYS_DIAG(` with `#define SYS_DIAG(w) _Pragma(SYS_XSTR(GCC w))`; the program goes on with `ivdep)` (t1/open.c; also ##, nested, and a name left at the end: t4/a2, a4, a5.cpp). Every position in the event is a system file's. C5 says "only the operator's and the invocations' positions show the program": here nothing in the event does.
clang 21 builds these four, g++/gcc refuse them. Only the driver's check of the annotated reading refuses: EDG's -E puts the operator under the program's file [run]. The shape has a test, tests/memory/negative/system_pragma_half_tail.c [read].
So: C5 should say that the driver's check is the only net for this shape, and the M8 item that would remove the check (2010) must first have the position of each invocation's `)` in the chain entry. ext_intf.rst "What the events do not show" should say that an entry has the position of the name only.

**P3. No test in the fork pins "written at".** The three new tests require FULLY_RESOLVED_MACRO_POSITIONS 0, and the rewritten regexes make "written at" optional. C5 rests on those places. The -written tests pass on m-evw (27 of 27 lines, C and C++, two modes each) [run] but stand only in internal/pending. Half B needs a cerastes test for each of the three operand places.

## Notes
- N1. `__pragma`: middle tokens have no position; `SYS_OFF(4997)` shows the program only by the operator's and invocation's place [run]. cerastes does not run the mode; C5 could refuse that kind outright, which costs nothing.
- N2. half B: require `EDG_PREPROCESSING_EVENTS >= 2` (pp_events.cpp tests only that it is defined).
- N3. Text between two headers (`SYS_DIAG(` / program `once` / header `z)`, t4/a7.cpp): the event and the -E file are all system. gcc and clang both reject it, as record 0074 (R4) says [run].
- N4. "assoc_source_line_modif: bad address" (internal error) on malformed operators with FULLY_RESOLVED on: 144 of 4,996 random files, clang rejects all 144; the pin's cerastes-fe aborts on 12 of 12 sampled. Older than the commit, fail closed. Repro: rand/gen2.py seed 3, t150_b.c.
- N5. Order: the operator's event stands before those its operand raises, as macro.c and the test say; the pragma itself runs after them. cerastes does not use the order [read].

## What I checked and found right
- **Chain, random test [run]:** 1,310 generated bases; each program macro in turn emptied or extended. In 19,632 operands that changed, the changed macro was in the base event's chain every time (nested, pasted, stringized, __VA_OPT__, "(" and ")" from macros, names left at the end, operators from program macros). The same oracle on the pin misses 343 of 793, so it bites. Not compared: 482 variants and 118 bases whose number of operators differs (malformed or a different count). Scripts: rand/ (gen.py seeds 1, 2, 5; gen2.py seed 3).
- **discard_pp_invocations mid-scan [read]:** cannot happen; macro_depth is at least 1 and pp_argument_invocation is the operator's node until the event has its chain.
- **extends_last [read, run]:** the operator's node is unmarked before the comparison, so a chain that held it (a __COUNTER__ in the operand) is not extended; entries are written once; there is no length limit. The -chain-shared and -chain-limit tests pass.
- **Recorded once per execution [read, run]:** one symbol test per operator in macro.c; an argument used twice runs twice and gives two events; `#if` lines raise one, skipped groups none.
- **Pragmas that expand macros (`pack(N)`) [run]:** N is in the chain. Redefinition without pop, and pop after #undef: right position.
- **The tests' change [run]:** old and new regexes compared line by line: the positions are added, and one chain changes per file in -chain and -chain-c (line 37, `[]` to `[STR]`), as the text says. All match on m-ev; on m-evw all but the three that require the macro to be 0.

## Not reached
- The recordings (`default.N.1.txt`): not in the commit yet. Someone has to read them when the amend lands.
- cerastes end to end on P1; PCH and modules.
