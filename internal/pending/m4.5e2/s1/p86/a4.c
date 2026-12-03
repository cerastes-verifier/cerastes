#include <stdbool.h>
int odd2(bool b, int *p, int x)
{
  b += p;      /* q1 bool += pointer */
  b -= p;      /* q2 */
  x += p;      /* q3 int += pointer */
  return b;
}
int main(void) { return 0; }
