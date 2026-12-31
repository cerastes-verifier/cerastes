// expect: error permission @ L60
// mode: c23, c++20
// twin: tests/memory/call_lend_struct_eight.c
// Pins: the lend needs every member: with one not held the bound minima do not excuse its own row
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

struct s {
  int a;
  int b;
  int c;
  int d;
  int e;
  int f;
  int g;
  int h;
};

int first_member(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a)
{
  return p->a;
}

int last_member(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->h)
{
  return p->h;
}

void whole_local(void)
{
  struct s v = {1, 2, 3, 4, 5, 6, 7, 8};
  int x = first_member(&v);
  CERASTES_CHECK(x == 1); (void)x;
  int y = last_member(&v);
  CERASTES_CHECK(y == 8); (void)y;
  v.h = 9;
  int z = last_member(&v);
  CERASTES_CHECK(z == 9); (void)z;
}

int held_for_reading(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a)
{
  return first_member(p);
}

int held_mixed(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_reads(p->b) && cerastes_owns(p->c) && cerastes_reads(p->d))
    CERASTES_REQUIRES(cerastes_owns(p->e) && cerastes_reads(p->f) && cerastes_owns(p->g))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_reads(p->b) && cerastes_owns(p->c) && cerastes_reads(p->d))
    CERASTES_ENSURES(cerastes_owns(p->e) && cerastes_reads(p->f) && cerastes_owns(p->g))
    CERASTES_ENSURES(r, p->a == cerastes_old(p->a))
{
  return last_member(p); // the caller holds seven of the eight members
}
