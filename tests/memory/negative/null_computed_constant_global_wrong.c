// expect: rejected cerastes-unsupported_expression @ L12
// c-only: C++ has no null pointer constant but `0` and `nullptr`
// twin: tests/memory/null_written_forms.c
// Pins: question 2018, C: a computed null pointer constant as a global's initial value
#include <stddef.h>
#include <cerastes.h>

// in C an integer constant expression of value 0 is a null pointer constant: no cast shows that one was computed
#define Z (1 - 1)


static int* G = Z;  // <- here

int main(void)
{
  CERASTES_CHECK(G == NULL);
  return G != NULL;
}
