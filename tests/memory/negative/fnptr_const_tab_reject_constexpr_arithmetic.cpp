// expect: rejected cerastes-unsupported_expression @ L26
// mode: c++20
// twin: tests/memory/fnptr_const_tab_constexpr.cpp
// Pins: S4: a C++ `constexpr` table of function pointers: an element reached by arithmetic is refused
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static constexpr unop table[3] = {inc, nullptr, dec};

int main()
{
  unop p = *(table + 1);  // <- here
  return p == nullptr;
}
