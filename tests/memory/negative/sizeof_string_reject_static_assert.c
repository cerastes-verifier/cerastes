// expect: rejected cerastes-unsupported_type @ L7
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: `static_assert` of a string literal's size has its own path and stays refused (record 0024 item 6)
#include <cerastes.h>

static_assert(sizeof("abc") == 4);  // <- here

int main(void)
{
  return 0;
}
