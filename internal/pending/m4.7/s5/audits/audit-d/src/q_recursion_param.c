#include <cerastes.h>
#include <stddef.h>

/* another file passes `spin` itself: not seen here, verified */
int spin(int (*f)(int)) CERASTES_REQUIRES(f != NULL) { return f(1); }
int main(void) { return 0; }
