// expect: rejected cerastes-verifier_header_name @ L10
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: record 0083 item 10 (5), Names: `cerastes_seq_tag_`, a type that <cerastes.h> declares and nothing of the unit needs, named inside a namespace that then declares its own: a name of F's by its prefix.  Native binary (clang++-21, g++-16 and g++): `N::arm()` returns 2; the claim is 1.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>

namespace N
{
typedef struct cerastes_seq_tag_* P;
struct cerastes_seq_tag_
{
  int a;
};
long pk(cerastes_seq_tag_* p);
int pk(bool b);
int pick(long) [[cerastes::ensures(r, r == 2)]]
{
  return 2;
}
int pick(int) [[cerastes::ensures(r, r == 1)]]
{
  return 1;
}
int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  decltype(pk(P())) q = 0;
  return pick(q);
}
}

int main()
{
  return N::arm();
}
