// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: `#pragma weak` with `=` for a function that is not `static`: a second name of it
#include <cerastes.h>

int count(void)
{
  return 7;
}
#pragma weak pub = count
int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}
