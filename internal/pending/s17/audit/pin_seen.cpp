// proposed pin: kills dtor-keeps-mark: an atom called from ordinary code after a marked clause
#include <cerastes.h>
int main()
{
    int x = 0;
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2);
    bool owned = cerastes::owns(x);
    return owned ? 0 : 1;
}
