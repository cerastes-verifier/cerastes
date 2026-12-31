// bench-expect c23: error permission ; error, witness
// bench-expect c++20: error permission ; error, witness
// bench-witness: heap-use-after-free
// bench-note: doc/modules/ROOT/pages/error-messages.adoc:1006: "a read through it is then `permission`, any other use `lifetime`" (c7).
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    *p = 1;
    free(p);
    return *p;
}
