#include <cerastes.h>
typedef int T __attribute__((btf_type_tag("x")));
int main(void) { unsigned long n = sizeof(T); CERASTES_CHECK(n == 4); return 0; }
