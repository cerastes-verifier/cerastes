// raw attributes, no header: is a ghost declaration inside an attribute argument ignorable?
struct node { struct node *next; int value; };

[[cerastes::ghost(int ghost_global = 0)]];

[[cerastes::ghost(
  int twice(int x) { return x + x; }
)]];

int f(struct node *n)
{
  [[cerastes::ghost(int count = 0)]];
  int r = 0;
  while (n) {
    [[cerastes::ghost(count = count + 1)]];
    r += n->value;
    n = n->next;
  }
  return r;
}

int main(void) { return f(0); }
