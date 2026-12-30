// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/call_lend_param_atoms.c
// Pins: record 0086 item 1: the callee keeps a share of a local it was lent: the write after it fails under the named amount
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

struct pair {
  int a;
  int b;
};

void set_pair(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->a = 1;
  p->b = 2;
}

void look(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(true);

void look_held(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void two_atoms_lent_whole(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  set_pair(p);
  p->a = 3;
  p->b = 4;
}

void write_after_local(void)
{
  int x = 0;
  look(&x);
  x = 1;
  CERASTES_CHECK(x == 1);
}

void write_after_parameter(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  look_held(p);
  *p = 1;
}
