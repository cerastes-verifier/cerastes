// expect: rejected cerastes-unsupported_declaration @ tests/memory/negative/headers/ident_string.h:L1
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 836: `#ident` in a header of the program is refused as one in the file is.
#include <cerastes.h>

#include "headers/ident_string.h"

int main(void)
{
  return 0;
}
