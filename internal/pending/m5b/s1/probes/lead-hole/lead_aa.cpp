#include <cerastes.h>
extern int g;
[[cerastes::requires(::g > 0)]] void aa();
[[cerastes::requires(::g > 0)]] void aa(), bb();
void caller_aa()
{
    g = 0;
    aa();
}
