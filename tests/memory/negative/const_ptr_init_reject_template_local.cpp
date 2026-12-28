// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c++20
// twin: tests/memory/const_ptr_init_constexpr.cpp
// Pins: record 0078 item 11 (a): a `static` local of a function template (M8)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_declaration at the declaration; UNSURE: the tag and the line (a template may be refused before the local)
// Corrected after the first run of the built code: the template is refused first, at its head
#include <cerastes.h>
#include <stddef.h>

static constexpr int K[3] = {1, 2, 3};

template <class T>  // <- here
int second()
{
  static const int *const p = K;
  return p[1];
}

int main()
{
  return second<int>() - 2;
}
