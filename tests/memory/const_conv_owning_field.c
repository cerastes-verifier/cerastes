// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/reject_owning_field_const_pointee.c`: `owning` on a field of pointer-to-`const` type
#include <cerastes.h>

struct S {
  const int *q CERASTES_OWNING;
  int k;
};

int ident(int a)
{
  return a;
}
