// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 1 and "Not built" (home M8; record 0071 item 1's marked owning member, now for a node of a MUTUAL cycle): a `ref_to_uninit` owning member whose pointee `A` lies on a mutual owning cycle (`A` owns `B`, `B` owns `A`), declared BEFORE the cycle's structures and covered by no `requires` or `ensures` site (the program holds the structure only through a local): refused at the marked member, `unsupported_annotation`, naming M8; the two earlier marked-order pins (own_nodes_reject_marked_*) have a site, this one has none
// Pre-registered from re-read C (build/m4.5f5/s3/auditor-report-5.md, note 2; the auditor's probe rr-c/edge/e20_mutual_uncovered.c, c4 refuses at the member), before any run in the suite; one rejection at the member
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct A;
struct B;

struct stack {
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct A *head;  // <- here
};

struct A {
  struct stack *owner;
  CERASTES_OWNING struct B *b;
  int value;
};

struct B {
  CERASTES_OWNING struct A *a;
  int w;
};

void w0(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  struct A *n = (struct A *)malloc(sizeof(struct A));
  if (n == NULL) {
    abort();
  }
  n->owner = s;
  n->b = NULL;
  n->value = 0;
  s->head = n;
  free(s->head);
  free(s);
}
