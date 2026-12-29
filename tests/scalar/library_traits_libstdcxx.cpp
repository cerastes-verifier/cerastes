// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --stdlib=libstdc++
// Pins: record 0006 item 6 with question 2039, tied to libstdc++: there the front end resolves these traits' `::type` itself; the name is the library's, which closes a later contract (redecl_contract_later_libstdcxx.cpp), and must not close an ordinary body
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_remove_const(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == n + 1)
{
  std::remove_const<const int>::type x = n;
  x += 1;
  return x;
}

int of_remove_cv(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == n + 2)
{
  std::remove_cv<const volatile int>::type x = n;
  x += 2;
  return x;
}

int of_remove_volatile(void)
    CERASTES_ENSURES(r, r == 2)
{
  std::remove_volatile<volatile long>::type x = 0;
  return pick(x);
}

int of_remove_reference(void)
    CERASTES_ENSURES(r, r == 1)
{
  int x = 1;
  std::remove_reference<int&>::type y = x;
  y = 5;
  return x + 0 * y;
}

int of_remove_cvref(void)
    CERASTES_ENSURES(r, r == 2)
{
  std::remove_cvref<const long&>::type x = 0;
  x = 7;
  return pick(x);
}

int of_enable_if(void)
    CERASTES_ENSURES(r, r == 2)
{
  std::enable_if<true, long>::type x = 0;
  return pick(x);
}

int of_the_alias(void)
    CERASTES_ENSURES(r, r == 1)
{
  std::remove_const_t<const int> x = 0;
  x = 3;
  return pick(x);
}

int of_sizeof(void)
    CERASTES_ENSURES(r, r == 8)
{
  return static_cast<int>(sizeof(std::remove_reference<int&>::type) + sizeof(std::enable_if<true, int>::type));
}
