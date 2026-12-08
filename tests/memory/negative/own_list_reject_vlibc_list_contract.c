// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L28
// mode: c23
// c-only: cerastes_owns_vlibc_block is a vlibc atom the C++ front end rejects, so the C++ run would be refused earlier for another reason (record 0071 item 5; the M7 rule)
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 5 ('exactly this spelling', Audit C SF1, re-read SF-A; invariant 3): `n == NULL || cerastes_owns_vlibc_block(n)` over a list node in a `requires` and in an `ensures` is NOT the list instance (Part A's `list_site_pointer` accepted it before the fix; a vlibc token cannot satisfy the platform list predicate): refused, `unsupported_annotation` at each clause
// Pre-registered: Audit C SF1 and the re-read's SF-A (probe s4.c L22, L23 and s2.c L23), before any run; two rejections: `unsupported_annotation` at the `requires` clause and at the `ensures` clause (C only; the plain-spelling twin is own_list_borrow.c's `list_borrow`)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void list_in_vlibc(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_vlibc_block(n))  // <- here
{
  (void)n;
}

void list_out_vlibc(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_vlibc_block(n))  // <- here
{
  (void)n;
}
