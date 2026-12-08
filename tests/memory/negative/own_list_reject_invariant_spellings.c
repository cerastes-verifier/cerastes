// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L46
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 item 5 ('in exactly this spelling', P88 (c)): near-spellings in a loop invariant are not the list instance and reach the block-site refusal (home M8): `n != NULL && cerastes_owns_block(n)`, `NULL == n || cerastes_owns_block(n)` (the null constant on the right of `==` only), and the spelling under another `||` (not a top-level conjunct)
// Pre-registered from record 0071 item 5, before any run; three rejections: `unsupported_annotation` at each invariant clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void spelling_and(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(n != NULL && cerastes_owns_block(n) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

void spelling_swapped(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((NULL == n || cerastes_owns_block(n)) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

void spelling_under_or(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT(((n == NULL || cerastes_owns_block(n)) || k < 0) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
