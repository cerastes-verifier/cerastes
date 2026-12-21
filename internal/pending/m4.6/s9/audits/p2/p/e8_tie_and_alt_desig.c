#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>
struct leaf { char *x; int k; };
struct mid { struct leaf *b CERASTES_OWNING; int m; };

void touch(struct mid *a, struct leaf *n, int c)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && a->b == cerastes_old(a->b) && (a->b == NULL || a->b->x == cerastes_old(a->b->x)) && (c != 0 || a->b == n));
