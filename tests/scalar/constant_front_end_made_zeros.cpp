// expect: verified
// expect: native-ok
// Pins: record 0020, question 1614: the zeros that the front end makes of its own stay accepted: `return {}` of a structure, `f({})`, a `static` local and a `for` initialized with `{}`, a partial array and a partial member array, `x = {}`
#include <cerastes.h>

namespace of_ret_struct
{
struct S { int x; };
S g()
    CERASTES_ENSURES(r, r.x == 0)
{
  [[maybe_unused]] S s {};
  CERASTES_CHECK(s.x == 0);
  return {};
}
}

namespace of_call_int
{
int g(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g({});
}
}

namespace of_call_bool
{
bool g(bool x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g({}) ? 1 : 0;
}
}

namespace of_call_ptr
{
int g(int* x)
    CERASTES_REQUIRES(x == nullptr)
    CERASTES_ENSURES(r, r == 0)
{
  return x == nullptr ? 0 : 1;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g({});
}
}

namespace of_static_scalar
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static int s {};
  s = 0;
  return s;
}
}

namespace of_static_scalar_eq
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static int s = {};
  s = 0;
  return s;
}
}

namespace of_static_array
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static int s[2] {};
  s[0] = 0;
  return s[0];
}
}

namespace of_static_const_array
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static constexpr int s[2] = {};
  return s[1];
}
}

namespace of_static_struct
{
struct S { int x; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  static S s {};
  s.x = 0;
  return s.x;
}
}

namespace of_for_braces
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int s = 0;
  CERASTES_INVARIANT(s == 0)
  CERASTES_DECREASES(0)
  for (int i {}; i < 0 && false; ++i)
  {
    ++s;
  }
  return s;
}
}

namespace of_partial_array
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1};
  return a[3];
}
}

namespace of_partial_array_braces
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] {};
  return a[3];
}
}

namespace of_partial_member_array
{
struct T { int v[3]; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  T t {{1}};
  return t.v[2];
}
}

namespace of_partial_array_global
{
constexpr int a[4] = {1};
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return a[3];
}
}

namespace of_partial_array_2d
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int a[2][2] = {{1}};
  return a[1][1];
}
}

namespace of_assign_int
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int x = 1;
  x = {};
  return x;
}
}

namespace of_assign_bool
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  bool x = true;
  x = {};
  return x ? 1 : 0;
}
}

namespace of_assign_ptr
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int y = 0;
  int* x = &y;
  x = {};
  return x == nullptr ? 0 : 1;
}
}

namespace of_assign_enum
{
enum class E { a, b };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  E e = E::b;
  e = {};
  return static_cast<int>(e);
}
}

namespace of_assign_member
{
struct S { int x; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  S s {1};
  s.x = {};
  return s.x;
}
}

namespace of_assign_elem
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int a[2] = {1, 2};
  a[0] = {};
  return a[0];
}
}

// `main` without a `return`: the front end adds `return 0`
int main()
    CERASTES_ENSURES(r, r == 0)
{
  int x {};
  x = x + 1;
}
