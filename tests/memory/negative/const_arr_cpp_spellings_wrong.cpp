// expect: error check @ L20
// expect: error postcondition @ L27
// expect: error check @ L32
// mode: c++20
// twin: tests/memory/const_arr_cpp_spellings.cpp
// Pins: a wrong element of an array reached through `using`, of a `constexpr` enumeration array and of a `constexpr` matrix
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <cstddef>

using T3 = const int[3];
enum class Mode { Off, On, Auto };

static T3 K = {1, 2, 3};
static constexpr Mode M[3] = {Mode::On, Mode::Auto};
static constexpr int G[2][2] = {{1, 2}, {3}};

static int matrix(void)
{
  CERASTES_CHECK(G[1][1] == 3);  // <- here
  return 0;
}

int at(void)
    CERASTES_ENSURES(r, r == 2)
{
  return K[2];  // <- here
}

int main(void)
{
  CERASTES_CHECK(M[2] == Mode::On);  // <- here
  return matrix();
}
