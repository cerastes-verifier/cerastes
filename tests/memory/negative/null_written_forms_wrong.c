// expect: error postcondition @ L19
// expect: error postcondition @ L26
// expect: error postcondition @ L32
// expect: error check @ L37
// mode: c23, c++20
// twin: tests/memory/null_written_forms.c
// Pins: question 2018: the accepted written nulls ARE null: each claim below says otherwise
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };

static int* G_zero = 0;

int automatic(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* a = nullptr;
  return a == 0 ? 1 : 2;  // <- here
}

int member(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct S s = {NULL, 1};
  return s.p == 0 ? 1 : 2;  // <- here
}

int* nothing(void)
    CERASTES_ENSURES(r, r != NULL)
{
  return 0;  // <- here
}

int main(void)
{
  CERASTES_CHECK(G_zero != 0);  // <- here
  return G_zero != 0;
}
