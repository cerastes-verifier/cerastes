// expect: rejected cerastes-function_pointer_recursion @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_empty_contract.c
// Pins: G1: a place through a loaded pointer that an atom follows
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef int plain_fn(int x);

struct ops {
  plain_fn *cb;
};

static int f(int x);

struct box {
  struct ops *q;
};

void run(const struct box *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->q != NULL && cerastes_reads(*p->q))
    CERASTES_ENSURES(cerastes_reads(*p) && p->q == cerastes_old(p->q) && cerastes_reads(*p->q));

static int f(int x)
{
  struct ops o = {f};  // <- here
  struct box b = {&o};
  run(&b);
  return x;
}

int use(int x)
{
  return f(x);
}
