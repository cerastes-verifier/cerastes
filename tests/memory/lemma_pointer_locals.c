// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (c) (a pointer local's initializer is a pointer variable, a pointer-typed member read or the null constant): one lemma with all three accepted forms, `same = n` (a pointer parameter), `next = n->next` (a member read under the unfolded instance) and `none = NULL`, each local read in a `check` and none assigned again
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: verifies in both modes (twins: lemma_pointer_locals_wrong_check.c). UNSURE: (a) a pointer-typed member read as a local's initializer inside the `if` branch where the instance is unfolded and `n != NULL` (the permission to `n->next` is held there); (b) `same == n` and `none == NULL` are known from the initializers; (c) `fold(nodes(n))` after the `if` with the unfolded tail instance (as `nodes_count_is_length` folds after its recursive call, here with no call: the tail instance was unfolded and not consumed). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_LEMMA(void pointer_locals(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  struct node *same = n;
  struct node *none = NULL;
  CERASTES_UNFOLD(nodes(n));
  if (same != NULL) {
    struct node *next = n->next;
    if (next != none) {
      CERASTES_CHECK(next == n->next && none == NULL && same == n);
    }
  }
  CERASTES_FOLD(nodes(n));
})

void use_locals([[maybe_unused]] struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(pointer_locals(n));
}
