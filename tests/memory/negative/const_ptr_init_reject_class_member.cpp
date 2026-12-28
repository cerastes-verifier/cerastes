// expect: rejected cerastes-unsupported_declaration @ L12
// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11 (a) and record 0017: a `constexpr` pointer that is a class's static member
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the member; UNSURE: the tag and the line
// Corrected after the first run of the built code: the class had no non-static member and was refused as an empty struct first; a class with a static data member is refused at its head (M7), before the member is read
#include <cerastes.h>
#include <stddef.h>

static constexpr int K[3] = {1, 2, 3};
struct R {  // <- here
  int x;
  static constexpr const int *p = K;
};

int main()
{
  return R::p[1] - 2;
}
