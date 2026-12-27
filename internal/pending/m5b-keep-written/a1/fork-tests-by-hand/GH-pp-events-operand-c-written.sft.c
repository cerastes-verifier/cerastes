//type:fp
//options:--c17 --gnu_version=150000:--c23 --clang_version=210108
//options_all:--list_preprocessing_events -DCMD_LP=(
//remark:[GH #?] Preprocessing events: the operand of a pragma operator in C, with the places of the tokens' own text
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:FULLY_RESOLVED_MACRO_POSITIONS 1
//source_files:pp-operand-sys.h
//cases:2
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: _Pragma at line 29 column 1, lparen line 29 column 8, string line 29 column 9, rparen line 29 column 29 in \[\]\npreprocessing event: _Pragma at line 31 column 1, lparen line 31 column 8, string line 31 column 9 written at line 15 column 12, rparen line 31 column 11 in \[OP \(line 31 column 9; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 33 column 1, lparen line 33 column 1 written at line 18 column 22, string line 33 column 1 written at line 33 column 4, rparen line 33 column 1 written at line 18 column 24 in \[PR \(line 33 column 1; defined at line 18 column 9\)\]\npreprocessing event: _Pragma at line 35 column 1, lparen line 35 column 8, string line 35 column 9 written at line 35 column 13, rparen line 35 column 30 in \[STR \(line 35 column 9; defined at line 20 column 9\)\]\npreprocessing event: _Pragma at line 37 column 1, lparen line 37 column 8, string line 37 column 9 written at line 37 column 15, rparen line 37 column 39 in \[PASTE \(line 37 column 9; defined at line 21 column 9\)\]\npreprocessing event: _Pragma at line 39 column 1, lparen line 39 column 8, string line 39 column 9 written at line 15 column 12, rparen line 39 column 12 in \[OP3 \(line 39 column 9; defined at line 17 column 9\), OP2 \(line 39 column 9; defined at line 16 column 9\), OP \(line 39 column 9; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 40 column 1, lparen line 40 column 1 written at line 18 column 22, string line 40 column 1 written at line 40 column 5, rparen line 40 column 1 written at line 18 column 24 in \[PR2 \(line 40 column 1; defined at line 19 column 9\), PR \(line 40 column 1; defined at line 18 column 9\)\]\npreprocessing event: _Pragma at line 42 column 1, lparen line 42 column 8, string line 42 column 9 written at file pp\-operand\-sys\.h line 2 column 16, rparen line 42 column 15 in \[SYS_OP \(line 42 column 9; defined at file pp\-operand\-sys\.h line 2 column 9\)\]\npreprocessing event: _Pragma at line 43 column 1, lparen line 43 column 1 written at file pp\-operand\-sys\.h line 3 column 23, string line 43 column 1 written at file pp\-operand\-sys\.h line 3 column 24, rparen line 43 column 1 written at file pp\-operand\-sys\.h line 3 column 44 in \[SYS_PR \(line 43 column 1; defined at file pp\-operand\-sys\.h line 3 column 9\)\]\npreprocessing event: _Pragma at line 45 column 1, lparen line 45 column 1 written at file pp\-operand\-sys\.h line 4 column 27, string line 45 column 1 written at line 45 column 9, rparen line 45 column 1 written at file pp\-operand\-sys\.h line 4 column 29 in \[SYS_ARG \(line 45 column 1; defined at file pp\-operand\-sys\.h line 4 column 9\)\]\npreprocessing event: _Pragma at line 46 column 1, lparen line 46 column 1 written at file pp\-operand\-sys\.h line 4 column 27, string line 46 column 1 written at line 15 column 12, rparen line 46 column 1 written at file pp\-operand\-sys\.h line 4 column 29 in \[SYS_ARG \(line 46 column 1; defined at file pp\-operand\-sys\.h line 4 column 9\), OP \(line 46 column 1; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 47 column 1, lparen line 47 column 1 written at file pp\-operand\-sys\.h line 5 column 30, string line 47 column 1 written at line 47 column 12, rparen line 47 column 1 written at file pp\-operand\-sys\.h line 5 column 33 in \[SYS_STRARG \(line 47 column 1; defined at file pp\-operand\-sys\.h line 5 column 9\)\]\npreprocessing event: _Pragma at line 48 column 1, lparen line 48 column 1 written at file pp\-operand\-sys\.h line 7 column 27, string line 48 column 1 written at file pp\-operand\-sys\.h line 7 column 36, rparen line 48 column 1 written at file pp\-operand\-sys\.h line 7 column 50 in \[SYS_MID \(line 48 column 1; defined at file pp\-operand\-sys\.h line 7 column 9\), SYS_STR \(line 48 column 1; defined at file pp\-operand\-sys\.h line 6 column 9\)\]\npreprocessing event: _Pragma at line 49 column 1, lparen line 49 column 1 written at file pp\-operand\-sys\.h line 8 column 29, string line 49 column 1 written at file pp\-operand\-sys\.h line 8 column 30, rparen line 49 column 1 written at file pp\-operand\-sys\.h line 8 column 36 in \[SYS_PASTE \(line 49 column 1; defined at file pp\-operand\-sys\.h line 8 column 9\)\]\npreprocessing event: _Pragma at line 51 column 1, lparen line 51 column 9 written at line 22 column 12, string line 51 column 12, rparen line 51 column 33 written at line 23 column 12 in \[LP \(line 51 column 9; defined at line 22 column 9\), RP \(line 51 column 33; defined at line 23 column 9\)\]\npreprocessing event: _Pragma at line 52 column 1, lparen line 52 column 9, string line 52 column 11 written at line 15 column 12, rparen line 52 column 14 written at line 23 column 12 in \[OP \(line 52 column 11; defined at line 15 column 9\), RP \(line 52 column 14; defined at line 23 column 9\)\]\npreprocessing event: _Pragma at line 53 column 1, lparen line 53 column 9 written at line 22 column 12, string line 53 column 12 written at line 15 column 12, rparen line 53 column 15 in \[LP \(line 53 column 9; defined at line 22 column 9\), OP \(line 53 column 12; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 55 column 1, lparen line 56 column 1, string line 57 column 1, rparen line 58 column 1 in \[\]\npreprocessing event: _Pragma at line 60 column 1, lparen line 60 column 2, string line 60 column 3, rparen line 60 column 23 in \[P \(line 60 column 1; defined at line 24 column 9\)\]\npreprocessing event: _Pragma at line 62 column 1, lparen line 62 column 1 written at line 25 column 25, string line 62 column 1 written at line 15 column 12, rparen line 62 column 1 written at line 25 column 28 in \[TWICE_PR \(line 62 column 1; defined at line 25 column 9\), OP \(line 62 column 1; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 62 column 1, lparen line 62 column 1 written at line 25 column 37, string line 62 column 1 written at line 15 column 12, rparen line 62 column 1 written at line 25 column 41 in \[TWICE_PR \(line 62 column 1; defined at line 25 column 9\), OP2 \(line 62 column 1; defined at line 16 column 9\), OP \(line 62 column 1; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 62 column 1, lparen line 62 column 1 written at line 25 column 50, string line 62 column 1 written at line 15 column 12, rparen line 62 column 1 written at line 25 column 54 in \[TWICE_PR \(line 62 column 1; defined at line 25 column 9\), OP3 \(line 62 column 1; defined at line 17 column 9\), OP2 \(line 62 column 1; defined at line 16 column 9\), OP \(line 62 column 1; defined at line 15 column 9\)\]\npreprocessing event: _Pragma at line 64 column 1, lparen line 64 column 1 written at line 64 column 14, string line 64 column 1 written at line 64 column 15, rparen line 64 column 1 written at line 64 column 35 in \[TWICE \(line 64 column 1; defined at line 26 column 9\)\]\npreprocessing event: _Pragma at line 64 column 1, lparen line 64 column 1 written at line 64 column 14, string line 64 column 1 written at line 64 column 15, rparen line 64 column 1 written at line 64 column 35 in \[TWICE \(line 64 column 1; defined at line 26 column 9\)\]\npreprocessing event: _Pragma at line 66 column 1, lparen line 66 column 9 written at no position, string line 66 column 16, rparen line 66 column 37 in \[CMD_LP \(line 66 column 9; defined at no position\)\]\npreprocessing event: _Pragma at line 68 column 1, lparen line 68 column 8, string line 68 column 9 written at line 68 column 13, rparen line 68 column 25 in \[CNT \(line 68 column 9; defined at line 27 column 9\), __COUNTER__ \(line 68 column 9; defined at no position\), STR \(line 68 column 9; defined at line 20 column 9\)\]\npreprocessing event: __COUNTER__ at line 68 column 9 in \[_Pragma \(line 68 column 1; defined at no position\), CNT \(line 68 column 9; defined at line 27 column 9\)\]\n(?![\s\S]*preprocessing event:)
// 12/27/26  [GH #?]
//
// The event of a pragma operator carries the macros that the tokens of its
// operand came through, and the positions of "(", the string and ")".
#include "pp-operand-sys.h"
#define OP "push_macro(\"E\")"
#define OP2 OP
#define OP3 OP2
#define PR(x) _Pragma(x)
#define PR2(x) PR(x)
#define STR(x) #x
#define PASTE(a, b) a##b
#define LP (
#define RP )
#define P _Pragma
#define TWICE_PR _Pragma(OP) _Pragma(OP2) _Pragma(OP3)
#define TWICE(x) x x
#define CNT(x) STR(x)
// the operand written directly
_Pragma("push_macro(\"a1\")")
// by a macro of the program
_Pragma(OP)
// by a macro's argument
PR("push_macro(\"a3\")")
// built by a stringized argument
_Pragma(STR(push_macro("a4")))
// built by a pasted token
_Pragma(PASTE(L, "push_macro(\"a5\")"))
// by nested macros
_Pragma(OP3)
PR2("push_macro(\"a7\")")
// by a system header's macro, as the operand and as the whole operator
_Pragma(SYS_OP)
SYS_PR
// a system header's macro with what the program wrote as its argument
SYS_ARG("push_macro(\"c2\")")
SYS_ARG(OP)
SYS_STRARG(push_macro("c3"))
SYS_MID("c4")
SYS_PASTE("push_macro(\"c5\")")
// "(" and ")" from other macros than the string
_Pragma LP "push_macro(\"b1\")" RP
_Pragma ( OP RP
_Pragma LP OP )
// the operator, "(", the string and ")" each on a line of its own
_Pragma
(
"push_macro(\"b2\")"
)
// the operator from a macro and the operand from the program
P("push_macro(\"b3\")")
// several events in one invocation, whose chains share storage
TWICE_PR
// an operator in a macro's argument that is expanded twice
TWICE(_Pragma("push_macro(\"c1\")"))
// "(" from a macro of the command line
_Pragma CMD_LP "push_macro(\"d1\")" )
// an operand that raises an event of its own: the operator's event comes first
_Pragma(CNT(__COUNTER__))
// a skipped group raises no event
#if 0
_Pragma("push_macro(\"zz\")")
SYS_PR SYS_PR
#endif
