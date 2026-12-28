// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1535; was `negative/const_array_reject_struct_elem.c`): a `static const` array of structures is read-only storage, and a function reads its members
#include <cerastes.h>
#include <stddef.h>
struct P {
  int a;
};
static const struct P Q[2] = {{1}, {2}};

int use(void)
{
  return Q[0].a + Q[1].a;
}
