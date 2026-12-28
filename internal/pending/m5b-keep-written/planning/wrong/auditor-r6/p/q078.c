#include <cerastes.h>
#include <pthread.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER; (void)&m; return 0;
}
int main(void) { return f(1); }
