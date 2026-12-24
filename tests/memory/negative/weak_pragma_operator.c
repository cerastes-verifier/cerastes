// expect: rejected cerastes-preprocessor_state_change @ L12
// mode: c23, c++20
// twin: tests/memory/static_local_counter.c
// Pins: 0076 item 8, question 832: the `_Pragma` form of `#pragma weak pub = count` is refused as every `_Pragma` of a verified
// file is (record 0074 item 18)
#include <cerastes.h>

static int count(void)
{
  return 7;
}
_Pragma("weak pub = count")
int main(void)
{
  int r = count();
  CERASTES_CHECK(r == 7);
  return 0;
}
