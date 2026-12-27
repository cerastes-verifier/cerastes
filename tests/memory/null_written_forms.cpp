// expect: verified
// expect: native-ok
// Pins: record 0084 C1 (a) and (c) with question 2018: `P()`, `P{}` and a member of `S{}` are nulls that the program wrote. Twin: negative/null_written_forms_wrong.cpp
#include <stddef.h>
#include <cerastes.h>

using IP = int*;
struct S { int* p; int n; };

int value_initialized(void)
    CERASTES_ENSURES(r, r == 3)
{
  int* a = IP();
  int* b = IP{};
  S s{};
  int n = 0;
  if (a == nullptr) { n = n + 1; }
  if (b == nullptr) { n = n + 1; }
  if (s.p == nullptr) { n = n + 1; }
  return n;
}
