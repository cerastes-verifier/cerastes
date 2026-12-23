// expect: verified
// expect: native-ok
// mode: c23, c++20
// A button keeps a callback and the counter that it works on.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

typedef void click_fn(int *clicks)
    CERASTES_REQUIRES(cerastes_owns(*clicks) && 0 <= *clicks && *clicks < 1000)
    CERASTES_ENSURES(cerastes_owns(*clicks) && 0 <= *clicks && *clicks <= 1000);

struct button {
  click_fn *on_click; // null while nobody listens
  int clicks;
};

void button_listen(struct button *b, click_fn *f)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->on_click == f && b->clicks == cerastes_old(b->clicks))
{
  b->on_click = f;
}

void button_press(struct button *b)
    CERASTES_REQUIRES(cerastes_owns(*b) && 0 <= b->clicks && b->clicks <= 1000)
    CERASTES_ENSURES(cerastes_owns(*b) && b->on_click == cerastes_old(b->on_click))
    CERASTES_ENSURES(0 <= b->clicks && b->clicks <= 1000)
{
  if (b->on_click != NULL && b->clicks < 1000) {
    b->on_click(&b->clicks);
  }
}
// end::source[]

static void count_click(int *clicks)
    CERASTES_REQUIRES(cerastes_owns(*clicks) && 0 <= *clicks && *clicks < 1000)
    CERASTES_ENSURES(cerastes_owns(*clicks) && *clicks == cerastes_old(*clicks) + 1)
{
  ++*clicks;
}

int main(void)
{
  struct button b = {NULL, 0};
  button_press(&b);
  button_listen(&b, count_click);
  button_press(&b);
  CERASTES_CHECK(b.on_click == count_click);
  return 0;
}
