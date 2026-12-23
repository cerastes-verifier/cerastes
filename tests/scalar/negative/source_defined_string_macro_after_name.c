// expect: rejected cerastes-ambiguous_source_text @ L10
// mode: c23, c++20
// twin: tests/scalar/source_defined_string_macro.c
// Pins: (j) a limit, fail closed: after another name on the line, the operand of a `defined` counts as expanded, so a macro that holds a string is refused there although the front end, gcc and clang all agree on the text (V is 2); home M8
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (j) and Audit E (session 11, S1), before any run of this file: one error, at the `#if` line.
#include <cerastes.h>

#define LEVEL 1
#define LOG_FILE "debug.log"
#if LEVEL > 0 && !defined(LOG_FILE)
#define V 1
#else
#define V 2
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return V;
}
