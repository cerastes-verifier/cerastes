// expect: error precondition @ L42
// expect: error precondition @ L47
// expect: error precondition @ L52
// expect: error precondition @ L57
// expect: error precondition @ L63
// expect: error precondition @ L69
// expect: error precondition @ L75
// expect: error precondition @ L81
// expect: error precondition @ L87
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: a `const` array element that holds an object's address is not null, in each place where a written null is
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

static int *const T[6] = {NULL, 0, nullptr, (int *)0, &g};
static const struct s K = {{NULL, 0, nullptr, (int *)0, &g}, 1};
static const struct e E[7] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {0, 4}, {}, {&g, 6}};
static int *const R[2][3] = {{NULL, 0, nullptr}, {(int *)0, &g}};

static void claim_t(void)
{
  null_(T[4]);  // <- here
}

static void claim_k(void)
{
  null_(K.p[4]);  // <- here
}

static void claim_e(void)
{
  null_(E[5].p);  // <- here
}

static void claim_r(void)
{
  null_(R[1][1]);  // <- here
}

static void claim_l(void)
{
  static int *const L[6] = {NULL, 0, nullptr, (int *)0, &g};
  null_(L[4]);  // <- here
}

static void claim_f(void)
{
  int *const F[6] = {NULL, 0, nullptr, (int *)0, &g};
  null_(F[4]);  // <- here
}

static void claim_m(void)
{
  const struct s m = {{NULL, 0, nullptr, (int *)0, &g}, 1};
  null_(m.p[4]);  // <- here
}

static void claim_a(void)
{
  const struct e a[2] = {{&g, 1}, {}};
  null_(a[0].p);  // <- here
}

static void claim_w(void)
{
  int *const w[2][2] = {{NULL, &g}, {0}};
  null_(w[0][1]);  // <- here
}

int main(void)
{
  claim_t();
  claim_k();
  claim_e();
  claim_r();
  claim_l();
  claim_f();
  claim_m();
  claim_a();
  claim_w();
  return 0;
}
