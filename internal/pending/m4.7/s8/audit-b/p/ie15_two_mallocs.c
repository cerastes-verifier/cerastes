#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void where(void)
{
  int* g = (int*)malloc(sizeof(int));
  int* h = (int*)malloc(sizeof(int));
  if (g != NULL)
  {
    give(g);
  }
  free(g);
  free(h);
}
