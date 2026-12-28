// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: the written addresses `&g`, `(&g)`, `(int *)&g` and an array's name stay accepted and known in every place of a `const` array of pointers
// Pre-registered from record 0078 item 7 (Part A), before edg-backend-b's build
#include <cerastes.h>
#include <stddef.h>

static int g;
static int a3[1];

static void is_g(int *p)
    CERASTES_REQUIRES(p == &g)
{
  (void)p;
}

struct s {
  int *p[3];
  int n;
};

struct e {
  int *p;
  int n;
};

static int *const T[3] = {&g, (&g), (int *)&g};
static int *const N[1] = {a3};
static const struct s K = {{&g, (&g), (int *)&g}, 1};
static const struct e E[3] = {{&g, 1}, {(&g), 2}, {(int *)&g, 3}};
static int *const R[1][3] = {{&g, (&g), (int *)&g}};

static int files(void)
{
  is_g(T[0]);
  is_g(T[1]);
  is_g(T[2]);
  is_g(K.p[0]);
  is_g(K.p[1]);
  is_g(K.p[2]);
  is_g(E[0].p);
  is_g(E[1].p);
  is_g(E[2].p);
  is_g(R[0][0]);
  is_g(R[0][1]);
  is_g(R[0][2]);
  int *n = N[0];
  CERASTES_CHECK(n == a3);
  return n == a3 ? 0 : 1;
}

static void locals(void)
{
  static int *const L[3] = {&g, (&g), (int *)&g};
  int *const F[3] = {&g, (&g), (int *)&g};
  const struct s m = {{&g, (&g), (int *)&g}, 1};
  const struct e a[3] = {{&g, 1}, {(&g), 2}, {(int *)&g, 3}};
  int *const w[1][3] = {{&g, (&g), (int *)&g}};
  is_g(L[0]);
  is_g(F[0]);
  is_g(m.p[0]);
  is_g(a[0].p);
  is_g(w[0][0]);
  is_g(L[1]);
  is_g(F[1]);
  is_g(m.p[1]);
  is_g(a[1].p);
  is_g(w[0][1]);
  is_g(L[2]);
  is_g(F[2]);
  is_g(m.p[2]);
  is_g(a[2].p);
  is_g(w[0][2]);
}

int main(void)
{
  int r = files();
  locals();
  return r;
}
