#include <cerastes.h>
#include <stddef.h>

struct node
{
    struct node *next;
    int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
    return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

typedef struct node *maker_t(void)
    CERASTES_ENSURES(r, nodes(r));

struct node *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct node s;
    return &s;
}

struct node *use(maker_t *m)
    CERASTES_REQUIRES(m != NULL)
    CERASTES_ENSURES(r, nodes(r))
{
    struct node *q = where();
    q->value = 3;
    return m();
}
