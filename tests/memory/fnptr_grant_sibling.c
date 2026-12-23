// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a table operation that calls a sibling and hands the object on: the sibling's contract gives the object and nothing behind `d->m`, so nothing that meets it can call the operation (the shape `fnptr_fence_sibling_operation.c` pinned as refused)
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
    CERASTES_REQUIRES(cerastes_reads(*o) && o->status != NULL && cerastes_owns(*d))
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
    CERASTES_REQUIRES(cerastes_reads(*o) && o->status != NULL && cerastes_owns(*d))
    CERASTES_ENSURES(cerastes_reads(*o) && cerastes_owns(*d))
{
  return o->status(d);
}

int main(void)
{
  struct more m = {my_read};
  struct base b = {my_status};
  struct dev d = {0, &m};
  return m.read(&b, &d) == 7 ? 1 : 0;
}
