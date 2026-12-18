// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23
// c-only: the C front end folds a constant-expression index of a const array; in C++ a non-constexpr const array does not fold and the read is ordinary
// twin: tests/memory/const_array_fold.c
// Pins: C only: K[1 + 1], an index that is a constant expression but not one literal, is folded by the C front end and refused by rule E (it names only a single literal constant); fail closed, no read of the cell by rule E. In C++ the same read is an ordinary memory read and verifies
// Pre-registered from record 0075 item 11 (d) (Audit C2's should-fix 5, probe j01_idx.c) (Part C2), before any run: rejected cerastes-unsupported_expression at the read
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int main(void)
{
  int a = T[1 + 1];  // <- here
  return a - a;
}
