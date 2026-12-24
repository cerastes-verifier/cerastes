// expect: rejected cerastes-unsupported_declaration @ L6
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: `#ident` is refused in a C++ file.
#include <cerastes.h>

#ident "x"  // <- here

int main()
{
  return 0;
}
