# il-analyst-679 report 2 (M4.6 session 11): two more holes, against the record's current text (parts (1) to (5))

A = build/m4.6/s11/il-analyst-679. [R] = produced by a command this session; [I] inferred. EDG = compile mode.
model.py now implements the record's current text (4)(a)-(d). On 1,641 earlier files (675 divergent) it accepts no
divergent one; on 9,807 repository files it refuses the same 23 (existing refusals only) [R].

## H5 (not a line reading): `#elifdef` / `#elifndef` in C++20. Unsound, reaches Viper.
A/probe/h5.cpp:
    #if 0
    #elifndef NOT_DEFINED
    #define SEEN 1
    #endif
    #ifndef SEEN
    #define SEEN 0
    #endif
    int f() [[cerastes::ensures(r, r == 1)]] { return SEEN; }
frozen/base `verify --std=c++20` hook: "Silicon did not finish" (every gate passes it). g++-16 -std=c++20: returns 0,
with NO diagnostic even under -Wall -Wextra -Wpedantic (it does not know the directive in a skipped group). clang++-21
returns 1 and warns "C++23 extension"; EDG takes the branch [R]. All readings agree, model accepts. `-std=c23`: the
three agree (both directives). Same with `#elifdef D` and D defined [R].
Proposed rule: in a C++ file, a directive named `elifdef` or `elifndef` is refused (anywhere, a skipped group too).
Repository: no file of tests/, doc examples, include/, vlibc holds one [R].

## H6: delimited and named universal character names, `\u{...}` and `\N{...}` (C++). Unsound per the model [R natives, I new code]
    #if 0
    \u{e9}R"("          the readings: `\`, `u`, `{`, `e9`, `}`, then a raw string `R"(" ...` up to `)"`.
    1'0 /* '            EDG, gcc, clang: one identifier `éR`, then the string "(" : no raw string.
    #endif              So this line is read by each compiler as code of a skipped group: EDG sees no comment,
    int M_1 = 1;        gcc and clang open one. All five readings sit inside their raw string and agree.
    #if 0
    //)"
    */
    #endif
    int M_2 = 2;        EDG: M_1, M_2.  g++-16, clang++-21: M_2.
Same with `\N{LATIN SMALL LETTER E WITH ACUTE}` and `\u{41}` (g++ only) [R]. The `\u00e9` and `é` forms are refused
by (4a) [R]. A/probe/h6.cpp (the same with `ensures(r, r == 1)`, `return SEEN;`): frozen/base reaches Viper;
g++-16 and clang++-21 return 0 [R].
Proposed rule, (4)(e): `\u{` or `\N{` outside a comment and a string or character literal is refused (both languages;
no repository file holds one [R]). Narrower alternative: treat both forms as universal character names in (4a)-(d).

## Looked at, no hole
`__OPTIMIZE\u{5f}_`, `__COUNTER\u{5f}_`, `__LINE\N{LOW LINE}_`: EDG does not turn these into the macro's name
(`__COUNTER\u005f_` is "undefined"), so no hidden read through them [R, probe/h7.cpp, h8.cpp, quick.py].

## Not done yet (stopped to report)
Job 1's generator run and the glued-pairs matrices, job 2 (-D bodies), job 3 (upstream X1/X2). No processes running,
no repository file edited.
