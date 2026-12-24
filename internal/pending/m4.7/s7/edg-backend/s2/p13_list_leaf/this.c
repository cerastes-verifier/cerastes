#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node
{
    int v;
    CERASTES_OWNING struct node *next;
};
struct list
{
    CERASTES_OWNING struct node *head;
};
void grow(struct list *l)
    CERASTES_REQUIRES(cerastes_owns(*l))
    CERASTES_ENSURES(cerastes_owns(*l));
struct node *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct node s;
    return &s;
}
