#!/usr/bin/env python3
"""Family by number of calls. usage: gen.py <outdir>; writes ref_N.c val_N.c place_N.c, N=1..10."""
import sys, os
HEAD = """#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}
"""
REF_PUSH = """
void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}
"""
VAL_PUSH = """
struct node *push(struct node *n, int v)
    CERASTES_REQUIRES(nodes(n) && nodes_count(n) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && r != NULL && nodes_count(r) == cerastes_old_value(nodes_count(n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  node->next = n;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  return node;
}
"""
def main_body(call, n):
    return "".join("  %s\n" % (call % i) for i in range(1, n + 1))
out = sys.argv[1]
for n in [int(a) for a in sys.argv[2:]] or range(1, 11):
    ref = HEAD + REF_PUSH + """
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
""" + main_body("push(&head, %d);", n) + """  nodes_dispose(head);
  return 0;
}
"""
    val = HEAD + VAL_PUSH + """
int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
""" + main_body("head = push(head, %d);", n) + """  nodes_dispose(head);
  return 0;
}
"""
    place = HEAD + REF_PUSH + """
void many(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) == 0)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
""" + main_body("push(n, %d);", n) + """}
"""
    for name, text in (("ref", ref), ("val", val), ("place", place)):
        with open(os.path.join(out, "%s_%d.c" % (name, n)), "w") as f:
            f.write(text)
