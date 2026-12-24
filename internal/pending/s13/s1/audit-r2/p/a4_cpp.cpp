#include "common.h"
namespace ns { struct cell { CERASTES_OWNING cell *next; int value; }; struct chain { CERASTES_OWNING cell *first; int n; }; }
inline int rd(ns::chain *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->first != nullptr) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ (void)(s->first->value + 0); (void)(s->first->value + 0); { auto *q = s->first->next; if (q != nullptr) { q->value = 2; } } (s->first->value) = 4; return s->first->value; }
int rd2(ns::chain *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->first != nullptr) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ (void)(s->first->value + 0); s->first->value = 3; s->first->value += s->first->value - 3; ++s->first->value; return s->first->value++; }
