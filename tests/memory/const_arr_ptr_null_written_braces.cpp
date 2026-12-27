// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0078 item 7: a written null spelled `{}`, `P()` or read from a `constexpr` pointer that was so written (with `NULL`, `0`, `nullptr` and an element left out; GCC's C mode warns of braces around a scalar) is null in every place of a `const` array of pointers: static, static local, frozen local, array member, element leaf and row
// Pre-registered from record 0078 item 7 (Part A), before edg-backend-b's build
#include <cerastes.h>
#include <stddef.h>

static int g;

static void null_(int *p)
    CERASTES_REQUIRES(p == NULL)
{
  (void)p;
}

struct s {
  int *p[6];
  int n;
};

struct e {
  int *p;
  int n;
};

static int *const T[6] = {NULL, 0, nullptr, {}, &g};
static const struct s K = {{NULL, 0, nullptr, {}, &g}, 1};
static const struct e E[7] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {{}, 4}, {}, {&g, 6}};
static int *const R[2][3] = {{NULL, 0, nullptr}, {{}, &g}};

static void files(void)
{
  null_(T[0]);
  null_(T[1]);
  null_(T[2]);
  null_(T[3]);
  null_(T[5]);
  null_(K.p[0]);
  null_(K.p[1]);
  null_(K.p[2]);
  null_(K.p[3]);
  null_(K.p[5]);
  null_(E[0].p);
  null_(E[1].p);
  null_(E[2].p);
  null_(E[3].p);
  null_(E[4].p);
  null_(E[6].p);
  null_(R[0][0]);
  null_(R[0][1]);
  null_(R[0][2]);
  null_(R[1][0]);
  null_(R[1][2]);
}

static void locals(void)
{
  static int *const L[6] = {NULL, 0, nullptr, {}, &g};
  int *const F[6] = {NULL, 0, nullptr, {}, &g};
  null_(L[0]);
  null_(L[1]);
  null_(L[2]);
  null_(L[3]);
  null_(L[5]);
  null_(F[0]);
  null_(F[1]);
  null_(F[2]);
  null_(F[3]);
  null_(F[5]);
}

static void named(void)
{
  using ip = int *;
  constexpr int *NUL = nullptr;
  static int *const D[2] = {NUL, ip()};
  int *const C[2] = {NUL, ip()};
  null_(D[0]);
  null_(D[1]);
  null_(C[0]);
  null_(C[1]);
}

static void frozen_aggregates(void)
{
  const struct s m = {{NULL, 0, nullptr, {}, &g}, 1};
  const struct e a[3] = {{NULL, 1}, {nullptr, 2}, {}};
  int *const w[2][2] = {{NULL, &g}, {0}};
  null_(m.p[0]);
  null_(m.p[1]);
  null_(m.p[2]);
  null_(m.p[3]);
  null_(m.p[5]);
  null_(a[0].p);
  null_(a[1].p);
  null_(a[2].p);
  null_(w[0][0]);
  null_(w[1][0]);
  null_(w[1][1]);
}

int main(void)
{
  files();
  locals();
  frozen_aggregates();
  named();
  return 0;
}
