// expect: error null-dereference @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_sibling.c
// Pins: G1: the accepted sibling call still owes its non-null row
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct more;

struct dev {
  int state;
  struct more *m;
};

typedef int status_fn(struct dev *d)
    CERASTES_REQUIRES(cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_owns(*d));

struct base {
  status_fn *status;
};

typedef int read_fn(const struct base *o, struct dev *d)
    CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_reads(*o) && cerastes_owns(*d));

struct more {
  read_fn *read;
};

static int my_status(struct dev *d)
    CERASTES_REQUIRES(cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_owns(*d))
{
  d->state = 1;
  return 1;
}

static int my_read(const struct base *o, struct dev *d)
    CERASTES_REQUIRES(cerastes_reads(*o) && cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_reads(*o) && cerastes_owns(*d))
{
  return o->status(d);  // <- here
}

int main(void)
{
  struct more m = {my_read};
  struct base b = {my_status};
  struct dev d = {0, &m};
  return m.read(&b, &d) == 7 ? 1 : 0;
}
