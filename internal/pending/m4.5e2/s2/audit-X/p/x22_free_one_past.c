#include <cerastes.h>
#include <stdlib.h>
struct P {
  int x;
  int y;
};
void f(void)
{
  struct P *h = malloc(sizeof(struct P));
  if (h == NULL) {
    return;
  }
  free(h + 1);
}
