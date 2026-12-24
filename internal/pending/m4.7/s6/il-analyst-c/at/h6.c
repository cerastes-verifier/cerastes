#include <cerastes.h>
#include <stddef.h>
int *f(void) { static int s_g; return &__extension__ _Generic(0, default: (s_g)); }
