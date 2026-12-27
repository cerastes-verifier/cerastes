#include <cerastes.h>
#include <stddef.h>

struct hcell {
  int lo;
  int hi;
};

static const struct hcell htab_m[2] = {{1, 2}, {3, 4}};
static const int hmat[2][2] = {{1, 2}, {3, 4}};
static const bool hbool[2] = {true, false};

int member(void)
    CERASTES_ENSURES(r, r == htab_m[1].hi);  // <- here

int cell(void)
    CERASTES_ENSURES(r, r == hmat[1][0]);  // <- here

int flag(void)
    CERASTES_ENSURES(r, r == (int)hbool[1]);  // <- here
