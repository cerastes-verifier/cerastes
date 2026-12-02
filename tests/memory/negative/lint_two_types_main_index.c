// expect: error out-of-bounds @ L32
// mode: c23, c++20
// twin: tests/memory/lint_two_types_main.c
// Pins: 0064 item 17 (Part W): lint_two_types_main.c with the write at the variable index e == 2 aimed at the array of the other type (the one edit: gr[e] in the positive, where gr has three elements; gq[e] here, where gq has two): the write reaches no element, out-of-bounds at the subscript, and nothing else is reported on the path (the shape of negative/array_struct_access_index_high.c, a write through v[i].x)
// Pre-registered from record 0064 item 17 (Part W), before any run: the one error, by the precedent of array_struct_access_index_high.c; if the run shows more rows on this line (the element's bound row and the cell's, as negative/array_rows_struct_elem_index_one_wrong.c's three), the rows are registered from that run, the program unchanged
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct R {
  int n;
  int a[3];
};

static struct Q gq[2] = {{1, {2, 3}}, {4, {5, 6}}};
static struct R gr[3];

int main(void)
{
  CERASTES_CHECK(gq[0].a[1] == 3 && gq[1].n == 4);
  CERASTES_CHECK(gr[0].a[2] == 0 && gr[2].n == 0);
  gq[1].a[0] = 50;
  gr[1].a[2] = 7;
  int i = 1;
  int j = 2;
  gr[i].a[j] = gr[1].a[2] + 1;
  CERASTES_CHECK(gq[1].a[0] == 50 && gq[0].a[0] == 2 && gr[1].a[2] == 8 && gr[0].a[2] == 0);
  int e = 2;
  gq[e].n = gq[0].n - 1;  // <- here
  return gr[2].n;
}
