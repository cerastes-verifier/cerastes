#include <netinet/in.h>
#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef htonl
  return 1;
#else
  return 0;
#endif
}
int main(void) { return f(); }
