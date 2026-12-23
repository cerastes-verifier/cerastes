// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9 (F4; was `reject_struct_function_pointer_member.c`, 0043 item 2): a structure with a function-pointer member is accepted
#include <cerastes.h>

struct F {
  int (*fn)(int);
  int d;
};

int ident(int a)
{
  return a;
}
