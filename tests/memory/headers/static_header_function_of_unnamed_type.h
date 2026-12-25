#include <cerastes.h>
#include <stddef.h>

namespace {
struct T { int x; };
}
typedef int tag_fn(T *p);

int tag(T *p)
{
  return 0;
}

struct holder {
  tag_fn *cb;
};

void set(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(h->cb))
    CERASTES_ENSURES(cerastes_owns(h->cb) && h->cb == tag);  // <- here
