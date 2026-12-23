// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_node_list.c
// Pins: record 0076 item 9 (D5) and 'Not built': a `K **` member on a list node stays refused
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

struct node {
  CERASTES_OWNING struct node *next;  // <- here
  fn_t **cb;
};

int use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return 0;
}
