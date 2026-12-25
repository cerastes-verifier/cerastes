// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 2 (S15; was `reject_case_const_address_taken.cpp`, 0017, 0032 item 4, question 78): in C++ a `const` local whose address is taken is a frozen cell, and a `case` may still name its value
#include <cerastes.h>

int case_cell(int a)
{
  const int k = 5;
  const int *q = &k;
  switch (a) {
  case k:
    return *q;
  default:
    return 0;
  }
}
