#include <cerastes.h>
int g;
void aa() [[cerastes::requires(::g > 0)]];
[[cerastes::requires(::g > 0)]] void aa(), bb() [[cerastes::ensures(true)]];
void caller_bb()
{
    g = 0;
    bb();
}
