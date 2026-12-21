// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): e5_weak_twin.c: the same program with two distinct objects: nothing follows from the weak `r == 1 || a != b`, so `r == 1` is not proved
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `same_object` (the model knows only a != b)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int w(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || a != b);

int same_object(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return w(&x[0], &y[0]);  // <- here
}
