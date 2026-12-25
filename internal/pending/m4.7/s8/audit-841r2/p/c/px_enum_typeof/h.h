#include <cerastes.h>
#include <stddef.h>
typedef enum : int { } *P;
typedef __typeof__(*P()) S;
inline S slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot == S(1));
