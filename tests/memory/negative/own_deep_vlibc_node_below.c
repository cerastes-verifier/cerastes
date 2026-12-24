// expect: error permission @ L34
// expect: error permission @ L46
// mode: c23
// c-only: vlibc_malloc creates no C++ objects (record 0050 item 7)
// twin: tests/memory/own_deep_chain_in_main.c
// Pins: 0073 item 17: a node that vlibc's allocator made cannot be folded back: below the node handed over (the sentence of the nested row) and as that node itself; one `permission` at each call
// Registered in S13 from re-read 1 (R1-1) and Audit F's probe v02, whose run on f2 gave the two errors; 2 error(s): `permission` at the two marked lines
#include <vlibc/stdlib.h>
#include <cerastes.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void take(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}

void below(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  struct node *b = (struct node *)vlibc_malloc(sizeof(struct node));
  if (a == NULL || b == NULL) {
    abort();
  }
  a->next = b;
  b->next = NULL;
  a->value = 1;
  b->value = 2;
  take(a);  // <- here
  abort();
}

void handed_over(void)
{
  struct node *b = (struct node *)vlibc_malloc(sizeof(struct node));
  if (b == NULL) {
    abort();
  }
  b->next = NULL;
  b->value = 2;
  take(b);  // <- here
  abort();
}
