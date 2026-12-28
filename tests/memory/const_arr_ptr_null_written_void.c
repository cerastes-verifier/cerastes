// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ does not convert `(void *)0` to `int *`
// Pins: record 0078 item 7: `(void *)0` is a written null in every place of a `const` array of pointers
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
  int *p[2];
  int n;
};

struct e {
  int *p;
  int n;
};

static int *const T[2] = {(void *)0, &g};
static const struct s K = {{(void *)0, &g}, 1};
static const struct e E[2] = {{(void *)0, 1}, {&g, 2}};
static int *const R[1][2] = {{(void *)0, &g}};

static void all(void)
{
  static int *const L[2] = {(void *)0, &g};
  int *const F[2] = {(void *)0, &g};
  null_(T[0]);
  null_(K.p[0]);
  null_(E[0].p);
  null_(R[0][0]);
  null_(L[0]);
  null_(F[0]);
}

int main(void)
{
  all();
  return 0;
}
