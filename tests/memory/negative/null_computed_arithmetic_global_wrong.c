// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/null_written_forms.c
// Pins: question 2018: the same as initial values of globals
#include <cerastes.h>

// every compiler's value is null: refused all the same, for the front end's value of an expression is not the program's word
#define M ((int*)(1 - 1))

struct S { int* p; int n; };

static int* G = M;  // <- here
static int* G_size = (int*)(sizeof(int) - 4);  // <- here

int main(void)
{
  CERASTES_CHECK(G == 0);
  CERASTES_CHECK(G_size == 0);
  return G != 0 || G_size != 0;
}
