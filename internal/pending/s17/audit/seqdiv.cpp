#include <cerastes.h>
int main()
{
    int x = 1;
    CERASTES_CHECK(100 / cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 50);
    return x - 1;
}
