// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L41
// expect: rejected cerastes-unsupported_expression @ L52
// twin: tests/scalar/constant_front_end_made_values.cpp
// Pins: record 0020, question 1614: a computed offset of an address that the front end kept nothing of is refused
#include <string_view>
#include <cerastes.h>

// the front end computes 2; g++ 16, clang 21 and libc++ compute 1
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
// the front end drops what was written with the type
#define SIZE sizeof(char[DIFF])

// the compilers return 1
int of_a_subscript(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {0, 1, 2};
  int* p = &a[SIZE];  // <- here
  return *p;
}

// the compilers return 1
int of_a_sum(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {0, 1, 2};
  int* p = a + SIZE;  // <- here
  return *p;
}

// the compilers write `a[1]` and return 1
int written_through(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  int a[3] = {0, 0, 0};
  int* p = &a[SIZE];  // <- here
  *p = 7;
  return a[1] == 7 ? 1 : 0;
}
constexpr int table[3] = {0, 1, 2};

// the compilers return 1
int of_a_file_scope_array(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  const int* p = &table[SIZE];  // <- here
  return *p;
}
