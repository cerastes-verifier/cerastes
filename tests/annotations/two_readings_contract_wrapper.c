// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), a contract wrapper stays accepted: `#define NONNULL(p) CERASTES_REQUIRES((p) != NULL)` and a wrapper of an `ensures` that names the result. The twins: negative/two_readings_prevented_invocation.c, negative/two_readings_owning_marker.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>
#include <stddef.h>

#define NONNULL(p) CERASTES_REQUIRES((p) != NULL)
#define RETURNS(v) CERASTES_ENSURES(r, r == (v))
#define ID(...) __VA_ARGS__

int get(const int *p)
    NONNULL(p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
    CERASTES_ENSURES(r, r == *p)
{
  return *p;
}

int two(void)
    RETURNS(2)
{
  int x = 2;
  return ID(get(&x));
}
