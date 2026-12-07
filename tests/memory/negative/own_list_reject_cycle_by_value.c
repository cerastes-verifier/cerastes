// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 1 (home M4.5f5; the orchestrator's answer 4): `struct a` holds `struct b` by value and `struct b` owns a `struct a`: a cycle through a by-value member, refused at the owning field `x` of `struct b`, the field the reader reaches first (briefing answer 4 withdrawn by the orchestrator)
// Pre-registered from record 0071 item 1 and the Part A briefing's answer 4, before any run; one rejection: `unsupported_annotation` at the by-value member `inner`, naming M4.5f5 First-run correction (question 160, the orchestrator's decision, answer 4 withdrawn): the build reports the owning field `x` (L11), the first field the reader walks; record 0071 item 1 says "at the field that closes it".
#include <cerastes.h>

struct a;

struct b {
  CERASTES_OWNING struct a *x;  // <- here
  int k;
};

struct a {
  struct b inner;
  int v;
};

int ident(int a)
{
  return a;
}
