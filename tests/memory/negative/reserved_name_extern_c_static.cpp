// expect: rejected cerastes-unsupported_declaration @ L7
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: g++ does not mangle a `static` function of an `extern "C"` block, so its symbol is the
// reserved name, as that of a `static` C function is (reserved_name_helper_static.c).
#include <cerastes.h>

extern "C" { static int __first(void) { return 1; } }  // <- here

int main()
{
  return __first() == 1 ? 0 : 1;
}
