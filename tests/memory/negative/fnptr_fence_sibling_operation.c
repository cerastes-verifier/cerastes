// expect: rejected cerastes-function_pointer_recursion @ L48
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_type_reaches_type.c
// Pins: record 0076 item 8 (Audit C F1), a correct program of a table of operations where one calls a sibling and hands the object on: refused until the walk goes by what the contract grants
#include <cerastes.h>
#include <stddef.h>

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
  struct more m = {my_read};  // <- here
  struct base b = {my_status};
  struct dev d = {0, &m};
  return m.read(&b, &d) == 7 ? 1 : 0;
}
