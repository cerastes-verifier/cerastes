// expect: rejected cerastes-sequence @ L16
// expect: rejected cerastes-sequence @ L22
// expect: rejected cerastes-sequence @ L28
// expect: rejected cerastes-sequence @ L34
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (b) (Audit X should-fix 3 (b); home M8): a `bool` index or count: the header's trait admits it natively (`s[b]`, `s.first(b)`, `s.last(b)`, `s.subseq(b)`), the reader refuses it as it refuses a `bool` index of `cerastes_seq_at` ("which is not an integer")
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: four rejections `cerastes-sequence`, one per function, at its use (audit-x/p/boolix.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int bool_index(cerastes::seq<int> s, bool b)
    CERASTES_REQUIRES(s.size() == 2)
{
  return s[b];  // <- here
}

CERASTES_PURE cerastes::seq<int> bool_first(cerastes::seq<int> s, bool b)
    CERASTES_REQUIRES(s.size() == 2)
{
  return s.first(b);  // <- here
}

CERASTES_PURE cerastes::seq<int> bool_last(cerastes::seq<int> s, bool b)
    CERASTES_REQUIRES(s.size() == 2)
{
  return s.last(b);  // <- here
}

CERASTES_PURE cerastes::seq<int> bool_subseq(cerastes::seq<int> s, bool b)
    CERASTES_REQUIRES(s.size() == 2)
{
  return s.subseq(b);  // <- here
}
