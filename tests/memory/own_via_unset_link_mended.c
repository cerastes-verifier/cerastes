// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 18, the two mends of the listed limit (question 1210): a chain read behind a flag, then another list opened and closed by hand, with the link set to a null pointer when the node is made, or with the read in an `if` of its own
// Registered in S13 from Audit U (U-2) and question 1210, before any run of this program; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int read_behind_flag(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  int v = have && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(m);
  }
  free(n);
  return v;
}

int read_in_its_own_if(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
  int v = 0;
  if (have) {
    v = n->next->value > 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    free(m);
  }
  free(n);
  return v;
}
