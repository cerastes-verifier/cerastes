// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 7: `const` arrays reached through `using` and `decltype`, and `constexpr` arrays: of a scoped enumeration with a zero-filled element, a matrix and an array of structures
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <cstddef>

using T3 = const int[3];
enum class Mode { Off, On, Auto };

static T3 K = {1, 2, 3};
static decltype(K) N = {7, 8, 9};
static constexpr Mode M[3] = {Mode::On, Mode::Auto};
struct P {
  int x;
};
static constexpr int G[2][2] = {{1, 2}, {3}};
static constexpr P T[2] = {{5}, {6}};

int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == K[i])
{
  return K[i];
}

int pick(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == (M[i] == Mode::On ? 1 : 0))
{
  return M[i] == Mode::On ? 1 : 0;
}

int main(void)
{
  int a = at(2) + pick(0);
  int g = G[0][1];
  CERASTES_CHECK(a == 4 && N[0] == 7 && N[2] == 9 && M[2] == Mode::Off);
  CERASTES_CHECK(g == 2 && G[1][1] == 0 && T[1].x == 6);
  return (a - 4) + (N[0] - 7) + (g - 2) + (T[0].x - 5);
}
