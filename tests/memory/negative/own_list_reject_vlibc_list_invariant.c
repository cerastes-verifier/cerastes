// expect: rejected cerastes-unsupported_annotation @ L23
// mode: c23
// c-only: cerastes_owns_vlibc_block is a vlibc atom the C++ front end rejects, so the C++ run would be refused earlier for another reason (record 0071 item 5; the M7 rule)
// twin: tests/memory/own_list_loop_dispose_upto.c
// Pins: 0071 item 5 ('exactly this spelling', Audit C SF1, re-read SF-A; invariant 3): `n == NULL || cerastes_owns_vlibc_block(n)` over a list node in a loop invariant is NOT the list instance (a vlibc token cannot satisfy the platform list predicate, and the plain `cerastes_owns_block` is the one spelling): refused, `unsupported_annotation` at the invariant clause (`list_site_pointer` checks `vlibc_block`, encode.cpp, and `convert_list_loop_sites` refuses the site); the measure is the written integer `k - i` (as in own_list_loop_dispose_upto.c) so that `missing_decreases` adds no line and no list measure is read
// Pre-registered: Audit C SF1 and the re-read's SF-A (probe s2.c L13), before any run; one rejection: `unsupported_annotation` at the invariant clause (C only; the plain-spelling twin is own_list_loop_dispose_upto.c, which has the same loop with `cerastes_owns_block`); FIRST-RUN CORRECTION (question 160): the first draft wrote the plain LIST measure `n == NULL || cerastes_owns_block(n)`, which the run refused at its own line (`a list measure ... over a pointer that no invariant of this loop holds the list instance of`), so the measure is the integer one
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void list_dispose_vlibc(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= k && k <= 10)
{
  int i = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_vlibc_block(n)) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (n != NULL && i < k) {
    struct node *next = n->next;
    free(n);
    n = next;
    i++;
  }
}
