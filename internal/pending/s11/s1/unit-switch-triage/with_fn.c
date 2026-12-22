// expect: error invalid-free @ L31
// expect: error invalid-free @ L31
// expect: error invalid-free @ L31
// expect: error lifetime @ L33
// expect: error uninitialized @ L41
// mode: c23, c++20
// twin: tests/memory/owning_field_loop_global_pointer.c
// Pins: 0056 item 6 (S3: the replace test of an owning global; a false alarm pinned, the program is correct): a loop that frees gp->data in its first iteration and frees and replaces the owning struct buf * global gp by a store to gp by name (`gp = malloc(...)`): a closure of gp->data carried across the replacement would be unsound, so none is carried and the free of gp->data is reported (invalid-free), as for an owning local (owning_field_loop_owner_replaced_no_invariant.c)
// Pre-registered from record 0056 item 6 (no closure carried across a replacement of the owner) and audit round 1 S3; the expect lines are the outcome of the L-1 build, which has no closure for gp at all and which Part L-2 must not change for these programs: the invalid-free x3 at free(gp->data) is the designed content
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

CERASTES_OWNING static struct buf *gp = NULL;

int main(void)
{
  gp = (struct buf *)calloc(1, sizeof(struct buf));
  if (gp == NULL) {
    return 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (gp != NULL && i == 0) {
      free(gp->data);
    }
    if (gp != NULL) {
      free(gp);
    }
    gp = (struct buf *)malloc(sizeof(struct buf));
    if (gp != NULL) {
      gp->n = i;
    }
    i = i + 1;
  }
  if (gp != NULL) {
    free(gp);
  }
  return 0;
}
// S11 Part U: appended by unit_switch.py
#include <stddef.h>
#include <stdlib.h>

int cerastes_s11_unit_switch(int cerastes_s11_n)
{
  if (cerastes_s11_n < 1 || cerastes_s11_n > 100) {
    return 0;
  }
  signed char *cerastes_s11_a0 = (signed char *)malloc(cerastes_s11_n * sizeof(signed char));
  if (cerastes_s11_a0 == NULL) {
    return 0;
  }
  free(cerastes_s11_a0);
  unsigned char *cerastes_s11_a1 = (unsigned char *)malloc(cerastes_s11_n * sizeof(unsigned char));
  if (cerastes_s11_a1 == NULL) {
    return 0;
  }
  free(cerastes_s11_a1);
  short *cerastes_s11_a2 = (short *)malloc(cerastes_s11_n * sizeof(short));
  if (cerastes_s11_a2 == NULL) {
    return 0;
  }
  free(cerastes_s11_a2);
  unsigned short *cerastes_s11_a3 = (unsigned short *)malloc(cerastes_s11_n * sizeof(unsigned short));
  if (cerastes_s11_a3 == NULL) {
    return 0;
  }
  free(cerastes_s11_a3);
  int *cerastes_s11_a4 = (int *)malloc(cerastes_s11_n * sizeof(int));
  if (cerastes_s11_a4 == NULL) {
    return 0;
  }
  free(cerastes_s11_a4);
  unsigned int *cerastes_s11_a5 = (unsigned int *)malloc(cerastes_s11_n * sizeof(unsigned int));
  if (cerastes_s11_a5 == NULL) {
    return 0;
  }
  free(cerastes_s11_a5);
  long long *cerastes_s11_a6 = (long long *)malloc(cerastes_s11_n * sizeof(long long));
  if (cerastes_s11_a6 == NULL) {
    return 0;
  }
  free(cerastes_s11_a6);
  unsigned long long *cerastes_s11_a7 = (unsigned long long *)malloc(cerastes_s11_n * sizeof(unsigned long long));
  if (cerastes_s11_a7 == NULL) {
    return 0;
  }
  free(cerastes_s11_a7);
  char *cerastes_s11_c0 = (char *)malloc(cerastes_s11_n);
  if (cerastes_s11_c0 == NULL) {
    return 0;
  }
  free(cerastes_s11_c0);
  signed char *cerastes_s11_c1 = (signed char *)malloc(cerastes_s11_n);
  if (cerastes_s11_c1 == NULL) {
    return 0;
  }
  free(cerastes_s11_c1);
  unsigned char *cerastes_s11_c2 = (unsigned char *)malloc(cerastes_s11_n);
  if (cerastes_s11_c2 == NULL) {
    return 0;
  }
  free(cerastes_s11_c2);
  return 0;
}
