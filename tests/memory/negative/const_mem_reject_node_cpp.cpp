// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c++20
// twin: tests/memory/const_mem_list_node.c
// Pins: C++: the node type itself, at the `const` member, since it could have no object there
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  const int val;  // <- here
};

int ident(int a)
{
  return a;
}
