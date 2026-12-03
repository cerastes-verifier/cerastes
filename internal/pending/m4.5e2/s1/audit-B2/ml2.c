// audit B2 probe ml2.c: an owning member reached through a pointer parameter (p->q), contents initialized; the loop NAMES p->q (shape b) or carries a written invariant (shape d)
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (a) interior before a loop that never reaches p->q
void ma_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    i += 1;
  }
}

void ma_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    i += 1;
  }
  (*pp)--;
}

// (b) interior before a loop that names p->q
void mb_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL) {
      a[i] = i;
    }
    i += 1;
  }
}

void mb_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  (*pp)++;
  (*pp)--;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL) {
      a[i] = i;
    }
    i += 1;
  }
}

// (b) interior made in the body (the loop names p->q), alive at the back edge
void mb2_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL && i == 0) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
}

void mb2_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL) {
      (*pp)++;
      (*pp)--;
    }
    a[i] = i;
    i += 1;
  }
}

// (b) interior made in the body, then break
void mbrk_b_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    if (p->q != NULL && i == 1) {
      (*pp)++;
      break;
    }
    i += 1;
  }
}

// (d) a written invariant on p->q; interior made in the body
void md_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (p->q == NULL || cerastes_owns_block(p->q)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0 && p->q != NULL) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
}

// (b) fresh malloc through the alias each iteration, the loop names p->q, no free
void mfresh_b_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = (int *)malloc(sizeof(int));
    if (p->q != NULL) {
      *p->q = 1;
    }
    a[i] = i;
    i += 1;
  }
}

void mfresh_b_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(p->q);
    p->q = NULL;
    *pp = (int *)malloc(sizeof(int));
    if (p->q != NULL) {
      *p->q = 1;
    }
    a[i] = i;
    i += 1;
  }
}

// (b) interior before the loop, fresh malloc through the alias each iteration (the loop names p->q)
void mfresh_b_interior_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  (*pp)++;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *pp = (int *)malloc(sizeof(int));
    if (p->q != NULL) {
      *p->q = 1;
    }
    a[i] = i;
    i += 1;
  }
}

// (b) by name: the loop steps p->q by name each iteration then back (correct), as the control for the alias forms
void mname_ok(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (p->q != NULL) {
      a[i] = *p->q;
    }
    i += 1;
  }
}
