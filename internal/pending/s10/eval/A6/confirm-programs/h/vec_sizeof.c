#include <cerastes.h>
typedef int v4 __attribute__((vector_size(16)));
int main(void) { int a[17] = {0}; return a[sizeof(v4)]; }
