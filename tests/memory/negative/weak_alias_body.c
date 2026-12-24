// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: gcc and clang honour a `#pragma weak` inside a function body, where the front end keeps no
// IL entry of it: it is read where the front end processes the pragma, not from the IL
#include <cerastes.h>

static int count(void)
{
  return 7;
}
int main(void)
{
  int r = count();
#pragma weak pub = count
  CERASTES_CHECK(r == 7);
  return 0;
}
