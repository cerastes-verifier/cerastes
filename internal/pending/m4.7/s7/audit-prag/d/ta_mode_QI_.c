#include <cerastes.h>
typedef int T __attribute__((mode(QI)));
int main(void) { unsigned long n = sizeof(T); CERASTES_CHECK(n == 4); return 0; }
