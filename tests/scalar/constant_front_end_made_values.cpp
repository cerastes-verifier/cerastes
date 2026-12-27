// expect: verified
// expect: native-ok
// Pins: record 0020, question 1614: the zeros that the front end makes of its own stay accepted: `T{}` and `T()`, a null pointer, a default argument `= {}`, a file-scope `{}`, and a written or named 0 as a `case` label of another type, which the front end converts
#include <cerastes.h>

namespace of_tee_braces
{
enum class E { a, b };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return int{} + static_cast<int>(E{});
}
}

namespace of_tee_ptr
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  typedef int* P;
  int* p = P();
  return p == nullptr ? 0 : 1;
}
}

namespace of_tee_ptr_braces
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  typedef int* P;
  int* p = P{};
  return p == nullptr ? 0 : 1;
}
}

namespace of_tee_struct
{
struct S { int x; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  S s = S();
  return s.x;
}
}

namespace of_tee_struct_braces
{
struct S { int x; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  S s = S{};
  return s.x;
}
}

namespace of_tee_temp_member
{
struct S { int x; };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int sum = S().x + S{}.x;
  CERASTES_CHECK(sum == 0);
  return sum;
}
}

namespace of_cast_null
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int* q = static_cast<int*>(nullptr);
  return q == nullptr ? 0 : 1;
}
}

namespace of_null_cmp
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int* q {};
  return q != nullptr ? 1 : 0;
}
}

namespace of_default_int
{
int g(int x = {})
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g();
}
}

namespace of_default_bool
{
bool g(bool x = {})
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g() ? 1 : 0;
}
}

namespace of_default_enum
{
enum class E { a, b };
E g(E x = {})
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return static_cast<int>(g());
}
}

namespace of_default_ptr
{
int g(int* x = {})
    CERASTES_REQUIRES(x == nullptr)
    CERASTES_ENSURES(r, r == 0)
{
  return x == nullptr ? 0 : 1;
}
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return g();
}
}

namespace of_global_value_init
{
constexpr int a[2] {};
constexpr bool b {};
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return a[0] + (b ? 1 : 0);
}
}

namespace of_global_scalar_braces
{
constexpr int x {};
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return x;
}
}

namespace of_global_const_braces
{
const int x {};
int f()
    CERASTES_ENSURES(r, r == 0)
{
  return x;
}
}

namespace of_label_zero_long
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  long k = 0;
  switch (k)
  {
    case 0:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_zero_unsigned
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  unsigned k = 0;
  switch (k)
  {
    case 0:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_zero_expr_long
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  long k = 0;
  switch (k)
  {
    case 1 - 1:
      return 0;
    case sizeof(int) - 3:
      return 1;
    default:
      return 1;
  }
}
}

namespace of_label_named_zero_long
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  constexpr int Z = 0;
  long k = 0;
  switch (k)
  {
    case Z:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_enum_zero_long
{
enum { zero };
int f()
    CERASTES_ENSURES(r, r == 0)
{
  long k = 0;
  switch (k)
  {
    case zero:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_false
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  unsigned k = 0;
  switch (k)
  {
    case false:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_char_zero
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  int k = 0;
  switch (k)
  {
    case '\0':
      return 0;
    default:
      return 1;
  }
}
}

namespace of_label_zero_char
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  char k = 0;
  switch (k)
  {
    case 0:
      return 0;
    default:
      return 1;
  }
}
}

namespace of_zero_long_init
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  long x = 0;
  unsigned y = 0;
  char c = 0;
  return x == 0 && y == 0U && c == 0 ? 0 : 1;
}
}

namespace of_zero_long_array
{
int f()
    CERASTES_ENSURES(r, r == 0)
{
  constexpr long a[2] = {0, 1 - 1};
  return static_cast<int>(a[0] + a[1]);
}
}
