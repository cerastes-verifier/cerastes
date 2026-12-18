// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a function with no body whose contract names K is refused (a trusted contract would read cells it holds nothing of)
// Pre-registered from record 0075 item 11 (b), item 9 (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
// Corrected after its first run (question 160): the first run (edg-backend-c4) refused nothing: peek was never called, and a bodyless declaration's contract is read only at a call; main now calls peek(1), the clause stays at the same line
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int peek(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && K[i] > 0);  // <- here

int main(void)
{
  int v = peek(1);
  return v - v + K[0] - 1;
}
