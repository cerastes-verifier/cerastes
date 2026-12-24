// expect: rejected cerastes-unsupported_declaration @ tests/memory/negative/headers/weak_second_name.h:L1
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: a `#pragma weak` in a header of the program is refused as one in the file is: the header is
// a verified file.
#include <cerastes.h>

static int count(void)
{
  return 7;
}

#include "headers/weak_second_name.h"

int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}
