// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_conv_readonly_cast.c
// Pins: a write that names a read-only block behind the cast stays refused by the read-only rule, not by the permission (record 0075 item 11)
// Pre-registered from table T-C (il-analyst-v), before any run; uncertain whether the encoder's address refusal or check.cpp's write refusal speaks: the tag and the line are the same
#include <cerastes.h>
#include <stddef.h>

static const char K[4] = {1, 2, 3, 4};

void f(void)
{
  ((char *)K)[0] = 0;  // <- here
}
