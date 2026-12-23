// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), a macro that only copies an annotation stays accepted: a unit-test macro pastes a name with `##` and takes a body with a loop invariant, a measure and a check through `__VA_ARGS__`. The twins: negative/two_readings_va_opt_statement.c, negative/two_readings_condition.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

#define TEST(name, ...) int test_##name(void) CERASTES_ENSURES(r, r == 0) __VA_ARGS__

TEST(count, {
  int x = 0;
  CERASTES_INVARIANT(0 <= x && x <= 3)
  CERASTES_DECREASES(3 - x)
  while (x < 3)
  {
    x = x + 1;
  }
  CERASTES_CHECK(x == 3);
  return x - 3;
})

int run(void)
    CERASTES_ENSURES(r, r == 0)
{
  return test_count();
}
