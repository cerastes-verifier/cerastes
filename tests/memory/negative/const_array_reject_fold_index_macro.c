// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23
// c-only: the C front end folds a constant-expression index of a const array; in C++ a non-constexpr const array does not fold and the read is ordinary
// twin: tests/memory/const_array_fold.c
// Pins: C only: T[N - 1] with a macro N (the common spelling of a last-element read): a constant expression, not one literal, refused by rule E like T[1 + 1]
// Pre-registered from record 0075 item 11 (d) (Audit C2's should-fix 5, probe j0*_idx.c) (Part C2), before any run: rejected cerastes-unsupported_expression at the read
#include <cerastes.h>
#include <stddef.h>
#define N 4
static const int T[4] = {3, 1, 4, 1};

int main(void)
{
  int a = T[N - 1];  // <- here
  return a - a;
}
