// expect: error precondition @ L40
// expect: error precondition @ L45
// expect: error precondition @ L50
// expect: error precondition @ L55
// expect: error precondition @ L61
// expect: error precondition @ L67
// mode: c23
// c-only: C++ does not convert `(void *)0` to `int *`
// twin: tests/memory/const_arr_ptr_null_written_void.c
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

static void claim_t(void)
{
  null_(T[1]);  // <- here
}

static void claim_k(void)
{
  null_(K.p[1]);  // <- here
}

static void claim_e(void)
{
  null_(E[1].p);  // <- here
}

static void claim_r(void)
{
  null_(R[0][1]);  // <- here
}

static void claim_l(void)
{
  static int *const L[2] = {(void *)0, &g};
  null_(L[1]);  // <- here
}

static void claim_f(void)
{
  int *const F[2] = {(void *)0, &g};
  null_(F[1]);  // <- here
}

int main(void)
{
  claim_t();
  claim_k();
  claim_e();
  claim_r();
  claim_l();
  claim_f();
  return 0;
}
