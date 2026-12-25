// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/const_array_reject_const_cast.cpp`: a `static const` array read through `const_cast<int *>(K)`
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f()
{
  int *p = const_cast<int *>(K);
  return p[0];
}
