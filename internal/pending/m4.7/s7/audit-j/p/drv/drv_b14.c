#define main main_
#include "../b/b14_ok.c"
#undef main
int main(void) {
  struct st *s = malloc(sizeof *s); if (!s) return 9; s->head = mk3(); s->size = 3;
  s->head->next->value = 1; int r = e(s); on_free(s->head); free(s); return r;
}
