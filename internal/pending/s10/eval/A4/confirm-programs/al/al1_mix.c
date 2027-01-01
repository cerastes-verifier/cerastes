#include <vlibc/stdlib.h>
#include <cerastes.h>

int plat_ok(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  free(p);
  return 0;
}
int vlibc_ok(void)
{
  int *p = (int *)vlibc_malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  vlibc_free(p);
  return 0;
}
int free_vlibc_bad(void)
{
  int *p = (int *)vlibc_malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  free(p);
  return 0;
}
int vlibc_free_plat_bad(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  vlibc_free(p);
  return 0;
}
int calloc_mix_bad(void)
{
  int *p = (int *)vlibc_calloc(1, sizeof(int));
  if (p == NULL) {
    return 1;
  }
  free(p);
  return 0;
}
int pick_bad(int c)
{
  int *p = c > 0 ? (int *)vlibc_malloc(sizeof(int)) : (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  free(p);
  return 0;
}
// through a function that owns "a block"
void take(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}
void vtake_bad(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  vlibc_free(p);
}
int hand_bad(void)
{
  int *p = (int *)vlibc_malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  *p = 1;
  take(p);
  return 0;
}
int *make_bad(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *p = (int *)vlibc_malloc(sizeof(int));
  if (p != NULL) {
    *p = 3;
  }
  return p;
}
int main(void)
{
  return 0;
}
