// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, 'Where' (question 1738): in a function with no written fold or unfold of a node no step has a condition, so a later use that opens
// nothing itself finds the node open: a loop invariant and a call's contract that read it, and a comparison of the link with another pointer
// Written after Audit U from its probes; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

int head_value(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->head != NULL && cerastes_reads(*s->head))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*s->head))
{
  return s->head->value;
}

int loop_reads(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_INVARIANT(cerastes_reads(n->next) && n->next != NULL && cerastes_reads(n->next->value))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i = i + 1;
  }
  return v;
}

int call_reads(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  if (s->head == NULL) {
    return 0;
  }
  int v = have && s->head->value > 0;
  v = head_value(s);
  return v;
}

int compare(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  v = n->next == n;
  return v;
}

int compare_same_statement(struct node *n, struct node *m, int a)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (n->next == NULL) {
    return 0;
  }
  m->value = 1;
  int v = (a && n->next->value > 0) || n->next == m;
  return v;
}

int compare_found(struct node *n, struct node *m, int a)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  if (n->next == NULL) {
    return 0;
  }
  m->value = 1;
  if (a && n->next->value > 0) {
    a = 2;
  }
  if (n->next != m) {
    a = 3;
  }
  return a;
}
