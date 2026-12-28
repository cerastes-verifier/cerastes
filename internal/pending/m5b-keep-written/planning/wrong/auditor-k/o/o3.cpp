#include <algorithm>
#include <type_traits>
#include <iterator>
#include <utility>
#include <array>
#include <cerastes.h>
template <class T, int N> struct Arr { T d[N]; T e[N * 2]; };
template <int N> int sum(const int (&a)[N])
    CERASTES_ENSURES(r, r == N)
{
  int t[N] = {};
  int u[N + 1] = {};
  (void)a;
  return N;
}
template <class T> int g(T n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int t[sizeof(T) * 2] = {};
  static_assert(std::is_same_v<T, int>);
  if constexpr (std::is_integral_v<T>) { int q = 0; (void)q; }
  return n;
}
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {};
  static_assert(std::max(3, 4) == 4);
  static_assert(std::size(a) == 4);
  static_assert(noexcept(3));
  static_assert((0, true));
  switch (n) { case 'a' + 1: break; case (int)sizeof(a): break; default: break; }
  Arr<int, 3> x {};
  (void)x;
  Arr<int, sizeof(a) / sizeof(*a)> y {};
  (void)y;
  return n;
}
int g1(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return g(n); }
int g2(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { int a[4] = {}; return sum(a); }
int main() { return f(1); }
