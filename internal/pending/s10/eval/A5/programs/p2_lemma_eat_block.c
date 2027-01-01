#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_LEMMA(void eat(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
})

int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  CERASTES_GHOST(eat(p));
  return 0;
}
