/* P86 (g): heap size arguments */
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
void *malloc(size_t);
void *calloc(size_t, size_t);
void *realloc(void *, size_t);
void *aligned_alloc(size_t, size_t);
void free(void *);
void free_sized(void *, size_t);
void free_aligned_sized(void *, size_t, size_t);
#ifdef __cplusplus
}
#endif
struct P { int x; int y; };
void f(int n, size_t sn, long ln, unsigned un, int *old)
{
  int *p;
  p = (int *)malloc(n * sizeof(int));           /* g1 int count times sizeof */
  p = (int *)malloc(sizeof(int) * n);           /* g2 transposed */
  p = (int *)malloc((size_t)n * sizeof *p);     /* g3 */
  p = (int *)malloc(sn * sizeof(int));          /* g4 size_t count */
  p = (int *)malloc(ln * sizeof(int));          /* g5 long count */
  p = (int *)malloc(un * sizeof(int));          /* g6 unsigned count */
  p = (int *)malloc(2 * sizeof(int));           /* g7 constant times sizeof */
  p = (int *)malloc(8);                         /* g8 bare constant */
  p = (int *)malloc(sizeof(int));               /* g9 one object */
  p = (int *)malloc(n);                         /* g10 bare variable */
  p = (int *)malloc(n * 4);                     /* g11 constant element size */
  p = (int *)malloc((n + 1) * sizeof(int));     /* g12 count expression */
  p = (int *)malloc(-1 * sizeof(int));          /* g13 negative constant count */
  p = (int *)calloc(n, sizeof(int));            /* g14 */
  p = (int *)calloc(sizeof(int), n);            /* g15 transposed */
  p = (int *)calloc(n, sizeof *p);              /* g16 */
  p = (int *)calloc(3, sizeof(int));            /* g17 constant count */
  p = (int *)calloc(1, sizeof(int));            /* g18 */
  p = (int *)calloc(sn, sizeof(int));           /* g19 size_t count */
  p = (int *)realloc(old, n * sizeof(int));     /* g20 */
  p = (int *)realloc(old, sizeof(int));         /* g21 */
  p = (int *)realloc(0, n * sizeof(int));       /* g22 null first argument */
  p = (int *)aligned_alloc(16, n * sizeof(int));/* g23 */
  p = (int *)aligned_alloc(_Alignof(int), 4 * sizeof(int)); /* g24 */
  struct P *q = (struct P *)malloc(n * sizeof(struct P)); /* g25 structure */
  q = (struct P *)calloc(n, sizeof(struct P));  /* g26 */
  free_sized(p, n * sizeof(int));               /* g27 */
  free_aligned_sized(p, 16, n * sizeof(int));   /* g28 */
  free_sized(p, sizeof(int));                   /* g29 */
  free(p + 1);                                  /* g30 */
  free(q);
}
int main(void) { return 0; }
