// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_not_followed.c
// Pins: G1: a `reads` callee changes nothing: the member is still null
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct ops {
  int (*cb)(int);
};

struct outer {
  struct ops *in;
  int k;
};

void fire(const struct outer *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s));

static int handler(int x)
{
  struct outer o = {NULL, 0};
  fire(&o);
  CERASTES_CHECK(o.in != NULL);  // <- here
  return x;
}

int use(void)
{
  struct ops a = {handler};
  return a.cb != NULL;
}
