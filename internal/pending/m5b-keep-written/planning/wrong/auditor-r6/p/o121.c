#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int* p = NULL; bool b = false; bool c = true; char z = 0; return p == NULL && !b && c && !z;
}
int main(void) { return f(1); }
