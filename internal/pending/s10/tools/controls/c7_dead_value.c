// bench-expect c23: error lifetime ; error, runs clean
// bench-expect c++20: error lifetime ; error, runs clean
// bench-witness: none
// A use of a freed pointer's value that is no access: undefined, reported by the tool, seen by no sanitizer.
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL)
    {
        return 0;
    }
    int *q = p;
    free(p);
    return p == q;
}
