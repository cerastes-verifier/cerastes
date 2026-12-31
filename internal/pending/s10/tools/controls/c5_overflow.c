// bench-expect c23: error overflow ; error, witness
// bench-expect c++20: error overflow ; error, witness
// bench-witness: signed integer overflow
#include <limits.h>

int add_one(int x)
{
    return x + 1;
}

int main(void)
{
    int m = INT_MAX;
    return add_one(m) < 0;
}
