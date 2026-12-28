#include <cerastes.h>
#include <stdint.h>
static const int64_t t[2] = {INT64_C(5), INT64_MAX};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  switch (n) { case INT64_C(3): return 1; } return (int)t[0];
}
int main(void) { return f(1); }
