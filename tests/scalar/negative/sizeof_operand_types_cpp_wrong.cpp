// expect: error postcondition @ L21
// expect: error postcondition @ L29
// expect: error postcondition @ L35
// expect: error postcondition @ L48
// expect: error postcondition @ L55
// expect: error postcondition @ L61
// expect: error postcondition @ L67
// twin: tests/scalar/sizeof_operand_types.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C7, the must-fail side of sizeof_operand_types.cpp: the accepted C++ spellings keep the compilers' values, so a wrong claim is reported; tied to libc++ as its positive is: with libstdc++ `std::underlying_type_t` of an own enumeration is refused
#include <type_traits>
#include <stdio.h>
#include <time.h>
#include <cerastes.h>
int of_a_copy_by_decltype()
    CERASTES_ENSURES(r, r == 5)
{
  int x = 1;
  decltype(x) y = x;
  y = 5;
  return x + 0 * y;  // <- here
}

int of_an_extension_value()
    CERASTES_ENSURES(r, r == 0)
{
  int x = 1;
  int y = __extension__ x;
  return y;  // <- here
}

int of_null_arms(int c, int* p)
    CERASTES_ENSURES(r, r == 4)
{
  return static_cast<int>(sizeof(*(c != 0 ? nullptr : p)) + sizeof(*(c != 0 ? p : __null)));  // <- here
}

enum plain { p0, p1 };

long one(int k) CERASTES_ENSURES(r, r == k) { return k; }
int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_the_underlying_type_by_the_trait()
    CERASTES_ENSURES(r, r == 1)
{
  std::underlying_type_t<plain> x = 0;
  return pick(x);  // <- here
}

int of_decltype_of_a_function_address()
    CERASTES_ENSURES(r, r == 2)
{
  decltype(&one) p = &one;
  return p != nullptr;  // <- here
}

unsigned long of_a_c_header_member()
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(((struct tm*)0)->tm_year);  // <- here
}

unsigned long of_a_c_header_object()
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(stdin);  // <- here
}
