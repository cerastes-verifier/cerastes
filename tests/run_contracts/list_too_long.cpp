// expect: error fold @ L57
// twin: tests/run_contracts/list.cpp
// run-contracts: 1 stops pre @ L31
// run-contracts: 2 stops pre @ L31
// Mutation: four nodes. The verifier rejects the fold of the fourth; at run time the predicate walks the list and finds it too long.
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

void walk(node* const n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
}

int main()
{
    node* a = static_cast<node*>(malloc(sizeof(node)));
    node* b = static_cast<node*>(malloc(sizeof(node)));
    node* c = static_cast<node*>(malloc(sizeof(node)));
    node* d = static_cast<node*>(malloc(sizeof(node)));
    if (a == nullptr || b == nullptr || c == nullptr || d == nullptr) {
        abort();
    }
    a->value = 0;
    b->value = 0;
    c->value = 0;
    d->value = 0;
    a->next = nullptr;
    b->next = a;
    c->next = b;
    d->next = c;
    CERASTES_FOLD(nodes(nullptr));
    CERASTES_FOLD(nodes(a));
    CERASTES_FOLD(nodes(b));
    CERASTES_FOLD(nodes(c));
    CERASTES_FOLD(nodes(d));
    walk(d);
    return 0;
}
