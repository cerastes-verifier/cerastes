// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 items 1 and 3: two atoms over one object of a parameter lent whole; a share of a parameter's cell and of a local's kept and given back before a write
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>
static const int K[2] = {1, 2};

struct pair {
  int a;
  int b;
};

void set_pair(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  p->a = 1;
  p->b = 2;
}

void look(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void look_held(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void two_atoms_lent_whole(struct pair *p)
    CERASTES_REQUIRES(cerastes_owns(p->a) && cerastes_owns(p->b))
    CERASTES_ENSURES(cerastes_owns(p->a) && cerastes_owns(p->b))
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  set_pair(p);
  p->a = 3;
  p->b = 4;
}

void write_after_local(void)
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  int x = 0;
  look(&x);
  x = 1;
  CERASTES_CHECK(x == 1);
}

void write_after_parameter(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  const int *kp = K;
  int kk = *kp;
  CERASTES_CHECK(kk == 1);
  look_held(p);
  *p = 1;
}
