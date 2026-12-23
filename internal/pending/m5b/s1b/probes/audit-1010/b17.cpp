#include <cerastes.h>
int g;
struct S {
  [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] static void aa(), bb() [[cerastes::ensures(true)]];
};
void caller() [[cerastes::requires(cerastes::owns(::g))]] [[cerastes::ensures(cerastes::owns(::g))]]
{
  g = 0;
  S::bb();
}
