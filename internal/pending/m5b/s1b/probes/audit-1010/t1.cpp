#include <cerastes.h>
int g;
template<class T> struct S {
  [[cerastes::requires(cerastes::owns(::g) && ::g > 0)]] static void aa(), bb() [[cerastes::ensures(true)]];
};
void caller() [[cerastes::requires(cerastes::owns(::g))]] [[cerastes::ensures(cerastes::owns(::g))]]
{
  g = 0;
  S<int>::bb();
}
