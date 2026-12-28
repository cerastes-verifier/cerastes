// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11 (a): a `static` local of an `inline` function with external linkage (M8)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the declaration; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static constexpr int K[3] = {1, 2, 3};

inline int second()
{
  static const int *const p = K;  // <- here
  return p[1];
}

int main()
{
  return second() - 2;
}
