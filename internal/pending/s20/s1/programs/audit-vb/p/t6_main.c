#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct P { int x; int y; };
struct B { bool f; bool g; int *q; int *r; };
struct P ga[3];
struct B gb[3];
int gi;
static void fill(struct B *b) CERASTES_REQUIRES(cerastes_owns(b->g)) CERASTES_ENSURES(cerastes_owns(b->g)) { b->g = true; }
int main(void)
{
  ga[1].y = 3;
  gb[2].f = true;
  gb[1].q = &gi;
  gi = 8;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i].x = i;
    gb[i].g = false;
    gb[i].r = &gi;
    struct B z = {false, false, 0, 0};
    fill(&z);
    i = i + 1;
  }
  CERASTES_CHECK(gb[2].f);
  CERASTES_CHECK(ga[1].y == 3);
  CERASTES_CHECK(*gb[1].q == 8);
  return ga[1].y - 3;
}
