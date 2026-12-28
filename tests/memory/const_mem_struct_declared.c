// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure with a `const` member that no object has is declared and accepted (0043 item 2 amended by 0078 item 10; was negative/reject_struct_const_member.c)
// Pre-registered: question 1545 lists this outcome; measured before the move (record 0078 item 10)
#include <cerastes.h>

struct C {
  const int c;
  int d;
};

int ident(int a)
{
  return a;
}
