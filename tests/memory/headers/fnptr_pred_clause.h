// The holder of `fnptr_pred_clause_fn_header.c`: a predicate of a program's own header that names a function.
#include <cerastes.h>

struct holder {
  int (*cb)(int);
};

int inc(int x);

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}
