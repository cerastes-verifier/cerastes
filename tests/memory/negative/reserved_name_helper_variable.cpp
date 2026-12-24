// expect: rejected cerastes-unsupported_declaration @ L7
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: C++ does not mangle a variable of the global namespace, so `__divti3` is the symbol that the
// compilers call for a division of `__int128` values: without optimization the binary of gcc or clang jumps into the variable.
#include <cerastes.h>

int __divti3 = 1;  // <- here

int main(int argc, char** argv)
{
  (void)argv;
  __int128 x = 6;
  __int128 y = argc > 0 ? 2 : 3;
  __int128 q = x / y;
  CERASTES_CHECK(q == 3 || q == 2);
  return q == 3 || q == 2 ? 0 : 1;
}
