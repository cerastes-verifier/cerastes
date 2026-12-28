#include <cerastes.h>
#include <stdlib.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int* p = calloc(3, sizeof *p); if (!p) return 0; free(p); return EXIT_SUCCESS;
}
int main(void) { return f(1); }
