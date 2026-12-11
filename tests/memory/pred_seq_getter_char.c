// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 4 and 8: a getter of `cerastes_seq(unsigned char)` over a list of `unsigned char` values: the getter's implied `ensures sq_in(result, 0, 255)` is proved from the predicate's cell facts (the value cells hold an `unsigned char`) and the `_of` elements need no row (each is already an `unsigned char`); `main`'s checks read both elements with their `_at` rows
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twin: negative/pred_seq_getter_char_narrowing.c) ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
#include <cerastes.h>
#include <stdlib.h>

struct cnode {
  struct cnode *next;
  unsigned char value;
};

CERASTES_PREDICATE bool cnodes(struct cnode *n);

CERASTES_PURE cerastes_seq(unsigned char) cvals(struct cnode *n)
    CERASTES_REQUIRES(cnodes(n))
    CERASTES_DECREASES(cnodes(n))
{
  return cerastes_unfolding(cnodes(n), n == NULL ? cerastes_seq_empty(unsigned char) : cerastes_seq_concat(cerastes_seq_of(unsigned char, n->value), cvals(n->next)));
}

CERASTES_PREDICATE bool cnodes(struct cnode *n)
{
  return n == NULL || (cerastes_owns_block(n) && cnodes(n->next));
}

struct cnode *cnodes_nil(void)
    CERASTES_ENSURES(r, cnodes(r) && r == NULL)
{
  CERASTES_FOLD(cnodes(NULL));
  return NULL;
}

struct cnode *cnodes_cons(struct cnode *rest, unsigned char value)
    CERASTES_REQUIRES(cnodes(rest))
    CERASTES_ENSURES(r, cnodes(r) && r != NULL && cvals(r) == cerastes_seq_concat(cerastes_seq_of(unsigned char, value), cerastes_old_value(cvals(rest))))
{
  struct cnode *n = (struct cnode *)malloc(sizeof(struct cnode));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(cnodes(n));
  return n;
}

void cnodes_dispose(struct cnode *n)
    CERASTES_REQUIRES(cnodes(n))
{
  CERASTES_INVARIANT(cnodes(n))
  CERASTES_DECREASES(cerastes_seq_len(cvals(n)))
  while (n != NULL) {
    CERASTES_UNFOLD(cnodes(n));
    struct cnode *next = n->next;
    free(n);
    n = next;
  }
  CERASTES_UNFOLD(cnodes(n));
}

void check_content_1(struct cnode *c)
    CERASTES_REQUIRES(cnodes(c) && cerastes_seq_len(cvals(c)) == 2 && cerastes_seq_at(cvals(c), 0) == 250 && cerastes_seq_at(cvals(c), 1) == 7)
    CERASTES_ENSURES(cnodes(c) && cvals(c) == cerastes_old_value(cvals(c)))
{
  (void)c;
}

int main(void)
{
  struct cnode *a = cnodes_nil();
  struct cnode *b = cnodes_cons(a, 7);
  struct cnode *c = cnodes_cons(b, 250);
  check_content_1(c);
  cnodes_dispose(c);
  return 0;
}
