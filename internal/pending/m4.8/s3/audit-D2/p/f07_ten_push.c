#include <cerastes.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
CERASTES_PREDICATE(nodes, (struct node *n), n == NULL || (cerastes_owns_block(n) && nodes(n->next)))
