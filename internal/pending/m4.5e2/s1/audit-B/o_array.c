// audit B probe: owning members inside an array of structures, and arrays of owning pointers
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

int a1_elem_member_step(void)
{
  struct buf arr[2];
  arr[0].n = 0;
  arr[1].n = 0;
  arr[1].q = NULL;
  arr[0].q = (int *)malloc(sizeof(int));
  if (arr[0].q == NULL) {
    return -1;
  }
  arr[0].q++;
  arr[0].q--;
  free(arr[0].q);
  return 0;
}

int a2_elem_member_leak_preexisting(void)
{
  struct buf arr[2];
  arr[0].n = 0;
  arr[1].n = 0;
  arr[1].q = NULL;
  arr[0].q = (int *)malloc(sizeof(int));
  return 0;
}

int a3_owning_array(void)
{
  CERASTES_OWNING int *ps[2];
  ps[0] = (int *)malloc(sizeof(int));
  ps[1] = NULL;
  if (ps[0] == NULL) {
    return -1;
  }
  ps[0]++;
  return 0;
}

void a4_param_elem_member(struct buf *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0].q != NULL)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].q++;
}
