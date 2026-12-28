#include "h.h"
struct P ga[2];
int main(void)
{ CERASTES_CHECK(ga[1].x == 0);
  CERASTES_CHECK(cerastes_forall(x_zero, ga, 2));
  return 0; }
