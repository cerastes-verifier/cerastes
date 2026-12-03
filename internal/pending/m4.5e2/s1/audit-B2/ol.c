// audit B2 probe ol.c: an address-taken owning LOCAL stepped through an int ** alias inside a loop (the carrier family of loop_token_exemption)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

// interior made in the body through the alias; the loop names v; then v is freed after the loop (invalid) -- wrong
int ol_wrong(void)
{
  CERASTES_OWNING int *v = (int *)malloc(sizeof(int));
  if (v == NULL) {
    return -1;
  }
  *v = 1;
  int **pp = &v;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && i == 0) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}

int ol_ok(void)
{
  CERASTES_OWNING int *v = (int *)malloc(sizeof(int));
  if (v == NULL) {
    return -1;
  }
  *v = 1;
  int **pp = &v;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      (*pp)++;
      (*pp)--;
    }
    a[i] = i;
    i += 1;
  }
  free(v);
  return 0;
}

// a plain (non-owning) local holder stepped inside a loop, then the loop ends and the function returns without free: leak
int hl_wrong(void)
{
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return -1;
  }
  *h = 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0) {
      h++;
    }
    a[i] = i;
    i += 1;
  }
  return 0;
}

// a plain local holder stepped in a loop and back, then freed: correct
int hl_ok(void)
{
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return -1;
  }
  *h = 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h++;
    h--;
    a[i] = i;
    i += 1;
  }
  free(h);
  return 0;
}

// a plain local holder overwritten with a fresh malloc each iteration (no free): leak at the back edge
int hl_fresh_wrong(void)
{
  int *h = NULL;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    h = (int *)malloc(sizeof(int));
    a[i] = i;
    i += 1;
  }
  free(h);
  return 0;
}
