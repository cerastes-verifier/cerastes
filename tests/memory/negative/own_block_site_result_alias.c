// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/own_block_site_result_list.c
// Pins: 0071 item 6 (question 1421): the result is the parameter and both are promised: one node cannot be two
// Written from Audit E's program p/b5_result_alias.c (S14 session 2), which ran on the frozen build e1 before this file's first run; the line is that of the `return`, set after the first run on e2
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct node *f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(r, h != NULL && cerastes_owns_block(h) && r != NULL && cerastes_owns_block(r))
{
  CERASTES_FOLD(cerastes_owns_block(h));
  return h;
}
