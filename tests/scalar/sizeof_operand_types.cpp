// expect: verified
// expect: native-ok
// verify-options: --stdlib=libc++
// Pins: record 0084 C7, question 2026: the C++ spellings on the list: `decltype` of a name and of a call of a function of a verified file, `T{e}`, `T(e)`, a `static_cast`,
// a deduced `auto` and `decltype(auto)`, `nullptr` and `__null` as arms; the underlying type of an enumeration of a verified file; `decltype` of a function's address and operators over a function pointer; an object and a member of a C header; tied to libc++ because with libstdc++ `std::underlying_type_t` of an enumeration of a verified file is refused (fail closed)
#include <stdio.h>
#include <time.h>
#include <type_traits>
#include <cerastes.h>

struct s { int a; long b; };
enum class small : unsigned char { a };
enum plain { p0, p1 };

long one(int k) CERASTES_ENSURES(r, r == k) { return k; }
int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }

unsigned long of_the_underlying_type_of_a_scoped_enumeration()
    CERASTES_ENSURES(r, r == 2)
{
  return sizeof(__underlying_type(small)) + sizeof(std::underlying_type_t<small>);
}

int of_the_underlying_type_by_the_builtin()
    CERASTES_ENSURES(r, r == 2)
{
  __underlying_type(plain) x = 0;
  return pick(x);
}

int of_the_underlying_type_by_the_trait()
    CERASTES_ENSURES(r, r == 2)
{
  std::underlying_type_t<plain> x = 0;
  return pick(x);
}

int of_decltype_of_a_function_address()
    CERASTES_ENSURES(r, r == 1)
{
  decltype(&one) p = &one;
  return p != nullptr;
}

int of_a_comparison_of_a_function_pointer()
    CERASTES_ENSURES(r, r == 2)
{
  [[maybe_unused]] decltype(&one) p = nullptr;
  return static_cast<int>(sizeof(p == nullptr) + sizeof(!p));
}

int of_decltype(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 4)
{
  decltype(x) first = 1;
  decltype(x) second = x;
  decltype(one(1)) third = 3;
  return static_cast<int>(third) + first + second;
}

int of_written_types(int c)
    CERASTES_ENSURES(r, r == 16)
{
  return static_cast<int>(sizeof(long{0}) + sizeof(long(c)) - sizeof(char{0}) - sizeof(static_cast<char>(c)) + sizeof(int{}) - 2u);
}

int of_deduced(void)
    CERASTES_ENSURES(r, r == 24)
{
  [[maybe_unused]] auto x = 1L;
  [[maybe_unused]] decltype(auto) y = 2L;
  return static_cast<int>(sizeof(x) + sizeof(y) + sizeof(__null));
}

int of_null_arms(int c, int* p)
    CERASTES_ENSURES(r, r == 8)
{
  return static_cast<int>(sizeof(*(c != 0 ? nullptr : p)) + sizeof(*(c != 0 ? p : __null)));
}

int of_a_copy_by_decltype()
    CERASTES_ENSURES(r, r == 1)
{
  int x = 1;
  [[maybe_unused]] decltype(x) y = x;
  y = 5;
  return x;
}

int of_an_extension_value()
    CERASTES_ENSURES(r, r == 1)
{
  int x = 1;
  int y = __extension__ x;
  return y;
}

// C++: an object and a member of a C header under `sizeof`
unsigned long of_a_c_header_member()
    CERASTES_ENSURES(r, r == 4)
{
  return sizeof(((struct tm*)0)->tm_year);
}

unsigned long of_a_c_header_object()
    CERASTES_ENSURES(r, r == 8)
{
  return sizeof(stdin);
}
