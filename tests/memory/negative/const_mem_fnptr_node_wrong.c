// expect: error postcondition @ L18
// c-only: C++ refuses a list node with a `const` member (negative/fnptr_node_reject_const.cpp)
// twin: tests/memory/const_mem_fnptr_node.c
// Pins: the member is read: its comparison with null can give 1
// Pre-registered from record 0078 item 10
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  int (*const cb)(int);
};

int use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && r == 0)
{
  return n != NULL && n->cb == NULL;  // <- here
}
