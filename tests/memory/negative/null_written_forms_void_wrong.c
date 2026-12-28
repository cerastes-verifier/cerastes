// expect: error postcondition @ L12
// c-only: `(void *)0` converts to `int *` in C only
// twin: tests/memory/null_written_forms_void.c
// Pins: question 2018: `(void *)0` IS null
#include <stddef.h>
#include <cerastes.h>

int automatic(void)
    CERASTES_ENSURES(r, r == 2)
{
  int* p = (void*)0;
  return p == (void*)0 ? 1 : 2;  // <- here
}
