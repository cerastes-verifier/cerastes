// audit B probe: an owning local stepped in main, never freed
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

int main(void)
{
  CERASTES_OWNING int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  int *keep = p;
  p++;
  (void)keep;
  return 0;
}
