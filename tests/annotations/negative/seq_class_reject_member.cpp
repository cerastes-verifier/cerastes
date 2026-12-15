// expect: rejected cerastes-sequence @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (home M8): a structure member of the class type is refused (P92 section 5: today's reader reads it as an empty structure)
// Pre-registered from record 0074 (Part X), before any run: one rejection `sequence` at the member (or at the first use of the structure by verified code: the line is a question-160 candidate)
#include <cerastes.h>
#include <stddef.h>

struct holder {
  cerastes::seq<int> items;  // <- here
  int n;
};

int count(const holder* h)
    CERASTES_REQUIRES(cerastes::reads(*h))
{
  return h->n;
}
