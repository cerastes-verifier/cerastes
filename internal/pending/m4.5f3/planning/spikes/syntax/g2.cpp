// ghost member inside a struct: attribute-only member declaration
struct buf { char *p; [[cerastes::ghost(int len)]]; };
int main(void) { return 0; }
