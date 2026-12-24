// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_deep_loop_return.c
// Pins: the second node is handed to `list_release` before the `return` inside the loop: the nested fold below `n` cannot take its block at that return
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void list_release(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int second_matches(struct node *n, int key, int rounds)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (n != NULL) {
      struct node *m = n->next;
      if (m != NULL) {
        if (m->value == key) {
          list_release(m);
          return 1;  // <- here
        }
      }
    }
    i++;
  }
  return 0;
}
