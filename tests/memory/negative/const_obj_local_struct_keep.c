// expect: error lifetime @ L28
// mode: c23, c++20
// twin: tests/memory/const_obj_local_struct.c
// Pins: a callee keeps a share of a nested member of a frozen structure
// Pre-registered from record 0078 item 2 (Part L), before any run
// Part L has no `permission` twin of its own: before Part C a frozen local cannot be written without a conversion the front end or cerastes refuses
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

struct P {
  int x;
  int y;
};

struct Q {
  struct P p;
  int n;
};

int use(void)
{
  const struct Q q = {{3, 4}, 5};
  keep(&q.p.y);
  return 0;  // <- here
}
