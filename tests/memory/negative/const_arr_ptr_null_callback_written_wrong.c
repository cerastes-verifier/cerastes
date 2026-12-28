// expect: error precondition @ L33
// expect: error precondition @ L38
// expect: error precondition @ L45
// expect: error precondition @ L51
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr_null_callback_written.c
// Pins: a `const` cell that holds a function's address is not null, in each place where a written null is
// Pre-registered from record 0078 item 7 (Part A), before edg-backend-b's build
#include <cerastes.h>
#include <stddef.h>

static int same(int x)
{
  return x;
}

struct ops {
  int (*f)(int);
  int n;
};

static int (*const F[1][4])(int) = {{NULL, 0, nullptr, same}};
static const struct ops O[4] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {same, 4}};

static void nullf(int (*f)(int))
    CERASTES_REQUIRES(f == NULL)
{
  (void)f;
}

static void claim_f(void)
{
  nullf(F[0][3]);  // <- here
}

static void claim_o(void)
{
  nullf(O[3].f);  // <- here
}

static void claim_l(int i)
    CERASTES_REQUIRES(i == 3)
{
  int (*const L[1][4])(int) = {{NULL, 0, nullptr, same}};
  nullf(L[0][i]);  // <- here
}

static void claim_p(void)
{
  const struct ops P[4] = {{NULL, 1}, {0, 2}, {nullptr, 3}, {same, 4}};
  nullf(P[3].f);  // <- here
}

int main(void)
{
  claim_f();
  claim_o();
  claim_l(3);
  claim_p();
  return 0;
}
