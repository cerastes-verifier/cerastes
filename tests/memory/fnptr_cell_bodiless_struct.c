// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C4): a function without a body that takes `struct s *` with a function-pointer member, under `reads`: its implementer does not call it back, so there is no cycle, and the member is framed
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

void fire(const struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s));

static int handler(int x)
{
  return x;
}

int use(void)
{
  struct ops a = {handler};
  fire(&a);
  return a.cb(1) > 0;
}
