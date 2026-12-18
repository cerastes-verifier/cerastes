// expect: rejected cerastes-unsupported_expression @ L9
// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// verify-options: '-DHAVE=__has_include(<stddef.h>)' '-DP(x)=__has_##x'
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: a macro of the command line that holds `__has_include` (`-DHAVE`) and one that forms it by pasting (`-DP`): their replacement lists have no position in any file, so the scan of written tokens never saw them (both verified before this change); the record of the evaluation is nested in an invocation in the program's text, refused there (each #if line), both modes. No native-ok: the native compile gets no -D
// Expectation from the side session's probe r6.c (both lines refused on side-has-include's build; accepted on the base), written before this test's first run
#include <cerastes.h>
#if HAVE  // <- here
int f(void) { return 1; }
#endif
#if P(include)(<stddef.h>)  // <- here
int g(void) { return 1; }
#endif
