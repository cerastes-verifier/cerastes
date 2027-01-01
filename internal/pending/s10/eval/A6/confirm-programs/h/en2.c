#include <cerastes.h>
enum { A = 1 << 31 };
int main(void) { CERASTES_CHECK(A < 0);
return 0; }
