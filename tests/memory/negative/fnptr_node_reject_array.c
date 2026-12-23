// expect: rejected cerastes-unsupported_annotation @ L13
// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_node_list.c
// Pins: record 0076 item 9 and 'Not built' (Part R): a list node with an array of callbacks stays refused
// Pre-registered from record 0076 item 9 (and its D2, D5) before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;  // <- here
  int (*cb[2])(int);  // <- also
};

int use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return 0;
}
