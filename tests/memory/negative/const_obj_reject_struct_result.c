// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/const_obj_param_struct.c
// Pins: a `const` structure as a function's result stays refused (record 0044 item 3 text): no test had it; named by a typedef, since C warns of a `const` written on a return type
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};
typedef const struct P const_p;
const_p make(void)  // <- here
{
  struct P p = {1, 2};
  return p;
}
