#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr E X[2] = {E::one, static_cast<E>(3 + (int)std::string_view("abc").find('c') * 0)};
  int a[(int)X[1] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
