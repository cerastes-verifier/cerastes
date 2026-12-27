// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c++20
// twin: tests/scalar/type_trait_remove_pointer.cpp
// Pins: record 0011 item 7 (questions 1042, 1603) and record 0020 (question 1607): an operand that EDG and g++ evaluate and clang does not (`n++` under the builtin, under `sizeof`); the bound makes it a variable length array, and that rule comes first: the refusal of the builtin is reported only where nothing else is
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(0 < n && n < 10)
{
  return sizeof(__remove_extent(int[n++]));  // <- here
}
