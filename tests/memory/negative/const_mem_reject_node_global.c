// expect: rejected cerastes-unsupported_declaration @ L14
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_list_node.c
// Pins: a static object of such a node type
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  const int val;
};

static struct node g = {NULL, 1};  // <- here

int f(void)
{
  return g.val;
}
