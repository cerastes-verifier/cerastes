// expect: error precondition @ L19
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_req.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the call passes two adjacent distinct objects: the caller cannot prove the same-object ordering (probe ord/req_le_adj.c on the baseline)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: precondition at the call
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int need(char *a, char *b)
    CERASTES_REQUIRES(a <= b)
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return need(&x[1], &y[0]);  // <- here
}
