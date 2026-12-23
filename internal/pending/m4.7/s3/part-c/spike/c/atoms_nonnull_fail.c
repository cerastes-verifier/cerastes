#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int f1(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int f2(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  return x + 2;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, x <= r && r <= 200);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, x <= r && r <= 200)
{
  if (fp == 1) {
    return f1(x);
  }
  if (fp == 2) {
    return f2(x);
  }
  return fnptr_ext_k(x, fp);
}

static void inc_p(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
  *p = *p + 1;
}

void fnptr_ext_b(int *p, fp_t fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200);

void fnptr_call_b(int *p, fp_t fp)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= *p && *p <= 200)
{
  if (fp == 101) {
    inc_p(p);
    return;
  }
  fnptr_ext_b(p, fp);
}

struct t {
  fp_t cb;
  int *data;
};

void fire(struct t *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_owns(*s->data) && 0 <= *s->data && *s->data <= 100)
    CERASTES_ENSURES(cerastes_owns(*s) && s->data == cerastes_old(s->data) && cerastes_owns(*s->data) && 0 <= *s->data && *s->data <= 200)
{
  if (s->data != NULL) {
    fnptr_call_b(s->data, s->cb);
  }
}

int main(void)
{
  int d = 4;
  struct t s = {101, &d};
  fire(&s);
  CERASTES_CHECK(d <= 200);
  return 0;
}
