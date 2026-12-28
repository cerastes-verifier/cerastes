#include <cerastes.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int e = ENOENT; switch (n) { case EINVAL: return 1; case ENOMEM: return 2; } return EXIT_FAILURE;
}
int main(void) { return f(1); }
