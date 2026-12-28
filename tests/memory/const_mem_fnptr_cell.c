// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an automatic structure with a `const` function-pointer member, called through the member (0076 item 9's `const` half, lifted by 0078 item 10; was negative/fnptr_cell_reject_const_member.c)
// Pre-registered: question 1545 lists this outcome; measured before the move (record 0078 item 10)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*const cb)(int);
  int k;
};

int use(void)
{
  struct ops a = {inc, 0};
  return a.cb(1) + a.k;
}
