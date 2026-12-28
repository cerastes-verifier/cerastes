// expect: error postcondition @ L25
// expect: error postcondition @ L34
// expect: error postcondition @ L41
// expect: error postcondition @ L50
// expect: error postcondition @ L58
// expect: error postcondition @ L65
// expect: error postcondition @ L73
// expect: error postcondition @ L79
// twin: tests/scalar/library_traits_libstdcxx.cpp
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: the must-fail side of library_traits_libstdcxx.cpp: the traits' types keep the compilers' values, so a wrong claim is reported (a wrong size, a reference that is none, the wrong overload)
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_remove_const(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == n)
{
  std::remove_const<const int>::type x = n;
  x += 1;
  return x;  // <- here
}

int of_remove_cv(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == n + 1)
{
  std::remove_cv<const volatile int>::type x = n;
  x += 2;
  return x;  // <- here
}

int of_remove_volatile(void)
    CERASTES_ENSURES(r, r == 1)
{
  std::remove_volatile<volatile long>::type x = 0;
  return pick(x);  // <- here
}

int of_remove_reference(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 1;
  std::remove_reference<int&>::type y = x;
  y = 5;
  return x + 0 * y;  // <- here
}

int of_remove_cvref(void)
    CERASTES_ENSURES(r, r == 1)
{
  std::remove_cvref<const long&>::type x = 0;
  x = 7;
  return pick(x);  // <- here
}

int of_enable_if(void)
    CERASTES_ENSURES(r, r == 1)
{
  std::enable_if<true, long>::type x = 0;
  return pick(x);  // <- here
}

int of_the_alias(void)
    CERASTES_ENSURES(r, r == 2)
{
  std::remove_const_t<const int> x = 0;
  x = 3;
  return pick(x);  // <- here
}

int of_sizeof(void)
    CERASTES_ENSURES(r, r == 16)
{
  return static_cast<int>(sizeof(std::remove_reference<int&>::type) + sizeof(std::enable_if<true, int>::type));  // <- here
}
