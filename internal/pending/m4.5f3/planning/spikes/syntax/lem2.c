#include <cerastes.h>
#include <stddef.h>
// the wrapping form: the whole lemma is the macro's argument and vanishes natively
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_LEMMA(...) [[cerastes::lemma]] inline __VA_ARGS__
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#else
#  define CERASTES_LEMMA(...)
#  define CERASTES_GHOST(...)
#endif
struct node { struct node *next; int value; };
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_DECREASES(nodes(n))
{ return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next)); }
CERASTES_PREDICATE bool nodes(struct node *n) { return n == NULL || (cerastes_owns_block(n) && nodes(n->next)); }

CERASTES_LEMMA(
void count_nonneg(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n) && nodes_count(n) >= 0)
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    count_nonneg(next);
  }
  CERASTES_FOLD(nodes(n));
}
)

int first_or_zero(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  CERASTES_GHOST(count_nonneg(n));
  int r = 0;
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    r = n->value;
  }
  CERASTES_FOLD(nodes(n));
  return r;
}
