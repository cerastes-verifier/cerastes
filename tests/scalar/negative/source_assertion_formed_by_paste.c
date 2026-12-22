// expect: rejected cerastes-ambiguous_source_text @ L11
// mode: c23, c++20
// twin: tests/scalar/source_system_paste_in_condition.c
// Pins: (f) a gcc assertion whose `%:` a paste forms: gcc takes the `#if` as true (SEEN is 1), the front end as false. The line also holds the predicate name `cpu`, which alone refuses it, and it reaches a macro of the program that pastes
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (f) and M4.6 session 11's il-analyst (il-analyst-679b/hole/h1.c), before the build with the rule exists: one error at line 11.
#include <cerastes.h>

#define E
#define J(a) a##:
#define H(x) J(x)
#if H(% E) cpu(x86_64)
#define SEEN 1
#endif
#ifndef SEEN
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
