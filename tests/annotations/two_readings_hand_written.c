// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), a `[[cerastes::...]]` group written by hand through a macro of the program and an annotation behind `#ifdef __CERASTES__` (defined in both readings) stay accepted: a group written by hand stands in both readings and is taken away from both. The twins: negative/two_readings_empty_probe.c, negative/two_readings_formed_name.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

#ifdef __CERASTES__
#define MY_CHECK(e) [[cerastes::check(e)]]
#else
#define MY_CHECK(e)
#endif

int h(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 1)
{
  MY_CHECK(x == 1);
#ifdef __CERASTES__
  CERASTES_CHECK(x > 0);
#endif
  return x;
}
