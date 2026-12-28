// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L42
// expect: rejected cerastes-unsupported_expression @ L54
// c-only: C++ has no null pointer constant but `0` and `nullptr`
// twin: tests/memory/null_written_forms.c
// Pins: question 2018, C: a computed null pointer constant without a cast: an initialization, an assignment, a comparison, a return, an argument
#include <stddef.h>
#include <cerastes.h>

// in C an integer constant expression of value 0 is a null pointer constant: no cast shows that one was computed
#define Z (1 - 1)

static int g;

int initialized(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = Z;  // <- here
  return p == NULL ? 1 : 2;
}

int assigned(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = &g;
  p = Z;  // <- here
  return p == NULL ? 1 : 2;
}

int compared(int* p)
    CERASTES_REQUIRES(p == NULL)
    CERASTES_ENSURES(r, r == 1)
{
  return p == Z ? 1 : 2;  // <- here
}

int* returned(void)
    CERASTES_ENSURES(r, r == NULL)
{
  return Z;  // <- here
}

static int is_null(int* p)
    CERASTES_ENSURES(r, r == (p == NULL ? 1 : 2))
{
  return p == NULL ? 1 : 2;
}

int an_argument(void)
    CERASTES_ENSURES(r, r == 1)
{
  return is_null(Z);  // <- here
}
