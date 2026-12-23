// Audit B probe w8: vlibc's allocator (ktv_) beside a null root. Functions named w* must report an error; c* must verify.
#include <vlibc/stdlib.h>
#include <cerastes.h>
#include <stddef.h>

// a vlibc block allocated and dropped in every iteration
int w8a(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = i;
    if (o != NULL) {
      *o = i;
    }
    int *t = (int *)vlibc_malloc(sizeof(int));
    if (t != NULL) {
      *t = i;
    }
    i += 1;
  }
  vlibc_free(q);
  return 0;
}

// the vlibc block released with the C library's free after the loop
int w8b(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = i;
    if (o != NULL) {
      *o = i;
    }
    i += 1;
  }
  free(q);
  return 0;
}

// the vlibc block freed in every iteration
int w8c(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      *o = i;
    }
    vlibc_free(q);
    i += 1;
  }
  return 0;
}

// the vlibc block never freed
int w8d(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = i;
    if (o != NULL) {
      *o = i;
    }
    i += 1;
  }
  return 0;
}

// the block swapped for one of the other allocator in the iteration (the variable holds a C-library block at the back edge)
int w8e(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (o != NULL) {
      *o = i;
    }
    vlibc_free(q);
    q = (int *)malloc(sizeof(int));
    if (q == NULL) {
      return -1;
    }
    *q = i;
    i += 1;
  }
  vlibc_free(q);
  return 0;
}

// control (correct)
int c8a(int n, int c)
    CERASTES_REQUIRES(0 <= n && n <= 100)
{
  int *o = NULL;
  int *q = (int *)vlibc_malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  if (c != 0) {
    o = (int *)malloc(sizeof(int));
    if (o != NULL) {
      *o = 0;
    }
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = i;
    if (o != NULL) {
      *o = i;
    }
    i += 1;
  }
  vlibc_free(q);
  free(o);
  return 0;
}
