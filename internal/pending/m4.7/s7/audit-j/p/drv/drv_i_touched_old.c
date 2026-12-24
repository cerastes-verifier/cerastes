#define main main_
#include "../i/i_touched_old.c"
#undef main
int main(void) {
  struct bn *h = NULL;
  for (int i = 0; i < 4; ++i) { struct bn *n = malloc(sizeof *n); if (!n) return 9; n->next = h; n->bag = NULL; h = n; }
  z(h, 3);
  while (h) { struct bn *n = h->next; free(h); h = n; }
  return 0;
}
