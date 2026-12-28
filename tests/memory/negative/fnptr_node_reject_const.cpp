// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c++20
// twin: tests/memory/fnptr_node_list.c
// Pins: record 0076 item 9 (S15): a `const` callback member on a list node stays refused in C++, where the member is a `const` object on the heap too (record 0078 item 10; C: tests/memory/const_mem_fnptr_node.c)
// Pre-registered from record 0076 item 9 (and its D2, D5) before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;  // <- here
  int (*const cb)(int);  // <- also
};

int use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return 0;
}
