// expect: rejected cerastes-config_macro_read @ L7
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: record 0011 item 4, fail-closed list: a listed name inside a raw string literal counts as a read
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#define` line. UNSURE: the record says the reader reports those runs. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define S R"(__EDG__)"

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
