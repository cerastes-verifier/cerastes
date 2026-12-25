// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_redeclared_variable.h:L7
// mode: c23
// c-only: C++ refuses a second declaration of a `static` variable at file scope that defines it
// twin: tests/memory/static_header_extern.c
// Pins: record 0076 item 8, question 841: a `static` variable that the header declares and this file defines: the definition stands here, an earlier declaration in the header
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_redeclared_variable.h"

[[maybe_unused]] static int slot = 0;

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
