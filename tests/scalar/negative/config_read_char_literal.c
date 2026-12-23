// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_define_operand.c
// Pins: record 0011 item 4, fail-closed list: a listed name as a run of identifier characters inside a character literal counts as a read
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#define` line. UNSURE: the record says the reader reports those runs. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define C '__EDG__'

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
