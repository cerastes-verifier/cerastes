// expect: verified
// expect: native-ok
// c-only: `(void *)0` converts to `int *` in C only
// Pins: question 2018: `(void *)0` is a written null. Twin: negative/null_written_forms_void_wrong.c
#include <stddef.h>
#include <cerastes.h>

static int* G = (void*)0;

int automatic(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = (void*)0;
  return p == (void*)0 ? 1 : 2;
}

int main(void)
{
  CERASTES_CHECK(G == (void*)0);
  return G != (void*)0;
}
