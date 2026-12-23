#include <cerastes.h>
extern int g;
[[cerastes::requires(::g > 0)]] void bb();
void caller_bb()
{
    g = 0;
    bb();
}
