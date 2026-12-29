#include <cerastes.h>
#include <stddef.h>
struct node { struct node* next; int v; };
#define LIST_FOREACH(it, head) for (struct node* it = (head); it != NULL; it = it->next)
#define LIST_HEAD_INIT { NULL, 0 }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct node n = LIST_HEAD_INIT;
    return n.v == 0;
}
