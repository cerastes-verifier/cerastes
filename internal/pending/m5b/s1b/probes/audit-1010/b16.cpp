#include <cerastes.h>
int g;
void aa() [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]];
struct S {
  [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] [[cerastes::ensures(cerastes::owns(::g))]] friend void aa(), bb() [[cerastes::ensures(true)]];
};
void bb() [[cerastes::ensures(true)]];
void caller() [[cerastes::requires(cerastes::owns(::g))]] [[cerastes::ensures(cerastes::owns(::g))]]
{
  g = 0;
  bb();
}
