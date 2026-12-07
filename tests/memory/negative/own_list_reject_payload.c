// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 1 (home M4.5f5): a list node's one owning member is the link: an owned payload beside it makes the structure no list node, so the link closes a cycle that is refused at its field
// Pre-registered from record 0071 item 1, before any run; one rejection at the link `next` (not at `data`: the payload closes no cycle); UNSURE: the line (the plan says "a second owning member of S, a payload included")
#include <cerastes.h>

struct node {
  CERASTES_OWNING struct node *next;  // <- here
  CERASTES_OWNING int *data;
  int value;
};

int ident(int a)
{
  return a;
}
