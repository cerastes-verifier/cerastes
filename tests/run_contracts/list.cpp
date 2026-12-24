// expect: verified
// expect: native-ok
// run-contracts: ok
// A recursive predicate and its getter: under the opt-in the predicate walks the list, node by node.
#include <cerastes.h>
#include <stdlib.h>

struct node {
    node* next;
    int value;
};

CERASTES_PREDICATE bool nodes(node* n);

CERASTES_PURE int nodes_count(node* n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 3)
    CERASTES_DECREASES(nodes(n))
{
    return cerastes_unfolding(nodes(n), n == nullptr ? 0 : 1 + nodes_count(n->next));
}

// a list of at most three nodes: the predicate walks it
CERASTES_PREDICATE bool nodes(node* n)
{
    return n == nullptr || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < 3);
}

node* push(node* const n, const int value)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < 3)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
    node* m = static_cast<node*>(malloc(sizeof(node)));
    if (m == nullptr) {
        abort();
    }
    m->next = n;
    m->value = value;
    CERASTES_FOLD(nodes(m));
    return m;
}

void drop(node* n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
    CERASTES_UNFOLD(nodes(n));
    if (n != nullptr) {
        node* next = n->next;
        free(n);
        drop(next);
    }
}

int main()
{
    CERASTES_FOLD(nodes(nullptr));
    node* a = push(nullptr, 1);
    node* b = push(a, 2);
    node* c = push(b, 3);
    drop(c);
    return 0;
}
