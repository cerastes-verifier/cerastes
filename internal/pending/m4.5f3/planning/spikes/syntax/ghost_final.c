#include <cerastes.h>
#include <stddef.h>
#ifdef CERASTES_ATTRIBUTES_
#  define CERASTES_GHOST(...) [[cerastes::ghost(__VA_ARGS__)]]
#  define CERASTES_LEMMA(...) [[cerastes::ghost(__VA_ARGS__)]];
#else
#  define CERASTES_GHOST(...)
#  define CERASTES_LEMMA(...)
#endif
struct node { struct node *next; int value; };

/* file scope: the macro carries the attribute's semicolon; nothing is left natively */
CERASTES_LEMMA(
void noop_lemma(struct node *n)
    CERASTES_REQUIRES(n != NULL)
{
  CERASTES_CHECK(n != NULL);
}
)

/* variant with a user-written semicolon after the macro at file scope */

int first(struct node *n)
{
  CERASTES_GHOST(int seen = 0);
  CERASTES_GHOST(seen = seen + 1);
  if (n != NULL) {
    CERASTES_GHOST(noop_lemma(n));
  }
  return n != NULL ? n->value : 0;
}
