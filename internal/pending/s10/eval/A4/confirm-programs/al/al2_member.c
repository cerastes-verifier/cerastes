#include <vlibc/stdlib.h>
#include <cerastes.h>

struct buf {
  CERASTES_OWNING int *data;
  int n;
};
void dispose(struct buf *b)
    CERASTES_REQUIRES(cerastes_owns_block(b))
{
  free(b->data);
  free(b);
}
int member_bad(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return 1;
  }
  b->n = 1;
  b->data = (int *)vlibc_malloc(sizeof(int));
  if (b->data != NULL) {
    *b->data = 1;
  }
  dispose(b);
  return 0;
}
int member_ok(void)
{
  struct buf *b = (struct buf *)malloc(sizeof(struct buf));
  if (b == NULL) {
    return 1;
  }
  b->n = 1;
  b->data = (int *)malloc(sizeof(int));
  if (b->data != NULL) {
    *b->data = 1;
  }
  dispose(b);
  return 0;
}
CERASTES_PREDICATE bool cell(int *p)
{
  return cerastes_owns_block(p);
}
void drop(int *p)
    CERASTES_REQUIRES(cell(p))
{
  CERASTES_UNFOLD(cell(p));
  free(p);
}
int fold_bad(void)
{
  int *p = (int *)vlibc_malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  *p = 1;
  CERASTES_FOLD(cell(p));
  drop(p);
  return 0;
}
int fold_ok(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  *p = 1;
  CERASTES_FOLD(cell(p));
  drop(p);
  return 0;
}
int main(void)
{
  return 0;
}
