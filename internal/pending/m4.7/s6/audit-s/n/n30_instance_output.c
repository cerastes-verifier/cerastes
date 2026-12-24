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

struct node *make(void)
    CERASTES_ENSURES(r, nodes(r));

struct node *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct node s;
    return &s;
}

struct node *use(void)
    CERASTES_ENSURES(r, nodes(r))
{
    struct node *l = make();
    struct node *q = where();
    q->value = 3;
    if (l != NULL)
    {
        CERASTES_UNFOLD(nodes(l));
        l->value = 5;
        CERASTES_CHECK(q->value == 3);
        CERASTES_FOLD(nodes(l));
    }
    return l;
}
