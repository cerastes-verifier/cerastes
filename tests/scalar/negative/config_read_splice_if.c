// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E2: `__EDG__` split by a backslash and a newline in an `#if` line; refused at the line where the name starts
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#if` line (where the name starts); UNSURE as the sibling. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if __ED\
G__
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
