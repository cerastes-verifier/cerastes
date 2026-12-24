struct T { int a; int b; };
int run(void);
static int *kept;
void keep(int *p) { kept = p; }
int *get(void) { return kept; }
int main(void) { return run(); }
