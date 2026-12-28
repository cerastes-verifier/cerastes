//type:fp
//options:--microsoft --c++20
//options_all:--list_preprocessing_events
//remark:[GH #?] Preprocessing events: the operand of the Microsoft __pragma operator, with the places of the tokens' own text
//require:INCLUDE_EDG_TEST_ATTRIBUTES 1
//require:FULLY_RESOLVED_MACRO_POSITIONS 1
//source_files:pp-operand-ms-sys.h
//cases:1
//match_regex:\A(?:(?!preprocessing event:)[\s\S])*preprocessing event: __pragma at line 20 column 1, lparen line 20 column 9, tokens line 20 column 10 to line 20 column 22, rparen line 20 column 23 in \[\]\npreprocessing event: __pragma at line 21 column 1, lparen line 21 column 9, tokens line 21 column 10 to line 21 column 31, rparen line 21 column 32 in \[\]\npreprocessing event: __pragma at line 22 column 1, lparen line 22 column 9, tokens line 22 column 10 to line 22 column 22, rparen line 22 column 23 in \[\]\npreprocessing event: __pragma at line 23 column 1, lparen line 23 column 1 written at line 17 column 24, tokens line 23 column 1 written at line 17 column 25 to line 23 column 1 written at line 17 column 44, rparen line 23 column 1 written at line 17 column 45 in \[OFF \(line 23 column 1; defined at line 17 column 9\), NUM \(line 23 column 1; defined at line 15 column 9\)\]\npreprocessing event: __pragma at line 24 column 1, lparen line 24 column 1 written at line 16 column 21, tokens line 24 column 1 written at line 16 column 22 to line 24 column 1 written at line 16 column 33, rparen line 24 column 1 written at line 16 column 34 in \[POP \(line 24 column 1; defined at line 16 column 9\)\]\npreprocessing event: __pragma at line 25 column 1, lparen line 26 column 1, tokens line 27 column 1 to line 27 column 12, rparen line 28 column 1 in \[\]\npreprocessing event: __pragma at line 30 column 1, lparen line 30 column 9, tokens line 30 column 10 to line 30 column 23, rparen line 30 column 24 in \[PK \(line 30 column 21; defined at line 19 column 9\)\]\npreprocessing event: __pragma at line 31 column 1, lparen line 31 column 9, tokens line 31 column 10 to line 31 column 18, rparen line 31 column 19 in \[\]\npreprocessing event: __pragma at line 34 column 1, lparen line 34 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 28, tokens line 34 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 29 to line 34 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 48, rparen line 34 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 49 in \[SYS_OFF \(line 34 column 1; defined at file pp\-operand\-ms\-sys\.h line 2 column 9\), NUM \(line 34 column 1; defined at line 15 column 9\)\]\npreprocessing event: __pragma at line 35 column 1, lparen line 35 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 28, tokens line 35 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 29 to line 35 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 48, rparen line 35 column 1 written at file pp\-operand\-ms\-sys\.h line 2 column 49 in \[SYS_OFF \(line 35 column 1; defined at file pp\-operand\-ms\-sys\.h line 2 column 9\)\]\n(?![\s\S]*preprocessing event:)
// 12/27/26  [GH #?]
//
// The Microsoft __pragma operator: its operand is a list of tokens, of
// which the event carries the first and the last.
#include "pp-operand-ms-sys.h"
#define NUM 4996
#define POP __pragma(warning(pop))
#define OFF(n) __pragma(warning(disable : n))
#define WARNING warning
#define PK 1
__pragma(warning(push))
__pragma(warning(disable : NUM))
__pragma(WARNING(push))
OFF(NUM)
POP
__pragma
(
warning(pop)
)
// a pragma that the front end reads: the operand's macro is expanded
__pragma(pack(push, PK))
__pragma(pack(pop))
// a system header's macro: the program's argument is a macro, then a number in
// the middle of the operand
SYS_OFF(NUM)
SYS_OFF(4997)
#if 0
__pragma(warning(disable : 1))
#endif
