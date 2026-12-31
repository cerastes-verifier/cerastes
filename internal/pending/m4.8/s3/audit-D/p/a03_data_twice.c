#include <cerastes.h>
struct T { int n; int data[4]; };
int get(const struct T *p)
    CERASTES_REQUIRES(cerastes_reads(p->data) && p->data[1] == 5)
    CERASTES_ENSURES(r, cerastes_reads(p->data) && p->data[1] == 5 && r == 5)
{
  return p->data[1];
}
