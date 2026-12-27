// expect: error precondition @ L41
// expect: error precondition @ L46
// expect: error precondition @ L51
// expect: error precondition @ L56
// expect: error precondition @ L62
// expect: error precondition @ L68
// expect: error precondition @ L74
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: a `const` cell that holds one object's address is not another object's, in each place
// Pre-registered from record 0078 item 7 (Part A), before edg-backend-b's build
#include <cerastes.h>
#include <stddef.h>

static int g;
static int h;

static void is_h(int *p)
    CERASTES_REQUIRES(p == &h)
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
static const struct s K = {{&g, (&g), (int *)&g}, 1};
static const struct e E[3] = {{&g, 1}, {(&g), 2}, {(int *)&g, 3}};
static int *const R[1][3] = {{&g, (&g), (int *)&g}};

static void claim_t(void)
{
  is_h(T[1]);  // <- here
}

static void claim_k(void)
{
  is_h(K.p[2]);  // <- here
}

static void claim_e(void)
{
  is_h(E[1].p);  // <- here
}

static void claim_r(void)
{
  is_h(R[0][2]);  // <- here
}

static void claim_l(void)
{
  static int *const L[3] = {&g, (&g), (int *)&g};
  is_h(L[1]);  // <- here
}

static void claim_f(void)
{
  int *const F[3] = {&g, (&g), (int *)&g};
  is_h(F[2]);  // <- here
}

static void claim_m(void)
{
  const struct s m = {{&g, (&g), (int *)&g}, 1};
  is_h(m.p[0]);  // <- here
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
  return h;
}
