#include <cerastes.h>
struct Q { int a; constexpr bool operator==(const Q&) const = default; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  (void)sizeof(((int (*)[Q{1} == Q{1} ? 3 : n++])0)[0][0]);
  return n;
}
int main() { return f(1); }
