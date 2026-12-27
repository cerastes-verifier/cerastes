#include <cerastes.h>
#include <string_view>
enum class E { zero, one, two, three, four };
struct P { int x; };
int f()
{
  static constexpr bool X[2] = {true, false};
  int a[(int)X[0] + 1];
  a[0] = 0;
  return (int)(sizeof(a) / sizeof(a[0])) + a[0];
}
