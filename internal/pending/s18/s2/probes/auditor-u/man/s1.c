#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
int leak_free(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  if (n->next == NULL) {
    free(n);
    return 0;
  }
  int v = have && n->next->value > 0;
  free(n);
  return v;
}
int leak_all(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  int v = have && n->next != NULL && n->next->value > 0;
  return v;
}
int leak_overwrite(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = have && n->next != NULL && n->next->value > 0;
  n->next = NULL;
  return v;
}
int no_progress(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = have && n->next != NULL && n->next->value > 0;
  if (v) {
    v = no_progress(n, have);
  }
  return v;
}
int freed_twice(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  if (m == NULL) {
    free(n);
    return 0;
  }
  int v = have && n->next->value > 0;
  nodes_dispose(m);
  v = have && n->next->value > 0;
  free(n);
  return v;
}
int handed_twice(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{
  struct node *m = n->next;
  int v = have && m != NULL && n->next->value > 0;
  nodes_dispose(m);
  nodes_dispose(n);
  return v;
}
int cycle(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL || n->next->next != NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  n->next->next = n;
  return v;
}
int wrong_polarity(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES(have == 0 || n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->value = 1;
  if (have) {
    m->next = NULL;
  }
  int v = have ? 0 : m->next->value > 0;
  free(m);
  return v;
}
int loop_no_progress(struct node *n, int have)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    v = have && n->next != NULL && n->next->value > 0;
    if (v) {
      continue;
    }
    struct node *next = n->next;
    free(n);
    n = next;
  }
  return v;
}
int jump(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  if (n->next == NULL) {
    return 0;
  }
  v = have && n->next->value > 0;
  if (have) {
    goto out;
  }
  free(n->next);
out:
  return v;
}
