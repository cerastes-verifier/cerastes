// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_const_functions.h:L19
// mode: c23, c++20
// twin: tests/memory/static_header_constants.c
// Pins: record 0076 item 8, question 841: an element of a header's `static` `const` array of functions is one file's own function: only integers and characters stand for their values
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_const_functions.h"

unop get(void)
{
  return tab[0];
}
