#include <cerastes.h>
typedef int T __attribute__((warn_if_not_aligned(8)));
int main(void) { unsigned long n = sizeof(T); CERASTES_CHECK(n == 4); return 0; }
