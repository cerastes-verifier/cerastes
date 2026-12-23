// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 2: one function has one number, whatever declaration names it: two `extern "C"` declarations in two namespaces, and a using-declaration
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

namespace a {
extern "C" int cf(int x);
int f(int x)
{
  return x;
}
}

namespace b {
extern "C" int cf(int x);
}

extern "C" int cf(int x)
{
  return x;
}

using a::f;

int use()
{
  int (*p)(int) = a::cf;
  int (*q)(int) = b::cf;
  CERASTES_CHECK(p == q);
  int (*r)(int) = a::f;
  CERASTES_CHECK(r == f);
  return p == q && r == f ? 0 : 1;
}
