// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11 (a): a C++ `inline` variable is one object for several files while K is one per file (M8)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the declaration; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static constexpr int K[3] = {1, 2, 3};
inline const int *const p = K;  // <- here

int main()
{
  return p[1] - 2;
}
