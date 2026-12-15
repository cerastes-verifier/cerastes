// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the `c_seq()` route, the macros' typeof copy): `s.c_seq()` as the sequence operand of each of the four C operations `cerastes_seq_at`, `cerastes_seq_take`, `cerastes_seq_drop` and `cerastes_seq_concat` (the member call a macro puts into its `typeof` copy is excused by item 2's positional rule), the result converted back to the class on the return; each equals the class's own member (`s[i]`, `first`, `subseq`, `+`)
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_c_seq_at_past_end.cpp, seq_class_c_seq_take_past_len.cpp, seq_class_c_seq_drop_past_len.cpp, seq_class_c_seq_concat_wrong.cpp). UNSURE: whether the reader accepts the mixed form; if it refuses it, each of the five files fails with `spec_call_in_code` at its macro line (a finding for the orchestrator, not a correction)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int via_at(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i < s.size())
    CERASTES_ENSURES(r, r == s[i])
{
  return cerastes_seq_at(s.c_seq(), i);
}

CERASTES_PURE cerastes::seq<int> via_take(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
    CERASTES_ENSURES(r, r == s.first(n))
{
  return cerastes_seq_take(s.c_seq(), n);
}

CERASTES_PURE cerastes::seq<int> via_drop(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
    CERASTES_ENSURES(r, r == s.subseq(n))
{
  return cerastes_seq_drop(s.c_seq(), n);
}

CERASTES_PURE cerastes::seq<int> via_concat(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_ENSURES(r, r == a + b)
{
  return cerastes_seq_concat(a.c_seq(), b.c_seq());
}
