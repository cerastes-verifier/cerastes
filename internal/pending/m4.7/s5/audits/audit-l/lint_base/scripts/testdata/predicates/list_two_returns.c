// Source of list_two_returns.vpr(+.map) in this directory, as the lint fixture of ListPredicateTests (record 0071 item 14).
// Produced by: cd <a directory with this file> && build/cerastes verify list_two_returns.c --std=c++20 --keep-vpr   (the worktree build of M4.5f4 session 2 Part B, 2026-12-08 00:41Z); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void push_if(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  if (value == 0) {
    return;
  }
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}
