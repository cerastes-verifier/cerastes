#include <cerastes.h>
#include <stddef.h>

typedef struct {
  int x;
} slot_t;

inline slot_t slot;

struct holder {
  int (*cb)(slot_t *);
};

inline int tag(slot_t *)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);

void arm(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && h->cb == tag);
