#include <cerastes.h>
extern int cnt;
int cnt = 0;
void bump(void) CERASTES_ENSURES(1 == 1) { cnt = 5; }
extern "C" void _Z4bumpv(void) CERASTES_ENSURES(cnt == 0);
int main() { _Z4bumpv(); CERASTES_CHECK(cnt == 0); return cnt == 0 ? 0 : 1; }
