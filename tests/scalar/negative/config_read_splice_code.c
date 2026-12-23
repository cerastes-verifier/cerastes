// expect: rejected cerastes-config_macro_read @ L11
// mode: c23, c++20
// twin: tests/scalar/config_names_in_comments_and_strings.c
// Pins: E2: `__EDG_VERSION__` split by a backslash and a newline in code; refused at the line where the name starts
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the line where the name starts; UNSURE as the siblings. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  int n = __EDG_VER\
SION__;
  return n > 0;
}
