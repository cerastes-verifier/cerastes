#include <cerastes.h>
#include <stdlib.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
void f(void)
{
  struct P *h = malloc(sizeof(struct P));
  if (h == NULL) {
    return;
  }
  sink(h);
  h->x = 1;
  sink(h);
  free(h);
}
void k(void)
{
  struct P *h = calloc(1, sizeof(struct P));
  sink(h);
  free(h);
}
