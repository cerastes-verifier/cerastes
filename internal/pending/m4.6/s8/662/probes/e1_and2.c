// probe e1: two constructive equalities on one output term: r == a && r == b states a == b (an input pair) through the result
#include <cerastes.h>
#include <stddef.h>

char *same_ptr(char *a, char *b)
    CERASTES_ENSURES(r, r == a && r == b);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = same_ptr(&x[1], &y[0]);
  if (q != 0) {
    return 1;
  }
  return 0;
}
