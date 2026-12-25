// expect: error permission @ L37
// mode: c23, c++20
// twin: tests/memory/own_walk_two_lists.c
// Pins: 0077 item 7: the second list's last node is freed after both walks: its give-back fails
// Pre-registered from record 0077 (S14), before any run on a build with kept walks; item 7: the rows stand at the statement the give-back stands behind (a loop: its closing brace)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_copy_last(struct node *a, struct node *b)
    CERASTES_REQUIRES(a != NULL && b != NULL && (a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  struct node *p = a;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) && p != NULL)
  for (;;) {
    struct node *next = p->next;
    if (next == NULL) {
      break;
    }
    p = next;
  }
  struct node *q = b;
  CERASTES_INVARIANT((q == NULL || cerastes_owns_block(q)) && q != NULL)
  for (;;) {
    struct node *next = q->next;
    if (next == NULL) {
      break;
    }
    q = next;
  }
  p->value = q->value;
  free(q);  // <- here
}
