// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L47
// mode: c++20
// twin: tests/memory/const_arr_ptr_null_written.c
// Pins: other computed nulls as elements are refused: arithmetic, a conditional, a comparison of two addresses in a `constexpr` array and a read of another array's element
// Pre-registered from record 0078 item 7 (Part A) and the ruling on question 2018, before edg-backend-b's build
#include <cerastes.h>

static int g;
static int h;

static int *const A[2] = {(int *)(1 - 1), &g};  // <- here
static int *const B[2] = {sizeof(int) == 4 ? nullptr : &g, &g};  // <- here
static constexpr int *C[2] = {(&g + 1 == &h) ? &g : nullptr, &g};  // <- here
static constexpr int *Z[1] = {nullptr};
static int *const G[2] = {Z[0], &g};  // <- here

bool a()
{
  int *p = A[0];
  return p == nullptr;
}

bool b()
{
  int *p = B[0];
  return p == nullptr;
}

bool z()
{
  const int *p = G[0];
  return p == nullptr;
}

bool c()
{
  const int *p = C[0];
  return p == nullptr;
}

bool frozen()
{
  int *const F[2] = {(int *)(1 - 1), &g};  // <- here
  int *p = F[0];
  return p == nullptr;
}

int main()
{
  return 0;
}
