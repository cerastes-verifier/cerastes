// expect: rejected cerastes-unsupported_type @ L13
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: `free` of a static matrix through a cast: the pointer to a row is refused before any permission is asked
// Pre-registered from record 0078 item 7 (Part A); tag and line read at the first build
#include <cerastes.h>
#include <stdlib.h>

static const int M[2][2] = {{1, 2}, {3, 4}};

int main(void)
{
  free((void *)M);  // <- here
  return 0;
}
