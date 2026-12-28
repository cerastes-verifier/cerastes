// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (a): `const` pointers of static storage (internal, external, a `static` local) initialized with a `const` array's, a scalar's and a structure's address: each use folds to the address; in code, as a `reads` argument and in a contract
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in both modes; UNSURE: a `->` through a folded pointer (`pv->x`), the scalar as a `reads` argument
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

static const int K[3] = {1, 2, 3};
static const int N = 5;
static const struct S V = {3, 4};

static const int *const pk = K;
const int *const ek = K;
static const int *const pn = &N;
static const struct S *const pv = &V;

static int second_of(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && r == a[1])
{
  return a[1];
}

static int value_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int in_contract(void)
    CERASTES_ENSURES(r, r == pk[1] && r == 2)
{
  return pk[1];
}

static int in_static_local(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const int *const p = K;
  return p[2];
}

int main(void)
{
  int a = *pk;
  int b = pk[1];
  int c = ek[2];
  int d = *pn;
  int e = pv->x;
  int f = pv->y;
  CERASTES_CHECK(a == 1 && b == 2 && c == 3);
  CERASTES_CHECK(d == 5 && e == 3 && f == 4);
  int g = second_of(pk);
  int h = value_of(pn);
  int i = in_contract();
  int j = in_static_local();
  CERASTES_CHECK(g == 2 && h == 5 && i == 2 && j == 3);
  return a + b + c + d + e + f + g + h + i + j - 30;
}
