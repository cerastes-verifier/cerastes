// expect: verified
// expect: native-ok
// Pins: record 0084 C4 with question 2019 (the owner: "B"), question 2002 (`j32`): a call in a `sizeof` operand is accepted in the size of a C++ array, where the callee is declared in a verified file, its name has one declaration (a function declared again and defined counts as one; a trailing return type is a written one; `<stdint.h>` is no header of the C++ library), no type of the library stands in the operand and no other effect stands there; the bound has the size of the type of the callee. The twin: negative/array_bound_sizeof_call_wrong.cpp
#include <stdint.h>
#include <cerastes.h>
int one(int k);
int32_t fixed(int k);
long long wide(int);
int again(int k);
auto trailing(int k) -> long long;

int of_a_call()
    CERASTES_ENSURES(r, r == 1)
{
  int b[sizeof(one(1)) / sizeof(int)] = {};
  b[0] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_an_argument_with_an_operator()
    CERASTES_ENSURES(r, r == 1)
{
  int b[sizeof(one(1 + 2)) / sizeof(int)] = {};
  b[0] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_a_wider_result()
    CERASTES_ENSURES(r, r == 8)
{
  int b[sizeof(wide(0))] = {};
  b[7] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_a_redeclared_function()
    CERASTES_ENSURES(r, r == 4)
{
  int b[sizeof(again(0))] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_a_trailing_return_type()
    CERASTES_ENSURES(r, r == 8)
{
  int b[sizeof(trailing(0))] = {};
  b[7] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int of_a_type_of_a_c_header()
    CERASTES_ENSURES(r, r == 4)
{
  int b[sizeof(fixed(0))] = {};
  b[3] = 1;
  return (int)(sizeof b / sizeof b[0]) + 0 * b[0];
}

int again(int k) CERASTES_ENSURES(r, r == k) { return k; }
