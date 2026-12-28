#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr E X[2] = {E::one, E::three};
  int a[(int)X[1] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
