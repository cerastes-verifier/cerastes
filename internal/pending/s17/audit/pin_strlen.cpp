// proposed pin: kills strlen-zero-after-mark (SIGFPE)
#include <cerastes.h>
int f(const char* const s, int* const p)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_strlen(s) > 0 && cerastes_owns(*p) && *p == 1)
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns(*p) && *p == cerastes_old(*p) && 100 / cerastes_strlen(s) <= 100)
{ (void)s; (void)p; return 0; }
int main() { char w[4] = "abc"; int x = 1; return f(w, &x); }
