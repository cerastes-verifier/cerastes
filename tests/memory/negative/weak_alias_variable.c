// expect: rejected cerastes-unsupported_declaration @ L8
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: `#pragma weak` with `=` for a variable: another file could write it under the second name
#include <cerastes.h>

static int v = 1;
#pragma weak pub = v
int main(void)
{
  return v - v;
}
