// expect: rejected cerastes-unsupported_declaration @ L16
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_list_node.c
// Pins: a local of a node type with an `owning` member and a `const` member (C: the heap is its only home)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  const int val;
};

int f(void)
{
  struct node n = {NULL, 1};  // <- here
  return n.val;
}
