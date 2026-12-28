// expect: rejected cerastes-predicate @ L10
// twin: tests/memory/null_written_forms.c
// Pins: question 2018: a predicate's guard against a null that the library's `sizeof` computes (accepted on `main`)
#include <string>
#include <cerastes.h>

struct node { node* next; };

CERASTES_PREDICATE bool nodes(node* n);
CERASTES_PREDICATE bool nodes(node* n)  // <- here
{
  return n == (node*)(sizeof(std::string) - 24) || (cerastes_owns_block(n) && nodes(n->next));
}

void touch(node* n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  (void)n;
}
