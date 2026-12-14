// expect: error check @ L33
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_pointer_locals.c
// Pins: 0074 item 16 (c): a false claim about a pointer local initialized from the null constant fails at that `check` inside the lemma (one error)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one error, category `check` at the marked line (the null local is claimed to be non-null). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
      CERASTES_CHECK(next == n->next && none != NULL && same == n);  // <- here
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
