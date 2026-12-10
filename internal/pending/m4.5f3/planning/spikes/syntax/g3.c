// ghost parameter placements
int g(int a [[cerastes::ghost(int k)]]) { return a; }
int h(int a) [[cerastes::ghost(int k)]] { return a; }
int main(void) { return g(1) + h(2); }
