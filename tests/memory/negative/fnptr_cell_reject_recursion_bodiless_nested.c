// expect: rejected cerastes-function_pointer_recursion @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_bodiless_struct.c
// Pins: record 0076 items 7 and 8 (C4): the same where the member sits in a structure member of the parameter's structure, behind a second pointer
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

struct outer {
  struct ops *in;
  int k;
};

void fire(const struct outer *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->in != NULL && cerastes_reads(*s->in))
    CERASTES_ENSURES(cerastes_reads(*s) && s->in == cerastes_old(s->in) && cerastes_reads(*s->in));

static int handler(int x)
{
  struct ops none = {NULL};
  struct outer o = {&none, 0};
  fire(&o);
  return x;
}

int use(void)
{
  struct ops a = {handler};  // <- here
  return a.cb != NULL;
}
