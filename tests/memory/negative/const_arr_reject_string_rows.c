// expect: rejected cerastes-unsupported_declaration @ L7
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_arrays.c
// Pins: a `const` table of strings as rows is refused, as the array without `const` is
#include <cerastes.h>

static const char S[3][8] = {"ab", "c"};  // <- here

int main(void)
{
  return S[0][0] == 'a' ? 0 : 1;
}
