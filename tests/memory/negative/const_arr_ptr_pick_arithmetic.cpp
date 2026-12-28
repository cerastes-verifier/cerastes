// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L31
// expect: frontend-warning expr_has_no_effect @ L14
// mode: c++20
// twin: tests/memory/const_arr_ptr_pick_written.c
// Pins: an address written by arithmetic, behind a comma or through a named pointer as an element is refused
// Pre-registered from record 0078 item 7 (Part A) and the ruling of question 2018's sibling road, before edg-backend-b's build
#include <cerastes.h>

static int g;

static int *const A[2] = {&g + 0, nullptr};  // <- here
static int *const B[2] = {(0, &g), nullptr};  // <- here

bool sum()
{
  int *p = A[0];
  return p == &g;
}

bool comma()
{
  int *p = B[0];
  return p == &g;
}

bool named()
{
  constexpr int *Q = &g;
  static int *const C[2] = {Q, nullptr};  // <- here
  int *p = C[0];
  return p == &g;
}

int main()
{
  return 0;
}
