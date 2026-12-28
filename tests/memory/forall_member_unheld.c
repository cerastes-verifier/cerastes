// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 6 (F2), audit M finding 1: the positive twin of negative/forall_member_unheld_wrong.c, where each clause holds the array
// Pre-registered from record 0082 item 6 (F2), after audit M
#include <cerastes.h>
#include <stddef.h>

struct two {
  int a[4];
  int b[4];
};

struct two gs;

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool next_pos(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i + 1] > 0;
}

CERASTES_PURE int first_pos(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(pos_at, a, 4))
{
  return a[0];
}

int by_parameter(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1 && cerastes_forall(pos_at, p->a, 4))
{
  (void)p;
  return 1;
}

int by_global(void)
    CERASTES_REQUIRES(cerastes_reads(gs) && cerastes_forall(pos_at, gs.b, 4))
    CERASTES_ENSURES(r, cerastes_reads(gs) && r == 1 && cerastes_forall(pos_at, gs.b, 4))
{
  return 1;
}

int by_next(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(next_pos, p->a, 3))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1 && cerastes_forall(next_pos, p->a, 3))
{
  (void)p;
  return 1;
}

int by_application(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1 && first_pos(p->a) > 0)
{
  (void)p;
  return 1;
}

void needs(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
{
  (void)p;
}

void caller(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
{
  needs(p);
}
