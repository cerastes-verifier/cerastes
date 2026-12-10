// expect: rejected cerastes-sequence @ L10
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 1 and the plan's section 1 ("Not built", home M8): a structure member of sequence type is refused (a sequence stands only where item 3 lists)
// Pre-registered from record 0074 (Part A), before any run: one rejection `sequence` at the member (or at the first use of the structure by verified code: the line is a question-160 candidate)
#include <cerastes.h>
#include <stddef.h>

struct holder {
  cerastes_seq(int) items;  // <- here
  int n;
};

int count(const struct holder *h)
    CERASTES_REQUIRES(cerastes_reads(*h))
{
  return h->n;
}
