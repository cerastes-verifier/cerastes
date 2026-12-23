#include <cerastes.h>
int g;
extern "C" {
void aa() [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]];
[[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]] void aa(), bb() [[cerastes::ensures(true)]];
}
void caller() [[cerastes::requires(cerastes::owns(::g))]] [[cerastes::ensures(cerastes::owns(::g))]]
{
  g = 0;
  bb();
}
