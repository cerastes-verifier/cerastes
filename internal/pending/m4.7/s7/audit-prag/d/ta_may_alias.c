#include <cerastes.h>
typedef int T __attribute__((may_alias));
int main(void) { unsigned long n = sizeof(T); CERASTES_CHECK(n == 4); return 0; }
