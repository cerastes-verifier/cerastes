// expect: verified
// expect: native-ok
// c-only: C++ refuses a list node with a `const` member (negative/fnptr_node_reject_const.cpp)
// Pins: C: a list node with a `const` callback member lives in the heap, where the member is at `write` (0076 item 9, 0078 item 10)
// Pre-registered: question 1545 lists this outcome for C
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  int (*const cb)(int);
};

int use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (r == 0 || r == 1))
{
  return n != NULL && n->cb == NULL;
}
